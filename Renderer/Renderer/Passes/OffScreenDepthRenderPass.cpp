//
// Created by Enrique on 13/01/2022.
//

#include "OffScreenDepthRenderPass.h"

namespace scraphat::render::vulkan
{
    OffScreenDepthRenderPass::OffScreenDepthRenderPass(shared_ptr<Globals> globals, int bufferingFrames):
            IScreenRenderPass(globals, bufferingFrames)
    {

    }

    //each need to create the subpass desc:
    //Attachments references
    //create the subpass desc: _subpassDesc
    void OffScreenDepthRenderPass::createRenderPass()
    {
        if (!_createdRenderPass) {
            vk::AttachmentDescription _depthAttachment;
            // Depth attachment
            _depthAttachment = _factory->createAttachmentDesc(vk::Format::eD32Sfloat,
                                                              {},
                                                              vk::SampleCountFlagBits::e1,
                                                              vk::AttachmentLoadOp::eClear,
                                                              vk::AttachmentStoreOp::eStore,
                                                              vk::AttachmentLoadOp::eClear,
                                                              vk::AttachmentStoreOp::eDontCare,
                                                              vk::ImageLayout::eUndefined,
                                                              vk::ImageLayout::eShaderReadOnlyOptimal);
            vk::AttachmentReference _depthAttachRef;
            _depthAttachRef.attachment = 0;
            _depthAttachRef.layout = vk::ImageLayout::eDepthStencilAttachmentOptimal;

            //TODO: setup this, because will use AO and SM
            //we are going to create 1 subpass, which is the minimum you can do
            vk::SubpassDescription subpass = _factory->createSubpassDesc(vk::PipelineBindPoint::eGraphics, {},
                                                                         0,
                                                                         NULL,
                                                                         0,
                                                                         NULL,
                                                                         NULL,
                                                                         &_depthAttachRef);

            //1 dependency, which is from "outside" into the subpass. And we can read or write color
            vk::SubpassDependency dependencies[2];
            dependencies[0].srcSubpass = VK_SUBPASS_EXTERNAL;
            dependencies[0].dstSubpass = 0;
            dependencies[0].srcStageMask = vk::PipelineStageFlagBits::eFragmentShader;
            dependencies[0].dstStageMask = vk::PipelineStageFlagBits::eEarlyFragmentTests;
            dependencies[0].srcAccessMask = vk::AccessFlagBits::eShaderRead;
            dependencies[0].dstAccessMask = vk::AccessFlagBits::eDepthStencilAttachmentWrite;
            dependencies[0].dependencyFlags = vk::DependencyFlagBits::eByRegion;

            dependencies[1].srcSubpass = 0;
            dependencies[1].dstSubpass = VK_SUBPASS_EXTERNAL;
            dependencies[1].srcStageMask = vk::PipelineStageFlagBits::eLateFragmentTests;
            dependencies[1].dstStageMask = vk::PipelineStageFlagBits::eFragmentShader;
            dependencies[1].srcAccessMask = vk::AccessFlagBits::eDepthStencilAttachmentWrite;
            dependencies[1].dstAccessMask = vk::AccessFlagBits::eShaderRead;
            dependencies[1].dependencyFlags = vk::DependencyFlagBits::eByRegion;

            vk::SubpassDescription _subpassDesc;
            _subpassDesc.pipelineBindPoint = vk::PipelineBindPoint::eGraphics;
            _subpassDesc.pDepthStencilAttachment = &_depthAttachRef;
            _subpassDesc.colorAttachmentCount = 0;
            _subpassDesc.pColorAttachments = NULL;
            _subpassDesc.inputAttachmentCount = 0;
            _subpassDesc.pInputAttachments = NULL;
            _subpassDesc.pResolveAttachments = NULL;
            _subpassDesc.preserveAttachmentCount = 0;
            _subpassDesc.pPreserveAttachments = NULL;

            _renderPassCI = _factory->createRenderPassCI(
                    1, &_depthAttachment,
                    1, &_subpassDesc,
                    2, dependencies);

            try {
                _renderPass = _factory->buildRenderPass(_renderPassCI);
            }
            catch (vk::SystemError err) {
                throw std::runtime_error("Failed to create Shadow Map Render Pass!");
            }
            _createdRenderPass = true;
        }

    }

    //create the framebuffer with its attachments: fill _frameBuffer
    void OffScreenDepthRenderPass::createFrameBuffer() {
        if (!_createdFrameBuffer) {
            //need to create the framebuffers to work with
            for (int i = 0; i < _bufferingFrames; ++i) {
                //create the colorImage create info
                auto depthImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                            vk::Format::eD32Sfloat,
                                                            vk::ImageUsageFlagBits::eDepthStencilAttachment |
                                                            vk::ImageUsageFlagBits::eSampled,
                                                            _width, _height, 1,
                                                            1, 1, vk::SampleCountFlagBits::e1);


                //creating the image itself
                auto depthImage = _factory->allocateImage(depthImageCI);

                _output[i]->setColorImage(depthImage.vkImage);
                _output[i]->setDepthImage(depthImage.vkImage);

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

                _output[i]->setColorImageView(depthImageView);
                _output[i]->setDepthImageView(depthImageView);
                vk::ImageView fbAttachments[1] = {depthImageView};

                //the output is the attachment
                vk::FramebufferCreateInfo frameBufferCI = _factory->createFrameBufferCI(_renderPass,
                                                                                        _width,
                                                                                        _height,
                                                                                        1,
                                                                                        fbAttachments);

                _frameBuffer[i] = _factory->buildFrameBuffer(frameBufferCI);

                //saving framebuffer
                _output[i]->setFramebuffer(_frameBuffer[i]);
                _output[i]->setFramebufferCreateInfo(frameBufferCI);
            }
            _createdFrameBuffer = true;
        }
    }
}