//
// Created by Enrique on 19/11/2021.
//

#include <Vertex/InterpolatedColorVertex.h>

#include <utility>
#include "InterpolatedColorPass.h"
namespace scraphat::render::vulkan
{
    InterpolatedColorPass::InterpolatedColorPass(shared_ptr<Globals> globals, int bufferingFrames):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        _screenRenderPass->setPS("InterpolatedColor_PS.frag.spv");
        _screenRenderPass->setVS("InterpolatedColor_VS.vert.spv");

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedDescriptorSets[FB_BINDING] = true;

        requestBufferSlots();
    }

    void InterpolatedColorPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
    }

    void InterpolatedColorPass::initTextures(int bufferingIdx)
    {
        //do nothing
    }

    void InterpolatedColorPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);

        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);
    }
}