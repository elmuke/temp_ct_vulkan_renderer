//
// Created by Enrique on 04/12/2021.
//

#include "OverlayBlendingPass.h"

namespace scraphat::render::vulkan
{
    OverlayBlendingPass::OverlayBlendingPass(shared_ptr<Globals> globals,
                                       int bufferingFrames):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::ONSCREEN)
    {
        _screenRenderPass->setPS("OverlayBlending_PS.frag.spv");
        _screenRenderPass->setVS("CameraPosition_VS.vert.spv");

        _shaderBuffer.A = glm::vec4(0,0,0,0);

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _inputAImageView.resize(_bufferingFrames);
        _inputBImageView.resize(_bufferingFrames);

        requestBufferSlots();
    }

    void OverlayBlendingPass::setInputTextureA(vk::ImageView inputTexture, int width, int height)
    {
        _inputAImageView[_bufferingIdx] = inputTexture;
    }

    void OverlayBlendingPass::setInputTextureB(vk::ImageView inputTexture, int width, int height)
    {
        _inputBImageView[_bufferingIdx] = inputTexture;
    }

    void OverlayBlendingPass::setFactor(float factor)
    {
        _shaderBuffer.A.x = factor;
    }

    void OverlayBlendingPass::init()
    {
        requestDescriptors();

        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline(_globals->getCore()->vkAntiAliasing);
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void OverlayBlendingPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _inputAImageView[bufferingIdx]);
        temporalDescSet->setTexture(1, _inputBImageView[bufferingIdx]);
    }

    void OverlayBlendingPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);

        auto globalBuffers = _descManager[_bufferingIdx]->getGlobalBuffer(GLOBAL_BUFFER_BINDING,
                                                                          _descConfig.slots[GLOBAL_BUFFER_BINDING]);

        frameBuffers->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

    }

}