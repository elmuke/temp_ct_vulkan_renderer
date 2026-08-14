//
// Created by Enrique on 04/01/2022.
//

#include "SimpleBlurPass.h"
namespace scraphat::render::vulkan
{
    SimpleBlurPass::SimpleBlurPass(shared_ptr<Globals> globals, int bufferingFrames) :
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        _screenRenderPass->setPS("SimpleBlur_PS.frag.spv");
        _screenRenderPass->setVS("CameraPosition_VS.vert.spv");

        _filterSize = 4;
        _shaderBuffer.A = glm::vec4(_filterSize,0, 0, 0);

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;

        _createDescSets.push_back(TEMPORAL_SET_BINDING);
        _inputImageView.resize(bufferingFrames);
        _inputResolution.resize(bufferingFrames);
        _inputSMImageView.resize(bufferingFrames);
        _inputSMResolution.resize(bufferingFrames);

        requestBufferSlots();
    }

    void SimpleBlurPass::setInputTexture(vk::ImageView inputTexture, int width, int height)
    {
        _inputImageView[_bufferingIdx] = inputTexture;
        _inputResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.currentResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }

    void SimpleBlurPass::setShadowMap(vk::ImageView shadowMap, int width, int height)
    {
        _inputSMImageView[_bufferingIdx] = shadowMap;
        _inputSMResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.shadowMapResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
    }

    void SimpleBlurPass::setFilterSize(int filterSize)
    {
        _filterSize = filterSize;
        _shaderBuffer.A = glm::vec4(_filterSize,0, 0, 0);
    }

    void SimpleBlurPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void SimpleBlurPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _inputImageView[bufferingIdx]);
        temporalDescSet->setTexture(1, _inputSMImageView[bufferingIdx]);
    }

    void SimpleBlurPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);
        frameBuffers->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuffers->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

    }
}
