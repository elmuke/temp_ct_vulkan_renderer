//
// Created by Enrique on 06/12/2021.
//

#include "OnScreenRenderPass.h"

namespace scraphat::render::vulkan
{
    OnScreenRenderPass::OnScreenRenderPass(shared_ptr<Globals> globals, int bufferingFrames):
            IScreenRenderPass(globals, bufferingFrames)
    {

    }

    //each need to create the subpass desc:
    //Attachments references
    //create the subpass desc: _subpassDesc
    void OnScreenRenderPass::createRenderPass()
    {
        if (!_createdRenderPass) {
            vk::AttachmentLoadOp attachmentLoadOp;
            vk::ImageLayout colorImageLayout, depthImageLayout;
            /*if (_clearScreen)
            {
                attachmentLoadOp = vk::AttachmentLoadOp::eLoad;
                colorImageLayout = vk::ImageLayout::eGeneral;
                depthImageLayout = vk::ImageLayout::eGeneral;
            }
            else
            {*/
            attachmentLoadOp = vk::AttachmentLoadOp::eLoad;
            colorImageLayout = vk::ImageLayout::eColorAttachmentOptimal;
            depthImageLayout = vk::ImageLayout::eDepthStencilAttachmentOptimal;
            // }

            //we define an attachment description for our main color _image
            //the attachment is loaded as "clear" when renderpass start
            //the attachment is stored when renderpass ends
            //the attachment layout starts as "undefined", and transitions to "Present" so its possible to display it
            //we dont care about stencil, and dont use multisampling
            vk::AttachmentDescription colorAttachment = _factory->createAttachmentDesc(
                    _swapChain->vkSwapchainImageFormat,
                    {},
                    _globals->getCore()->vkAntiAliasing,
                    vk::AttachmentLoadOp::eLoad,
                    vk::AttachmentStoreOp::eStore,
                    vk::AttachmentLoadOp::eDontCare,
                    vk::AttachmentStoreOp::eDontCare,
                    colorImageLayout,
                    vk::ImageLayout::eColorAttachmentOptimal);

            vk::AttachmentReference colorAttachRef = {};
            colorAttachRef.attachment = 0;
            colorAttachRef.layout = vk::ImageLayout::eColorAttachmentOptimal;

            // Depth attachment
            vk::AttachmentDescription depthAttachment = _factory->createAttachmentDesc(_swapChain->vkDepthFormat,
                                                                                       {},
                                                                                       _globals->getCore()->vkAntiAliasing,
                                                                                       vk::AttachmentLoadOp::eLoad,
                                                                                       vk::AttachmentStoreOp::eStore,
                                                                                       vk::AttachmentLoadOp::eClear,
                                                                                       vk::AttachmentStoreOp::eDontCare,
                                                                                       depthImageLayout,
                                                                                       vk::ImageLayout::eDepthStencilAttachmentOptimal);

            vk::AttachmentReference depthAttachRef = {};
            depthAttachRef.attachment = 1;
            depthAttachRef.layout = vk::ImageLayout::eDepthStencilAttachmentOptimal;

            vk::AttachmentDescription sChColorAttachment = _factory->createAttachmentDesc(
                    _swapChain->vkSwapchainImageFormat,
                    {},
                    vk::SampleCountFlagBits::e1,
                    vk::AttachmentLoadOp::eClear,
                    vk::AttachmentStoreOp::eStore,
                    vk::AttachmentLoadOp::eDontCare,
                    vk::AttachmentStoreOp::eDontCare,
                    vk::ImageLayout::eUndefined,
                    vk::ImageLayout::ePresentSrcKHR);

            vk::AttachmentReference sChcolorAttachRef = {};
            sChcolorAttachRef.attachment = 2;
            sChcolorAttachRef.layout = vk::ImageLayout::eColorAttachmentOptimal;

            //TODO: setup this, because will use AO and SM
            //we are going to create 1 subpass, which is the minimum you can do
            vk::SubpassDescription subpass = _factory->createSubpassDesc(vk::PipelineBindPoint::eGraphics, {},
                                                                         0,
                                                                         NULL,
                                                                         1,
                                                                         &colorAttachRef,
                                                                         &sChcolorAttachRef,
                                                                         &depthAttachRef);

            //1 dependency, which is from "outside" into the subpass. And we can read or write color
            vk::SubpassDependency dependency = {};
            dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
            dependency.dstSubpass = 0;
            dependency.srcStageMask =
                    vk::PipelineStageFlagBits::eColorAttachmentOutput | vk::PipelineStageFlagBits::eEarlyFragmentTests;
            dependency.srcAccessMask = vk::AccessFlags();
            dependency.dstStageMask =
                    vk::PipelineStageFlagBits::eColorAttachmentOutput | vk::PipelineStageFlagBits::eEarlyFragmentTests;
            dependency.dstAccessMask =
                    vk::AccessFlagBits::eColorAttachmentWrite | vk::AccessFlagBits::eDepthStencilAttachmentWrite;

            //array of 2 attachments, one for the color, and other for depth
            vk::AttachmentDescription attachments[3] = {colorAttachment, depthAttachment, sChColorAttachment};

            //3 attachments from attachments array
            _renderPassCI = _factory->createRenderPassCI(3, attachments,
                                                         1, &subpass,
                                                         1, &dependency);
            try {
                _renderPass = _factory->buildRenderPass(_renderPassCI);
            }
            catch (vk::SystemError err) {
                throw std::runtime_error("failed to create render pass!");
            }
            _createdRenderPass = true;
        }
    }

    //create the framebuffer with its attachments: fill _frameBuffer
    void OnScreenRenderPass::createFrameBuffer()
    {
        //creates the swapchain framebuffers and stores it into the own swapchain
        /*if (!_swapChain->frameBufferCreated)
        {
            _swapChain->frameBufferCreated = true;

            vk::FramebufferCreateInfo frameBufferCI =
                    _factory->createFrameBufferCI(_renderPass,
                                                  _globals->getCore()->vkSwapChainExtent);

            uint32_t schImageCount = _swapChain->vkSwapchainImages.size();

            //resize to the amount of images in the swapchain
            _swapChain->vkFrameBuffer.resize(schImageCount);
            _schSampleImages.resize(schImageCount);
            _schSampleIV.resize(schImageCount);

            for (int i = 0; i < schImageCount; i++)
            {
                //color image for Anti Aliasing
                //create the colorImage create info
                auto colorImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                            _swapChain->vkSwapchainImageFormat,
                                                            vk::ImageUsageFlagBits::eTransientAttachment |
                                                            vk::ImageUsageFlagBits::eColorAttachment,
                                                            _width, _height, 1,
                                                            1, 1, _globals->getCore()->vkAntiAliasing);


                //creating the colorImage itself
                auto allocatedColorImage = _factory->allocateImage(colorImageCI);
                _schSampleImages[i] = allocatedColorImage.vkImage;

                //creating the optimized colorImageView create info for depth maps
                auto colorImageViewCI = _factory->createImageViewCI(allocatedColorImage.vkImage,
                                                                    _swapChain->vkSwapchainImageFormat,
                                                                    vk::ImageViewType::e2D,
                                                                    vk::ComponentSwizzle::eR,
                                                                    vk::ComponentSwizzle::eG,
                                                                    vk::ComponentSwizzle::eB,
                                                                    vk::ComponentSwizzle::eA,
                                                                    vk::ImageAspectFlagBits::eColor,
                                                                    0, 1, 0, 1);

                //creating the colorImageView
                auto colorImageView = _factory->buildImageView(colorImageViewCI);
                _schSampleIV[i] = colorImageView;

                //need to attach the _image view of the swapchain and the depth _image view
                vk::ImageView attachments[3] =
                        {_schSampleIV[i],
                         _swapChain->vkDepthImageView,
                         _swapChain->vkSwapchainImageViews[i]};

                frameBufferCI.pAttachments = attachments;
                frameBufferCI.attachmentCount = 3;

                _swapChain->vkFrameBuffer[i] = _factory->buildFrameBuffer(frameBufferCI);

                _globals->getCore()->vkDeletionQueue->push(
                        make_shared<VKDeviceChildDestroyer<vk::ImageView>>(_device, _swapChain->vkSwapchainImageViews[i])
                        );
            }
        }*/
        _createdFrameBuffer = true;
    }

}