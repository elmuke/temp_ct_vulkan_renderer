//
// Created by Enrique on 08/05/2024.
//

#include "ShadowCatcherPass.h"
//
// Created by Enrique on 24/10/2021.
//


#include "ShadowCatcherPass.h"
namespace scraphat::render::vulkan
{
    ShadowCatcherPass::ShadowCatcherPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType):
            IRenderPass(globals, bufferingFrames, screenRenderType)
    {
        _screenRenderPass->setPS("ShadowCatcher_PS.frag.spv");
        _screenRenderPass->setVS("ShadowCatcher_VS.vert.spv");

        _usedFBSlots.push_back(FB_DOUBLESIDED_BUFFER);
        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);

        _usedDescriptorSets[GLOBAL_BUFFER_BINDING] = true;
        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEXTURE_LIBRARY_BUFFER_BINDING] = false;
        _usedDescriptorSets[PBR_TEXTURE_BUFFER_BINDING] = true;

        _shadowMaps.resize(_bufferingFrames);
        for (int i=0; i<_bufferingFrames; ++i)
        {
            _shadowMaps[i] = make_shared<vector<vk::ImageView>>();
            _shadowMaps[i]->reserve(MAX_LIGHT_NUMBER);
        }

        requestBufferSlots();
    }

    void ShadowCatcherPass::setLights(shared_ptr<vector<shared_ptr<Light>>> lights)
    {
        _lights = lights;
    }

    void ShadowCatcherPass::setNormalInverted(bool normalInverted)
    {
        _normalInverted = normalInverted;
    }

    void ShadowCatcherPass::setShadowMap(int position, vk::ImageView shadowMap)
    {
        while (position >= _shadowMaps[_bufferingIdx]->size())
            _shadowMaps[_bufferingIdx]->push_back(VK_NULL_HANDLE);

        _shadowMaps[_bufferingIdx]->at(position) = shadowMap;
    }

    void ShadowCatcherPass::setShadowMapResolution(int smWidth, int smHeight)
    {
        _resolutionBuffer.shadowMapResolution = {smWidth, smHeight, 1.0f/smWidth, 1.0f/smHeight};
    }

    void ShadowCatcherPass::setWorld(glm::mat4x4 world)
    {
        _world = world;
    }

    void ShadowCatcherPass::setSampling(SM_SAMPLING_TYPE type, int size)
    {
        _samplingType = type;
        _samplingSize = size;
        _shaderBufferType.A.x = _samplingSize;
    }

    void ShadowCatcherPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                        _descConfig.slots[FB_BINDING]);

        auto globalBuffers = _descManager[_bufferingIdx]->getGlobalBuffer(GLOBAL_BUFFER_BINDING,
                                                                          _descConfig.slots[GLOBAL_BUFFER_BINDING]);

//        globalBuffers->setCamera(_camera->getPos(), 1);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

        frameBuffers->setShaderBuffer(_shaderBufferType, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);

        //this will need to use two portions of the same buffer
        if (_normalInverted)
            frameBuffers->setDoubleSided(glm::vec4(-1,-1,-1,-1), _bufferConfigSlots.frameBufferConfig[FB_DOUBLESIDED_BUFFER]);
        else
            frameBuffers->setDoubleSided(glm::vec4(1,1,1,1), _bufferConfigSlots.frameBufferConfig[FB_DOUBLESIDED_BUFFER]);

        if (_dirtyDimensions)
        {
            _resolutionBuffer.currentResolution = {_width, _height, 1.0f/_width, 1.0f/_height};
            _dirtyDimensions = false;
        }

        frameBuffers->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);

        //DO NOT UPDATE THE LIGHTS BECAUSE RENDERER WILL UPDATE ALL GLOBAL BUFFERS: Lights, Camera and Render Params
        /*
        if (_dirtyLight)
        {
            for (int i=0; i<_bufferingFrames; ++i)
            {
                auto globalBuffer = _descManager[i]->getGlobalBuffer(GLOBAL_BUFFER_BINDING,
                                                                                  _descConfig.slots[GLOBAL_BUFFER_BINDING]);

                globalBuffer->setLightBuffer(_lightBuffer);
            }
            _dirtyLight = false;
        }*/
    }

    void ShadowCatcherPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        Vertex vertex;
        auto attrDesc = vertex.getAttributeDescription();
        auto bindingDesc = vertex.getBindingDescription();

        _screenRenderPass->createPipeline(attrDesc,
                                          bindingDesc,
                                          _globals->getCore()->vkAntiAliasing);
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void ShadowCatcherPass::initTextures(int bufferingIdx)
    {
        auto pbrDescSet = _descManager[bufferingIdx]->getTextureDescSet(PBR_TEXTURE_BUFFER_BINDING,
                                                                        _descConfig.slots[PBR_TEXTURE_BUFFER_BINDING]);

        auto smSamplerCI = _factory->createSamplerCI(vk::Filter::eLinear,
                                                     vk::SamplerAddressMode::eClampToEdge,
                                                     vk::BorderColor::eFloatOpaqueWhite);
        vk::Sampler smSampler;
        auto sampMan = _globals->getResources()->getSamplerManager();
        if (sampMan->exist(smSamplerCI))
            smSampler = sampMan->get(smSamplerCI);
        else
            smSampler = sampMan->buildSampler(smSamplerCI);

        pbrDescSet->setSampler(PBR_SET_SM_SAMPLER_SLOT, smSampler);

        int size = _shadowMaps[bufferingIdx]->size();
        for (int i=0; i<size; i++) {
            pbrDescSet->setTexture(PBR_SET_SM_START_SLOT + i,
                                   _shadowMaps[bufferingIdx]->at(i),
                                   vk::ImageLayout::eShaderReadOnlyOptimal);

        }
    }
}