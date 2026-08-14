//
// Created by Enrique on 11/10/2021.
//

#include <Vertex/InterpolatedColorVertex.h>
#include "ShadowMapPass.h"
#include <iostream>

namespace scraphat::render::vulkan
{
    ShadowMapPass::ShadowMapPass(shared_ptr<Globals> globals, int bufferingFrames):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_DEPTH_ONLY)
    {
        //Will not be used the Pixel shader
//        _screenRenderPass->setPS("ShadowMap_PS.frag.spv");
        _screenRenderPass->setVS("ShadowMap_VS.vert.spv");

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[GLOBAL_BUFFER_BINDING] = true;

        requestBufferSlots();
    }

    void ShadowMapPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void ShadowMapPass::initTextures(int bufferingIdx)
    {
    //do nothing
    }

    void ShadowMapPass::setProjections(glm::mat4 view, glm::mat4 projection)
    {
        _projectionsBuffer.vp = projection * view;
    }

    void ShadowMapPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);

        frameBuffers->setProjections(_projectionsBuffer.vp, _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

    }

}