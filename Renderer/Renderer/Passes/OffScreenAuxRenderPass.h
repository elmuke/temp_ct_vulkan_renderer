//
// Created by Enrique on 06/12/2021.
//

#ifndef VULKAN_RENDERER_OFFSCREENAUXRENDERPASS_H
#define VULKAN_RENDERER_OFFSCREENAUXRENDERPASS_H
#include <Renderer/Passes/IScreenRenderPass.h>
#include <Renderer/Core/SwapChain.h>
#include <Vertex/InterpolatedColorVertex.h>


namespace scraphat::render::vulkan
{
    class OffScreenAuxRenderPass: public IScreenRenderPass
    {
    public:
        OffScreenAuxRenderPass(shared_ptr<Globals> globals, int bufferingFrames);

        //each need to create the subpass desc:
        //Attachments references
        //create the subpass desc: _subpassDesc
        void createRenderPass() override;

        //create the framebuffer with its attachments: fill _frameBuffer
        void createFrameBuffer() override;


    };
}

#endif //VULKAN_RENDERER_OFFSCREENAUXRENDERPASS_H
