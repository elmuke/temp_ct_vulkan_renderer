//
// Created by Enrique on 08/11/2021.
//

#include <Vertex/InterpolatedColorVertex.h>
#include "SSAOPass.h"
namespace scraphat::render::vulkan
{
    SSAOPass::SSAOPass(shared_ptr<Globals> globals, int bufferingFrames):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        _screenRenderPass->setPS("SSAO_PS.frag.spv");
        _screenRenderPass->setVS("SSAO_VS.vert.spv");

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);
        _usedFBSlots.push_back(FB_MODEL_BUFFER);
        _usedFBSlots.push_back(FB_POISSON_KERNEL_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[GLOBAL_BUFFER_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _usedDescriptorSets[TEXTURE_LIBRARY_BUFFER_BINDING] = true;
        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _modelBuffer.A = glm::vec4(0);
        _normalNoiseMapImageView.resize(_bufferingFrames);
        _normalNoiseMapImage.resize(_bufferingFrames);
        _shadowMap.resize(_bufferingFrames);

        requestBufferSlots();
    }

    void SSAOPass::setShadowMap(vk::ImageView shadowMap, int smWidth, int smHeight)
    {
        _shadowMap[_bufferingIdx] = shadowMap;
        _smHeight = smHeight;
        _smWidth = smWidth;
        _dirtyDimensions = true;
    }

    void SSAOPass::setupSSAO(SSAO_TYPE type, SSAO_KERNEL_TYPE kernelType, int kernelSize, int normalNoiseSize)
    {
        _normalNoiseSize = normalNoiseSize;
        if (_kernelType != kernelType || _kernelSize!=kernelSize || !_initKernel)
            _dirtyKernel = true;
        _kernelType = kernelType;
        _ssaoType = type;
        _kernelSize = kernelSize;
    }

    void SSAOPass::setMaxAOColor(glm::vec4 color)
    {
        _modelBuffer.A = color;
    }

    void SSAOPass::setRadius(float r)
    {
        _shaderBuffer.A.y = r;
    }

    float SSAOPass::lerp(float a, float b, float f)
    {
        return a + f * (b - a);
    }

    void SSAOPass::createPoissonKernel(SSAO_TYPE type, int size)
    {
        PoissonGenerator generator(3, size);
        //generator.setDistance(_shaderBuffer.b);
        generator.generate();
        auto poissonPoints = generator.getPoints();

        for (int i = 0; i < size; i++)
            _ssaoPoissonBuffer.kernel[i] = poissonPoints.at(i);
        _ssaoPoissonBuffer.kernel[0].w = (float)size;
    }

    void SSAOPass::createRandomKernel(SSAO_TYPE type, int size)
    {
        std::uniform_real_distribution<float> randomFloats(0.0, 1.0);
        std::default_random_engine generator;
        for (int i = 0; i < size; i++)
        {
            float fact = randomFloats(generator);

            if (type == SSAO_TYPE::SPHERE_SSAO)
                //z from -1 to 1 to be a sphere
                _ssaoPoissonBuffer.kernel[i] = glm::vec4(
                        (randomFloats(generator)) * fact,
                        (randomFloats(generator)) * fact,
                        (randomFloats(generator)) * fact,
                        0);
            else
                //z from 0 to 1 to be a hemisphere
                _ssaoPoissonBuffer.kernel[i] = glm::vec4(
                        (randomFloats(generator) * fact),
                        (randomFloats(generator) * fact),
                        (randomFloats(generator) * fact),
                        0);

            float scale = (float)i / (float)size;
            scale = lerp(0.01f, 1.0f, scale * scale);
            _ssaoPoissonBuffer.kernel[i].x *= scale;
            _ssaoPoissonBuffer.kernel[i].y *= scale;
            _ssaoPoissonBuffer.kernel[i].z *= scale;
        }

        //the kernel size
        _ssaoPoissonBuffer.kernel[0].w = (float)size;
    }

    void SSAOPass::createRandomNormalMap(int width, int height)
    {
        if (!_createdRandomNormalMap) {
            vector<float> normals;
            normals.reserve(sizeof(float) * width * height);
            std::uniform_real_distribution<float> randomFloats(0.0, 1.0);
            std::default_random_engine generator;
            float x, y, z, a;

            for (int i = 0; i < width; i++)
                for (int j = 0; j < height; j++) {
                    x = randomFloats(generator);
                    y = randomFloats(generator);
                    z = 0.0f;
                    a = 1.0f;
                    normals.push_back(x);
                    normals.push_back(y);
                    normals.push_back(z);
                    normals.push_back(a);
                }

            //create as much textures as BUFFERING_FRAMES(Double buffering, triple buffering etc..)
            _factory->enqueueDeleteObjects(false);
            for (int i = 0; i < _bufferingFrames; ++i)
            {
                auto image = _factory->buildImage(width, height, normals.data());

                //adding the image to be deleted into queue of this pass
                _deletorQueue->push(make_shared<VmaImageDestroyer>(_globals->getCore()->vmaAllocator, image.vkImage, image.memoryAllocation ));
                _normalNoiseMapImage[i] = image.vkImage;

                //creating the optimized colorImageView create info for depth maps
                auto colorImageViewCI = _factory->createImageViewCI(_normalNoiseMapImage[i],
                                                                    vk::Format::eR32G32B32A32Sfloat,
                                                                    vk::ImageViewType::e2D,
                                                                    vk::ComponentSwizzle::eR,
                                                                    vk::ComponentSwizzle::eG,
                                                                    vk::ComponentSwizzle::eB,
                                                                    vk::ComponentSwizzle::eA,
                                                                    vk::ImageAspectFlagBits::eColor,
                                                                    0, 1, 0, 1);

                _normalNoiseMapImageView[i] = _factory->buildImageView(colorImageViewCI);
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::ImageView>>(_globals->getCore()->vkDevice, _normalNoiseMapImageView[i]));
            }
            _createdRandomNormalMap = true;
            _factory->enqueueDeleteObjects(true);
        }
    }

    void SSAOPass::init()
    {
        requestDescriptors();

        if (_ssaoType == SSAO_TYPE::HEMISPHERE_SSAO)
        {
            createRandomNormalMap(_normalNoiseSize, _normalNoiseSize);
            _shaderBuffer.A.z = (float) 3;
        }

        //need to recreate the kernel
        if (_dirtyKernel)
        {
            if (_kernelType == SSAO_KERNEL_TYPE::POISSON_KERNEL)
                createPoissonKernel(_ssaoType, _kernelSize);
            else
                createRandomKernel(_ssaoType, _kernelSize);
            _dirtyKernel = false;
            _initKernel = true;
        }

        _shaderBuffer.A.x = (float) _kernelSize;
        _shaderBuffer.A.w = (float) _ssaoType;


        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void SSAOPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _normalNoiseMapImageView[bufferingIdx]);
        temporalDescSet->setTexture(1, _shadowMap[bufferingIdx], vk::ImageLayout::eShaderReadOnlyOptimal);
    }

    void SSAOPass::update()
    {
        auto frameBuff = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                       _descConfig.slots[FB_BINDING]);

        frameBuff->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);
        _resolutionBuffer.setup((float)_width, (float)_height, (float)_smWidth, (float)_smHeight);
        frameBuff->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);
        frameBuff->setModelBuffer(_modelBuffer, _bufferConfigSlots.frameBufferConfig[FB_MODEL_BUFFER]);
        frameBuff->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuff->setPoissonBuffer(_ssaoPoissonBuffer, _bufferConfigSlots.frameBufferConfig[FB_POISSON_KERNEL_BUFFER]);
    }
}