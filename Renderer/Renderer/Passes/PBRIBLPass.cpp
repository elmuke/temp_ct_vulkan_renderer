//
// Created by Enrique on 15/04/2022.
//

#include "PBRIBLPass.h"

namespace scraphat::render::vulkan
{
    PBRIBLPass::PBRIBLPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType):
            IRenderPass(globals, bufferingFrames, screenRenderType)
    {
        _screenRenderPass->setPS("PBR_IBL_MultiSM_PCSS_POISSON_PS.frag.spv");
        _screenRenderPass->setVS("PBR_VS.vert.spv");

        _usedFBSlots.push_back(FB_DOUBLESIDED_BUFFER);
        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);

        _usedDescriptorSets[GLOBAL_BUFFER_BINDING] = true;
        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEXTURE_LIBRARY_BUFFER_BINDING] = true;
        _usedDescriptorSets[PBR_TEXTURE_BUFFER_BINDING] = true;
        _usedDescriptorSets[CUBEBOX_SET_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;

        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _shadowMaps.resize(_bufferingFrames);
        _aoImageView.resize(_bufferingFrames);
        for (int i=0; i<_bufferingFrames; ++i)
        {
            _shadowMaps[i] = make_shared<vector<vk::ImageView>>();
            _shadowMaps[i]->reserve(MAX_LIGHT_NUMBER);
        }

        requestBufferSlots();
    }

    void PBRIBLPass::setLights(shared_ptr<vector<shared_ptr<Light>>> lights)
    {
        _lights = lights;
    }

    void PBRIBLPass::setNormalInverted(bool normalInverted)
    {
        _normalInverted = normalInverted;
    }

    void PBRIBLPass::setShadowMap(int position, vk::ImageView shadowMap)
    {
        while (position >= _shadowMaps[_bufferingIdx]->size())
            _shadowMaps[_bufferingIdx]->push_back(VK_NULL_HANDLE);

        _shadowMaps[_bufferingIdx]->at(position) = shadowMap;
    }

    void PBRIBLPass::setShadowMapResolution(int smWidth, int smHeight)
    {
        _resolutionBuffer.shadowMapResolution = {smWidth, smHeight, 1.0f/smWidth, 1.0f/smHeight};
    }

    void PBRIBLPass::setSampling(SM_SAMPLING_TYPE type, int size)
    {
        _samplingType = type;
        _samplingSize = size;
        _shaderBufferType.A.x = _samplingSize;
    }

    void PBRIBLPass::setWorld(glm::mat4x4 world)
    {
        _world = world;
    }

    void PBRIBLPass::setSphericalTextures(vk::ImageView cubeBoxSpherical, vk::Sampler sphericalSampler)
    {
        _cubeBoxIV = cubeBoxSpherical;
        _cubeSampler = sphericalSampler;
    }

    void PBRIBLPass::setIrradianceTextures(vk::ImageView cubeBoxIrradiance, vk::Sampler irradianceSampler)
    {
        _irradianceIV = cubeBoxIrradiance;
        _irradianceSampler = irradianceSampler;
    }

    void PBRIBLPass::setReflectionTextures(vk::ImageView cubeBoxReflection, vk::Sampler reflectionSampler)
    {
        _reflectionIV = cubeBoxReflection;
        _reflectionSampler = reflectionSampler;
    }

    void PBRIBLPass::setBRDFTexture(vk::ImageView brdfIV, vk::Sampler brdfSampler)
    {
        _brdfIV = brdfIV;
        _brdfSampler = brdfSampler;
    }

    void PBRIBLPass::setAO(vk::ImageView aoImage)
    {
        _aoImageView[_bufferingIdx] = aoImage;
    }

    void PBRIBLPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                        _descConfig.slots[FB_BINDING]);

        auto globalBuffers = _descManager[_bufferingIdx]->getGlobalBuffer(GLOBAL_BUFFER_BINDING,
                                                                          _descConfig.slots[GLOBAL_BUFFER_BINDING]);

        frameBuffers->setShaderBuffer(_shaderBufferType, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);

        //this will need to use two portions of the same buffer
        if (_normalInverted)
            frameBuffers->setDoubleSided(glm::vec4(-1,-1,-1,-1), _bufferConfigSlots.frameBufferConfig[FB_DOUBLESIDED_BUFFER]);
        else
            frameBuffers->setDoubleSided(glm::vec4(1,1,1,1), _bufferConfigSlots.frameBufferConfig[FB_DOUBLESIDED_BUFFER]);

//        globalBuffers->setCamera(_camera->getPos(), 1);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

        if (_dirtyDimensions)
        {
            _resolutionBuffer.currentResolution = {_width, _height, 1.0f/_width, 1.0f/_height};
            _dirtyDimensions = false;
        }

        frameBuffers->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);

        //DO NOT UPDATE THE LIGHTS BECAUSE RENDERER WILL UPDATE ALL GLOBAL BUFFERS: Lights, Camera and Render Params
    }

    void PBRIBLPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline(_globals->getCore()->vkAntiAliasing);
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void PBRIBLPass::initTextures(int bufferingIdx)
    {
        auto pbrDescSet = _descManager[bufferingIdx]->getTextureDescSet(PBR_TEXTURE_BUFFER_BINDING,
                                                                        _descConfig.slots[PBR_TEXTURE_BUFFER_BINDING]);

        int size = _shadowMaps[bufferingIdx]->size();
        for (int i=0; i<size; i++)
            pbrDescSet->setTexture(PBR_SET_SM_START_SLOT + i,
                                   _shadowMaps[bufferingIdx]->at(i),
                                   vk::ImageLayout::eShaderReadOnlyOptimal);

        pbrDescSet->setTexture(PBR_SET_AO_SLOT, _aoImageView[bufferingIdx]);

        //setting up brdf into temporal descriptor set
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(TEMPORAL_SET_BINDING,
                                                                            _descConfig.slots[TEMPORAL_SET_BINDING]);

        temporalDescSet->setSampler(TEMPORAL_SET_SAMPLER0_SLOT, _brdfSampler);
        temporalDescSet->setTexture(TEMPORAL_SET_BRDF_SLOT, _brdfIV);

        //setting up the cubebox into the cubebox descriptor set
        auto cubeBoxDescSet = _descManager[bufferingIdx]->getTextureDescSet(CUBEBOX_SET_BINDING,
                                                                            _descConfig.slots[CUBEBOX_SET_BINDING]);

        //setting up the textures
        cubeBoxDescSet->setTexture(CUBEBOX_SET_TEXTURE_SAMPLER_SLOT,
                                   _cubeBoxIV,
                                   _cubeSampler,
                                   vk::ImageLayout::eShaderReadOnlyOptimal);
        cubeBoxDescSet->setTexture(CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT,
                                   _irradianceIV,
                                   _irradianceSampler,
                                   vk::ImageLayout::eShaderReadOnlyOptimal);
        cubeBoxDescSet->setTexture(CUBEBOX_SET_REFLECTION_TEXTURE_SAMPLER_SLOT,
                                   _reflectionIV,
                                   _reflectionSampler,
                                   vk::ImageLayout::eShaderReadOnlyOptimal);
    }
}