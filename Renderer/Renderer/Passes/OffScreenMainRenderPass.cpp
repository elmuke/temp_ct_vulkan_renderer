//
// Created by Enrique on 13/01/2022.
//

#include "OffScreenMainRenderPass.h"

namespace scraphat::render::vulkan
{
    OffScreenMainRenderPass::OffScreenMainRenderPass(shared_ptr<Globals> globals, int bufferingFrames):
            IScreenRenderPass(globals, bufferingFrames)
    {
        _imageFormat = vk::Format::eR8G8B8A8Unorm;
    }

    //each need to create the subpass desc:
    //Attachments references
    //create the subpass desc: _subpassDesc
    void OffScreenMainRenderPass::createRenderPass()
    {
        if (!_createdRenderPass) {
            vk::AttachmentLoadOp attachmentLoadOp;
            vk::ImageLayout colorImageLayout, depthImageLayout;
            if (_clearScreen) {
                attachmentLoadOp = vk::AttachmentLoadOp::eClear;
                colorImageLayout = vk::ImageLayout::eUndefined;
                depthImageLayout = vk::ImageLayout::eUndefined;
            } else {
                attachmentLoadOp = vk::AttachmentLoadOp::eLoad;
                colorImageLayout = vk::ImageLayout::eColorAttachmentOptimal;
                depthImageLayout = vk::ImageLayout::eDepthStencilAttachmentOptimal;
            }

            //we define an attachment description for our main color _image
            //the attachment is loaded as "clear" when renderpass start
            //the attachment is stored when renderpass ends
            //the attachment layout starts as "undefined", and transitions to "Present" so its possible to display it
            //we dont care about stencil, and dont use multisampling
            vk::AttachmentDescription aaColorAttachment = _factory->createAttachmentDesc(_imageFormat,
                                                                                         {},
                                                                                         _globals->getCore()->vkAntiAliasing,
                                                                                         attachmentLoadOp,
                                                                                         vk::AttachmentStoreOp::eStore,
                                                                                         vk::AttachmentLoadOp::eDontCare,
                                                                                         vk::AttachmentStoreOp::eDontCare,
                                                                                         colorImageLayout,
                                                                                         vk::ImageLayout::eColorAttachmentOptimal);

            vk::AttachmentReference aaColorAttachRef = {};
            aaColorAttachRef.attachment = 0;
            aaColorAttachRef.layout = vk::ImageLayout::eColorAttachmentOptimal;

            // Depth attachment
            vk::AttachmentDescription depthAttachment = _factory->createAttachmentDesc(vk::Format::eD32Sfloat,
                                                                                       {},
                                                                                       _globals->getCore()->vkAntiAliasing,
                                                                                       attachmentLoadOp,
                                                                                       vk::AttachmentStoreOp::eStore,
                                                                                       vk::AttachmentLoadOp::eClear,
                                                                                       vk::AttachmentStoreOp::eDontCare,
                                                                                       depthImageLayout,
                                                                                       vk::ImageLayout::eDepthStencilAttachmentOptimal);

            vk::AttachmentReference depthAttachRef = {};
            depthAttachRef.attachment = 1;
            depthAttachRef.layout = vk::ImageLayout::eDepthStencilAttachmentOptimal;

            vk::AttachmentDescription sChColorAttachment = _factory->createAttachmentDesc(_imageFormat,
                                                                                          {},
                                                                                          vk::SampleCountFlagBits::e1,
                                                                                          vk::AttachmentLoadOp::eDontCare,
                                                                                          vk::AttachmentStoreOp::eStore,
                                                                                          vk::AttachmentLoadOp::eDontCare,
                                                                                          vk::AttachmentStoreOp::eDontCare,
                                                                                          vk::ImageLayout::eUndefined,
                                                                                          vk::ImageLayout::eShaderReadOnlyOptimal);

            vk::AttachmentReference schColorAttachRef = {};
            schColorAttachRef.attachment = 2;
            schColorAttachRef.layout = vk::ImageLayout::eColorAttachmentOptimal;

            //TODO: setup this, because will use AO and SM
            //we are going to create 1 subpass, which is the minimum you can do
            vk::SubpassDescription subpass = _factory->createSubpassDesc(vk::PipelineBindPoint::eGraphics, {},
                                                                         0,
                                                                         NULL,
                                                                         1,
                                                                         &aaColorAttachRef,
                                                                         &schColorAttachRef,
                                                                         &depthAttachRef);

            //1 dependency, which is from "outside" into the subpass. And we can read or write color
            vk::SubpassDependency dependencies[2];
            dependencies[0].srcSubpass = VK_SUBPASS_EXTERNAL;
            dependencies[0].dstSubpass = 0;
            dependencies[0].srcStageMask =
                    vk::PipelineStageFlagBits::eColorAttachmentOutput | vk::PipelineStageFlagBits::eEarlyFragmentTests;
            dependencies[0].srcAccessMask = vk::AccessFlags();
            dependencies[0].dstStageMask =
                    vk::PipelineStageFlagBits::eColorAttachmentOutput | vk::PipelineStageFlagBits::eEarlyFragmentTests;
            dependencies[0].dstAccessMask =
                    vk::AccessFlagBits::eColorAttachmentWrite | vk::AccessFlagBits::eDepthStencilAttachmentWrite;
            dependencies[0].dependencyFlags = vk::DependencyFlagBits::eByRegion;

            dependencies[1].srcSubpass = 0;
            dependencies[1].dstSubpass = VK_SUBPASS_EXTERNAL;
            dependencies[1].srcStageMask =
                    vk::PipelineStageFlagBits::eColorAttachmentOutput | vk::PipelineStageFlagBits::eEarlyFragmentTests;
            dependencies[1].srcAccessMask = vk::AccessFlags();
            dependencies[1].dstStageMask = vk::PipelineStageFlagBits::eTransfer;
            dependencies[1].dstAccessMask = vk::AccessFlagBits::eTransferRead;
            dependencies[1].dependencyFlags = vk::DependencyFlagBits::eByRegion;

            //array of 2 attachments, one for the color, and other for depth
            vk::AttachmentDescription attachments[3] = {aaColorAttachment, depthAttachment, sChColorAttachment};

            //3 attachments from attachments array
            _renderPassCI = _factory->createRenderPassCI(3, attachments,
                                                         1, &subpass,
                                                         1, dependencies);
            try {
                _renderPass = _factory->buildRenderPass(_renderPassCI);
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::RenderPass>>(_device, _renderPass));
            }
            catch (vk::SystemError err) {
                throw std::runtime_error("failed to create render pass!");
            }
            _createdRenderPass = true;
        }
    }

    //create the framebuffer with its attachments: fill _frameBuffer
    void OffScreenMainRenderPass::createFrameBuffer()
    {
        if (!_createdFrameBuffer)
        {
            if (!_inputAsAttachment)
            {
                //need to create the framebuffers to work with
                for (int i = 0; i < _bufferingFrames; ++i) {
                    //create the colorImage create info
                    auto schColorImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                                   _imageFormat,
                                                                   vk::ImageUsageFlagBits::eSampled |
                                                                   vk::ImageUsageFlagBits::eTransferDst |
                                                                   vk::ImageUsageFlagBits::eColorAttachment |
                                                                   vk::ImageUsageFlagBits::eTransferSrc,
                                                                   _width, _height, 1,
                                                                   1, 1, vk::SampleCountFlagBits::e1);


                    //creating the colorImage itself
                    auto schAllocatedColorImage = _factory->allocateImage(schColorImageCI);
                    _deletorQueue->push(make_shared<VmaImageDestroyer>(_globals->getCore()->vmaAllocator,
                                                                       schAllocatedColorImage.vkImage,
                                                                       schAllocatedColorImage.memoryAllocation));

                    //creating the optimized colorImageView create info for depth maps
                    auto schColorImageViewCI = _factory->createImageViewCI(schAllocatedColorImage.vkImage,
                                                                           _imageFormat,
                                                                           vk::ImageViewType::e2D,
                                                                           vk::ComponentSwizzle::eR,
                                                                           vk::ComponentSwizzle::eG,
                                                                           vk::ComponentSwizzle::eB,
                                                                           vk::ComponentSwizzle::eA,
                                                                           vk::ImageAspectFlagBits::eColor,
                                                                           0, 1, 0, 1);

                    //creating the colorImageView
                    auto schColorImageView = _factory->buildImageView(schColorImageViewCI);
                    _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::ImageView>>(_device, schColorImageView));

                    //CREATING the ANTIALIASING image
                    //create the colorImage create info
                    auto antiAliasingImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                                       _imageFormat,
                                                                       vk::ImageUsageFlagBits::eSampled |
                                                                       vk::ImageUsageFlagBits::eTransferDst |
                                                                       vk::ImageUsageFlagBits::eColorAttachment,
                                                                       _width, _height, 1,
                                                                       1, 1, _globals->getCore()->vkAntiAliasing);


                    //creating the colorImage itself
                    auto aaAllocatedColorImage = _factory->allocateImage(antiAliasingImageCI);

                    //creating the optimized colorImageView create info for depth maps
                    auto aaColorImageViewCI = _factory->createImageViewCI(aaAllocatedColorImage.vkImage,
                                                                          _imageFormat,
                                                                          vk::ImageViewType::e2D,
                                                                          vk::ComponentSwizzle::eR,
                                                                          vk::ComponentSwizzle::eG,
                                                                          vk::ComponentSwizzle::eB,
                                                                          vk::ComponentSwizzle::eA,
                                                                          vk::ImageAspectFlagBits::eColor,
                                                                          0, 1, 0, 1);

                    //creating the colorImageView
                    auto aaColorImageView = _factory->buildImageView(aaColorImageViewCI);



                    //create the colorImage create info
                    auto depthImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                                vk::Format::eD32Sfloat,
                                                                vk::ImageUsageFlagBits::eDepthStencilAttachment |
                                                                vk::ImageUsageFlagBits::eSampled,
                                                                _width, _height, 1,
                                                                1, 1, _globals->getCore()->vkAntiAliasing);


                    //creating the image itself
                    auto depthImage = _factory->allocateImage(depthImageCI);

                    //creating the optimized colorImageView create info for depth maps
                    auto depthImageViewCI = _factory->createImageViewCI(depthImage.vkImage,
                                                                        vk::Format::eD32Sfloat,
                                                                        vk::ImageViewType::e2D,
                                                                        vk::ComponentSwizzle::eR,
                                                                        vk::ComponentSwizzle::eG,
                                                                        vk::ComponentSwizzle::eB,
                                                                        vk::ComponentSwizzle::eA,
                                                                        vk::ImageAspectFlagBits::eDepth,
                                                                        0, 1, 0, 1);

                    //creating the colorImageView
                    auto depthImageView = _factory->buildImageView(depthImageViewCI);

                    vk::ImageView fbAttachments[3] = {aaColorImageView, depthImageView, schColorImageView};

                    //the output is the attachment
                    vk::FramebufferCreateInfo frameBufferCI = _factory->createFrameBufferCI(_renderPass,
                                                                                            _width,
                                                                                            _height,
                                                                                            3,
                                                                                            fbAttachments);

                    //building the framebuffer
                    _frameBuffer[i] = _factory->buildFrameBuffer(frameBufferCI);

                    //saving all to output
                    _output[i]->setColorImage(schAllocatedColorImage.vkImage);
                    _output[i]->setColorImageView(schColorImageView);
                    _output[i]->setDepthImage(depthImage.vkImage);
                    _output[i]->setDepthImageView(depthImageView);
                    _output[i]->setFramebuffer(_frameBuffer[i]);
                    _output[i]->setFramebufferCreateInfo(frameBufferCI);
                }
            } else {
                //need to create the framebuffers to work with
                for (int i = 0; i < _bufferingFrames; ++i) {
                    //CREATING the ANTIALIASING image
                    //create the colorImage create info
                    auto antiAliasingImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                                       _imageFormat,
                                                                       vk::ImageUsageFlagBits::eSampled |
                                                                       vk::ImageUsageFlagBits::eTransferDst |
                                                                       vk::ImageUsageFlagBits::eColorAttachment,
                                                                       _width, _height, 1,
                                                                       1, 1, _globals->getCore()->vkAntiAliasing);


                    //creating the colorImage itself
                    auto aaAllocatedColorImage = _factory->allocateImage(antiAliasingImageCI);

                    //creating the optimized colorImageView create info for depth maps
                    auto aaColorImageViewCI = _factory->createImageViewCI(aaAllocatedColorImage.vkImage,
                                                                          _imageFormat,
                                                                          vk::ImageViewType::e2D,
                                                                          vk::ComponentSwizzle::eR,
                                                                          vk::ComponentSwizzle::eG,
                                                                          vk::ComponentSwizzle::eB,
                                                                          vk::ComponentSwizzle::eA,
                                                                          vk::ImageAspectFlagBits::eColor,
                                                                          0, 1, 0, 1);

                    //creating the colorImageView
                    auto aaColorImageView = _factory->buildImageView(aaColorImageViewCI);


                    vk::ImageView fbAttachments[3] = {aaColorImageView, _input[i]->getDepthImageView(),
                                                      _input[i]->getColorImageView()};

                    //the output is the attachment
                    vk::FramebufferCreateInfo frameBufferCI = _factory->createFrameBufferCI(_renderPass,
                                                                                            _width,
                                                                                            _height,
                                                                                            3,
                                                                                            fbAttachments);

                    _frameBuffer[i] = _factory->buildFrameBuffer(frameBufferCI);

                    //saving all to output
                    _output[i]->setColorImage(_input[i]->getColorImage());
                    _output[i]->setColorImageView(_input[i]->getColorImageView());
                    _output[i]->setDepthImage(_input[i]->getDepthImage());
                    _output[i]->setDepthImageView(_input[i]->getDepthImageView());
                    _output[i]->setFramebuffer(_frameBuffer[i]);
                    _output[i]->setFramebufferCreateInfo(frameBufferCI);
                }
            }
            _createdFrameBuffer = true;
        }
    }
}