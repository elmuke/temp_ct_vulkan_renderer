//
// Created by Enrique on 06/12/2021.
//

#include "OffScreenAuxRenderPass.h"
namespace scraphat::render::vulkan
{

    OffScreenAuxRenderPass::OffScreenAuxRenderPass(shared_ptr<Globals> globals, int bufferingFrames):
            IScreenRenderPass(globals, bufferingFrames)
    {

    }

    //each need to create the subpass desc:
    //Attachments references
    //create the subpass desc: _subpassDesc
    void OffScreenAuxRenderPass::createRenderPass()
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
                colorImageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
                depthImageLayout = vk::ImageLayout::eDepthStencilAttachmentOptimal;
            }

            vk::AttachmentDescription _colorAttachment = _factory->createAttachmentDesc(vk::Format::eR32G32B32A32Sfloat,
                                                                                        {},
                                                                                        vk::SampleCountFlagBits::e1,
                                                                                        attachmentLoadOp,
                                                                                        vk::AttachmentStoreOp::eStore,
                                                                                        vk::AttachmentLoadOp::eDontCare,
                                                                                        vk::AttachmentStoreOp::eDontCare,
                                                                                        colorImageLayout,
                                                                                        vk::ImageLayout::eShaderReadOnlyOptimal);
            vk::AttachmentReference _colorAttachRef = {};
            _colorAttachRef.attachment = 0;
            _colorAttachRef.layout = vk::ImageLayout::eColorAttachmentOptimal;

            // Depth attachment
            vk::AttachmentDescription _depthAttachment = _factory->createAttachmentDesc(vk::Format::eD32Sfloat,
                                                                                        {},
                                                                                        vk::SampleCountFlagBits::e1,
                                                                                        attachmentLoadOp,
                                                                                        vk::AttachmentStoreOp::eStore,
                                                                                        vk::AttachmentLoadOp::eClear,
                                                                                        vk::AttachmentStoreOp::eDontCare,
                                                                                        depthImageLayout,
                                                                                        vk::ImageLayout::eDepthStencilAttachmentOptimal);

            vk::AttachmentReference _depthAttachRef = {};
            _depthAttachRef.attachment = 1;
            _depthAttachRef.layout = vk::ImageLayout::eDepthStencilAttachmentOptimal;

            //TODO: setup this, because will use AO and SM
            //we are going to create 1 subpass, which is the minimum you can do
            vk::SubpassDescription subpass = _factory->createSubpassDesc(vk::PipelineBindPoint::eGraphics, {},
                                                                         0,
                                                                         NULL,
                                                                         1,
                                                                         &_colorAttachRef,
                                                                         NULL,
                                                                         &_depthAttachRef);

            //2 dependencies, which is from "outside" into the subpass.
            //and will use dependencies to let the image layout ready for next pass
            vk::SubpassDependency dependencies[2];
            dependencies[0].srcSubpass = VK_SUBPASS_EXTERNAL;
            dependencies[0].dstSubpass = 0;
            dependencies[0].srcStageMask = vk::PipelineStageFlagBits::eFragmentShader;
            dependencies[0].dstStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput;
            dependencies[0].srcAccessMask = vk::AccessFlagBits::eShaderRead;
            dependencies[0].dstAccessMask = vk::AccessFlagBits::eColorAttachmentWrite;
            dependencies[0].dependencyFlags = vk::DependencyFlagBits::eByRegion;

            dependencies[1].srcSubpass = 0;
            dependencies[1].dstSubpass = VK_SUBPASS_EXTERNAL;
            dependencies[1].srcStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput;
            dependencies[1].dstStageMask = vk::PipelineStageFlagBits::eFragmentShader;
            dependencies[1].srcAccessMask = vk::AccessFlagBits::eColorAttachmentWrite;
            dependencies[1].dstAccessMask = vk::AccessFlagBits::eShaderRead;
            dependencies[1].dependencyFlags = vk::DependencyFlagBits::eByRegion;

            vk::SubpassDescription _subpassDesc;
            _subpassDesc.pipelineBindPoint = vk::PipelineBindPoint::eGraphics;
            _subpassDesc.pDepthStencilAttachment = &_depthAttachRef;
            _subpassDesc.colorAttachmentCount = 1;
            _subpassDesc.pColorAttachments = &_colorAttachRef;
            _subpassDesc.inputAttachmentCount = 0;
            _subpassDesc.pInputAttachments = NULL;
            _subpassDesc.pResolveAttachments = NULL;
            _subpassDesc.preserveAttachmentCount = 0;
            _subpassDesc.pPreserveAttachments = NULL;

            vk::AttachmentDescription _attachReferences[2] = {_colorAttachment, _depthAttachment};

            _renderPassCI = _factory->createRenderPassCI(
                    2, _attachReferences,
                    1, &_subpassDesc,
                    2, dependencies);

            try {
                _renderPass = _factory->buildRenderPass(_renderPassCI);
            }
            catch (vk::SystemError err) {
                throw std::runtime_error("Failed to create Render Pass!");
            }
            _createdRenderPass = true;
        }

    }

    //create the framebuffer with its attachments: fill _frameBuffer
    void OffScreenAuxRenderPass::createFrameBuffer()
    {
        if (!_createdFrameBuffer)
        {

            //if not setup attachments then create the default framebuffers
            if (!_inputAsAttachment)
            {
                //need to create the framebuffers to work with
                for (int i=0; i<_bufferingFrames; ++i)
                {
                    //create the colorImage create info
                    auto colorImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                                vk::Format::eR32G32B32A32Sfloat,
                                                                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eColorAttachment,
                                                                _width, _height, 1,
                                                                1, 1, vk::SampleCountFlagBits::e1);

                    //creating the colorImage itself
                    auto allocatedColorImage = _factory->allocateImage(colorImageCI);

                    //creating the optimized colorImageView create info for depth maps
                    auto colorImageViewCI = _factory->createImageViewCI(allocatedColorImage.vkImage,
                                                                        vk::Format::eR32G32B32A32Sfloat,
                                                                        vk::ImageViewType::e2D,
                                                                        vk::ComponentSwizzle::eR,
                                                                        vk::ComponentSwizzle::eG,
                                                                        vk::ComponentSwizzle::eB,
                                                                        vk::ComponentSwizzle::eA,
                                                                        vk::ImageAspectFlagBits::eColor,
                                                                        0, 1, 0, 1);

                    //creating the colorImageView
                    auto colorImageView = _factory->buildImageView(colorImageViewCI);

                    //create the colorImage create info
                    auto depthImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                                vk::Format::eD32Sfloat,
                                                                vk::ImageUsageFlagBits::eDepthStencilAttachment | vk::ImageUsageFlagBits::eSampled,
                                                                _width, _height, 1,
                                                                1, 1, vk::SampleCountFlagBits::e1);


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

                    vk::ImageView fbAttachments[2] = {colorImageView, depthImageView};

                    //the output is the attachment
                    vk::FramebufferCreateInfo frameBufferCI = _factory->createFrameBufferCI(_renderPass,
                                                                                            _width,
                                                                                            _height,
                                                                                            2,
                                                                                            fbAttachments);

                    //building the framebuffer
                    _frameBuffer[i] = _factory->buildFrameBuffer(frameBufferCI);

                    //saving all to output
                    _output[i]->setColorImage(allocatedColorImage.vkImage);
                    _output[i]->setColorImageView(colorImageView);
                    _output[i]->setDepthImage(depthImage.vkImage);
                    _output[i]->setDepthImageView(depthImageView);
                    _output[i]->setFramebuffer(_frameBuffer[i]);
                    _output[i]->setFramebufferCreateInfo(frameBufferCI);
                }
            }
            else {
                //need to create the framebuffers to work with
                for (int i = 0; i < _bufferingFrames; ++i) {
                    vk::ImageView fbAttachments[2] = {_input[i]->getColorImageView(), _input[i]->getDepthImageView()};

                    //the output is the attachment
                    vk::FramebufferCreateInfo frameBufferCI = _factory->createFrameBufferCI(_renderPass,
                                                                                            _width,
                                                                                            _height,
                                                                                            2,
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