//
// Created by Enrique on 04/12/2021.
//

#include "HighContrastPass.h"

#include <utility>

namespace scraphat::render::vulkan
{
    HighContrastPass::HighContrastPass(shared_ptr<Globals> globals,
                                        int bufferingFrames,
                                        float factor):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        //Will not be used the Pixel shader
        _screenRenderPass->setPS("HighContrast_PS.frag.spv");
        _screenRenderPass->setVS("CameraPosition_VS.vert.spv");

        _shaderBuffer.A = glm::vec4(factor,0,0,0);

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _inputImageView.resize(_bufferingFrames);

        requestBufferSlots();
    }

    void HighContrastPass::setInputTexture(vk::ImageView inputTexture, int width, int height)
    {
        _inputImageView[_bufferingIdx] = inputTexture;
        _dirtyDimensions = true;
    }

    void HighContrastPass::setFactor(float factor)
    {
        _shaderBuffer.A.x = factor;
    }

    void HighContrastPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void HighContrastPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _inputImageView[bufferingIdx]);
    }

    void HighContrastPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);

        frameBuffers->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

    }

}