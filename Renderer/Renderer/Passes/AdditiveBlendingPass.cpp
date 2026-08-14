//
// Created by Enrique on 04/12/2021.
//

#include "AdditiveBlendingPass.h"

#include <utility>

namespace scraphat::render::vulkan
{
    AdditiveBlendingPass::AdditiveBlendingPass(shared_ptr<Globals> globals,
                                         int bufferingFrames):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        //Will not be used the Pixel shader
        _screenRenderPass->setPS("AdditiveBlending_PS.frag.spv");
        _screenRenderPass->setVS("CameraPosition_VS.vert.spv");

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);
        _usedFBSlots.push_back(FB_POISSON_KERNEL_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _inputSMResolution.resize(_bufferingFrames);
        _inputSMImageViewA.resize(_bufferingFrames);
        _inputSMImageViewB.resize(_bufferingFrames);
        _inputA.resize(_bufferingFrames);
        _inputB.resize(_bufferingFrames);
        _inputResolution.resize(_bufferingFrames);

        requestBufferSlots();
    }

    void AdditiveBlendingPass::setInputTextureA(vk::ImageView inputTexture, int width, int height)
    {
        _inputA[_bufferingIdx] = inputTexture;
        _inputResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.currentResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }
/*
    void AdditiveBlendingPass::setInputTextureB(vk::ImageView inputTexture, int width, int height)
    {
        _inputB[_bufferingIdx] = inputTexture;
        _inputResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.currentResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }

    void AdditiveBlendingPass::setShadowMapTextureA(vk::ImageView inputTexture, int width, int height)
    {
        _inputSMImageViewA[_bufferingIdx] = inputTexture;
        _inputSMResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.shadowMapResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }

    void AdditiveBlendingPass::setShadowMapTextureB(vk::ImageView inputTexture, int width, int height)
    {
        _inputSMImageViewB[_bufferingIdx] = inputTexture;
        _inputSMResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.shadowMapResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }
*/

    void AdditiveBlendingPass::init()
    {
        requestDescriptors();

        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void AdditiveBlendingPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _inputA[bufferingIdx]);
//        temporalDescSet->setTexture(1, _inputSMImageViewA[bufferingIdx]);
    }

    void AdditiveBlendingPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);
        _shaderBuffer.A = glm::vec4(_filterSize,0,0,0);
        frameBuffers->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuffers->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);
    }
}