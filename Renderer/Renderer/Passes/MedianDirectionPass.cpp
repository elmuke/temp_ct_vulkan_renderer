//
// Created by Enrique on 02/12/2021.
//

#include <Vertex/InterpolatedColorVertex.h>
#include "MedianDirectionPass.h"

namespace scraphat::render::vulkan
{
    MedianDirectionPass::MedianDirectionPass(shared_ptr<Globals> globals,
                                             int bufferingFrames,
                                             MEDIAN_FILTER_DIRECTION direction,
                                             int filterSize):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        //Will not be used the Pixel shader
        _screenRenderPass->setPS("MedianDirection_PS.frag.spv");
        _screenRenderPass->setVS("CameraPosition_VS.vert.spv");

        _direction = direction;
        _filterSize = filterSize;
        _shaderBuffer.A.x = _filterSize;
        _shaderBuffer.A.y = _direction == MEDIAN_FILTER_DIRECTION::MEDIAN_HORIZONTAL ? 0 : 1;

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_RESOLUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _inputSMImageView.resize(_bufferingFrames);
        _inputSMResolution.resize(_bufferingFrames);
        _inputImageView.resize(_bufferingFrames);
        _inputResolution.resize(_bufferingFrames);

        requestBufferSlots();
    }

    void MedianDirectionPass::setInputTexture(vk::ImageView inputTexture, int width, int height)
    {
        _inputImageView[_bufferingIdx] = inputTexture;
        _inputResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.currentResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }

    void MedianDirectionPass::setShadowMapTexture(vk::ImageView smImageView, int width, int height)
    {
        _inputSMImageView[_bufferingIdx] = smImageView;
        _inputSMResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _resolutionBuffer.shadowMapResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        _dirtyDimensions = true;
    }

    void MedianDirectionPass::setFilterSize(int filterSize)
    {
        _filterSize = filterSize;
        _shaderBuffer.A.x = _filterSize;
    }

    void MedianDirectionPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void MedianDirectionPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _inputImageView[bufferingIdx]);
        temporalDescSet->setTexture(1, _inputSMImageView[bufferingIdx]);
    }

    void MedianDirectionPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);
        _shaderBuffer.A = glm::vec4(_filterSize,_direction == MEDIAN_FILTER_DIRECTION::MEDIAN_HORIZONTAL ? 0 : 1, 0, 0);
        frameBuffers->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuffers->setResolutionBuffer(_resolutionBuffer, _bufferConfigSlots.frameBufferConfig[FB_RESOLUTION_BUFFER]);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);
    }
}