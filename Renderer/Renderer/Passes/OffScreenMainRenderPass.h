//
// Created by Enrique on 13/01/2022.
//

#ifndef VULKAN_RENDERER_OFFSCREENMAINRENDERPASS_H
#define VULKAN_RENDERER_OFFSCREENMAINRENDERPASS_H

#include <Renderer/Passes/IRenderPass.h>
#include <Renderer/Core/SwapChain.h>
#include <Vertex/InterpolatedColorVertex.h>
#include "IScreenRenderPass.h"

namespace scraphat::render::vulkan
{
    class OffScreenMainRenderPass: public IScreenRenderPass
    {
    public:
        OffScreenMainRenderPass(shared_ptr<Globals> globals, int bufferingFrames);

        //each need to create the subpass desc:
        //Attachments references
        //create the subpass desc: _subpassDesc
        void createRenderPass();

        //create the framebuffer with its attachments: fill _frameBuffer
        void createFrameBuffer();

    protected:
        vk::Format _imageFormat;
    };
}


#endif //VULKAN_RENDERER_OFFSCREENMAINRENDERPASS_H
