//
// Created by Enrique on 06/12/2021.
//

#ifndef VULKAN_RENDERER_ONSCREENRENDERPASS_H
#define VULKAN_RENDERER_ONSCREENRENDERPASS_H
#include <Renderer/Passes/IRenderPass.h>
#include <Renderer/Core/SwapChain.h>
#include <Vertex/InterpolatedColorVertex.h>
#include "IScreenRenderPass.h"

namespace scraphat::render::vulkan
{
    class OnScreenRenderPass: public IScreenRenderPass
    {
    public:
        OnScreenRenderPass(shared_ptr<Globals> globals, int bufferingFrames);

        //each need to create the subpass desc:
        //Attachments references
        //create the subpass desc: _subpassDesc
        void createRenderPass();

        //create the framebuffer with its attachments: fill _frameBuffer
        void createFrameBuffer();

    protected:
        vector<vk::Image> _schSampleImages;
        vector<vk::ImageView> _schSampleIV;

    };
}

#endif //VULKAN_RENDERER_ONSCREENRENDERPASS_H
