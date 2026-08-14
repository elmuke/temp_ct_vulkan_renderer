//
// Created by Enrique on 03/12/2021.
//

#include "MedianPoissonPass.h"

namespace scraphat::render::vulkan
{
    MedianPoissonPass::MedianPoissonPass(shared_ptr<Globals> globals,
                                             int bufferingFrames,
                                             int filterSize,
                                             float radius):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        //Will not be used the Pixel shader
        _screenRenderPass->setPS("MediaPoisson_PS.frag.spv");
        _screenRenderPass->setVS("CameraPosition_VS.vert.spv");

        _filterSize = filterSize;
        _radius = radius;
        _shaderBuffer.A.x = (float)filterSize;

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);
        _usedFBSlots.push_back(FB_POISSON_KERNEL_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _inputSMImageView.resize(_bufferingFrames);
        _inputSMResolution.resize(_bufferingFrames);
        _inputImageView.resize(_bufferingFrames);
        _inputResolution.resize(_bufferingFrames);

        createPoissonKernel(filterSize);
        requestBufferSlots();
    }


    void MedianPoissonPass::createPoissonKernel(int size)
    {
        PoissonGenerator generator(3, size*size);
        //generator.setDistance(_shaderBuffer.b);
        generator.generate();
        auto poissonPoints = generator.getPoints();

        for (int i = 0; i < size * size; i++)
            _poissonBuffer.kernel[i] = { poissonPoints.at(i).x * _radius, poissonPoints.at(i).y * _radius, poissonPoints.at(i).z * _radius, poissonPoints.at(i).w * _radius };
        _poissonBuffer.kernel[0].w = (float)size * size;
    }

    void MedianPoissonPass::setInputTexture(vk::ImageView inputTexture, int width, int height)
    {
        _inputImageView[_bufferingIdx] = inputTexture;
        _inputResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.currentResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }

    void MedianPoissonPass::setShadowMapTexture(vk::ImageView smImageView, int width, int height)
    {
        _inputSMImageView[_bufferingIdx] = smImageView;
        _inputSMResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.shadowMapResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }

    void MedianPoissonPass::setFilterSize(int filterSize)
    {
        _filterSize = filterSize;
        _shaderBuffer.A.x = (float)filterSize;
    }

    void MedianPoissonPass::setRadius(float radius)
    {
        if (radius != _radius)
        {
            _radius = radius;
            createPoissonKernel(_filterSize);
        }
    }

    void MedianPoissonPass::init()
    {
        requestDescriptors();

        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void MedianPoissonPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _inputImageView[bufferingIdx]);
        temporalDescSet->setTexture(1, _inputSMImageView[bufferingIdx]);
    }

    void MedianPoissonPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                        _descConfig.slots[FB_BINDING]);

        frameBuffers->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuffers->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);
        frameBuffers->setPoissonBuffer(_poissonBuffer, _bufferConfigSlots.frameBufferConfig[FB_POISSON_KERNEL_BUFFER]);

    }
}