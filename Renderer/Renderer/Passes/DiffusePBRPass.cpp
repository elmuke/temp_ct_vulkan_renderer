//
// Created by Enrique on 06/12/2021.
//

#include "DiffusePBRPass.h"

#include <utility>
namespace scraphat::render::vulkan
{
    DiffusePBRPass::DiffusePBRPass(shared_ptr<Globals> globals, int bufferingFrames) :
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        _screenRenderPass->setPS("PBR_DIFFUSE_POISSON_PS.frag.spv");
        _screenRenderPass->setVS("PBR_VS.vert.spv");

        _usedFBSlots.push_back(FB_DOUBLESIDED_BUFFER);
        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);

        _usedDescriptorSets[GLOBAL_BUFFER_BINDING] = true;
        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _usedDescriptorSets[TEXTURE_LIBRARY_BUFFER_BINDING] = true;
        _usedDescriptorSets[PBR_TEXTURE_BUFFER_BINDING] = true;

        _createDescSets.push_back(TEMPORAL_SET_BINDING);
        _createDescSets.push_back(PBR_TEXTURE_BUFFER_BINDING);

        _shadowMaps.resize(_bufferingFrames);
        _aoImageView.resize(_bufferingFrames);
        _inputImageView.resize(_bufferingFrames);
        for (int i=0; i<_bufferingFrames; ++i)
        {
            _shadowMaps[i] = make_shared<vector<vk::ImageView>>();
            _shadowMaps[i]->reserve(MAX_LIGHT_NUMBER);
        }

        requestBufferSlots();
    }

    void DiffusePBRPass::setLights(shared_ptr<vector<shared_ptr<Light>>> lights)
    {
        _lights = lights;
    }

    void DiffusePBRPass::setNormalInverted(bool normalInverted)
    {
        _normalInverted = normalInverted;
    }

    void DiffusePBRPass::setShadowMap(int position, vk::ImageView shadowMap)
    {
        while (position >= _shadowMaps[_bufferingIdx]->size())
            _shadowMaps[_bufferingIdx]->push_back(VK_NULL_HANDLE);

        _shadowMaps[_bufferingIdx]->at(position) = shadowMap;
    }

    void DiffusePBRPass::setShadowMapResolution(int smWidth, int smHeight)
    {
        _resolutionBuffer.shadowMapResolution = {smWidth, smHeight, 1.0f/smWidth, 1.0f/smHeight};
    }

    void DiffusePBRPass::setDiffusePbrColor(glm::vec4 color)
    {
        _albedoColor = color;
    }

    void DiffusePBRPass::setSampling(SM_SAMPLING_TYPE type, int size)
    {
        _samplingType = type;
        _samplingSize = size;
    }

    void DiffusePBRPass::setAO(vk::ImageView aoImage)
    {
       _aoImageView[_bufferingIdx] = aoImage;
    }

    void DiffusePBRPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);

        auto globalBuffers = _descManager[_bufferingIdx]->getGlobalBuffer(GLOBAL_BUFFER_BINDING,
                                                                          _descConfig.slots[GLOBAL_BUFFER_BINDING]);

        _shaderBufferType.A.x = _samplingSize;
        frameBuffers->setShaderBuffer(_shaderBufferType, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);

        //this will need to use two portions of the same buffer
        if (_normalInverted)
            frameBuffers->setDoubleSided(glm::vec4(-1,-1,-1,-1), _bufferConfigSlots.frameBufferConfig[FB_DOUBLESIDED_BUFFER]);
        else
            frameBuffers->setDoubleSided(glm::vec4(1,1,1,1), _bufferConfigSlots.frameBufferConfig[FB_DOUBLESIDED_BUFFER]);

        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

        if (_dirtyDimensions)
        {
            _resolutionBuffer.currentResolution = {_width, _height, 1.0f/_width, 1.0f/_height};
            _dirtyDimensions = false;
        }

        frameBuffers->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);

        //DO NOT UPDATE THE LIGHTS BECAUSE RENDERER WILL UPDATE ALL GLOBAL BUFFERS: Lights, Camera and Render Params
    }

    void DiffusePBRPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();

        glm::vec4 c(_albedoColor.x, _albedoColor.y, _albedoColor.z, _albedoColor.w);
        if (!_globals->getResources()->getTextureManager()->exist(c))
            _albedoImageView = _globals->getResources()->getTextureManager()->buildTextureFromColor(c, c);
        else
            _albedoImageView = _globals->getResources()->getTextureManager()->getImageView(c);

        //the textures are statics..
        for (int i=0; i<_bufferingFrames; ++i)
        {
            auto temporalDescSet = _descManager[i]->getTextureDescSet(
                    TEMPORAL_SET_BINDING,
                    _descConfig.slots[TEMPORAL_SET_BINDING]);

            //TODO: check default sampler
            temporalDescSet->setTexture(0, _albedoImageView);
        }
    }

    void DiffusePBRPass::initTextures(int bufferingIdx)
    {
        auto pbrDescSet = _descManager[bufferingIdx]->getTextureDescSet(PBR_TEXTURE_BUFFER_BINDING,
                                                                        _descConfig.slots[PBR_TEXTURE_BUFFER_BINDING]);

        int size = _shadowMaps[bufferingIdx]->size();
        for (int i=0; i<size; i++)
            pbrDescSet->setTexture(PBR_SET_SM_START_SLOT + i,
                                   _shadowMaps[bufferingIdx]->at(i),
                                   vk::ImageLayout::eShaderReadOnlyOptimal);

        pbrDescSet->setTexture(PBR_SET_AO_SLOT, _aoImageView[bufferingIdx]);
    }
}