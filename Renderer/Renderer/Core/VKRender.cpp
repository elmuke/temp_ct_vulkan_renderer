//
// Created by Enrique on 26/06/2021.
//

#include <Factory/VKFactory.h>

#include <utility>
#include "VKRender.h"
#include "VKSwapChainBuilder.h"


namespace scraphat::render::vulkan
{
    VKRender::VKRender(const shared_ptr<Globals>& globals) :
            _descPoolManager(globals->getCore()->vkDevice)
    {
        _globals = globals;

        _vkDeletionQueue = make_shared<DeletorQueue>();

        //create e factory to enqueue deletors
        _factory = make_shared<VKFactory>(_globals->getCore(), _vkDeletionQueue, true);
        _device = _globals->getCore()->vkDevice;
        _gpuProperties = _globals->getCore()->vkPhysicalDevice.getProperties();

        for (auto & i : _frameData)
            i = make_shared<FrameData>();
    }

    int VKRender::getFrameOverlap()
    {
        return FRAME_OVERLAP;
    }

    void VKRender::bindImageBarrier(vk::PipelineStageFlags sourceFlag,
                                    vk::PipelineStageFlags dstFlag,
                                    vk::DependencyFlagBits dependencyFlags,
                                    vk::ImageMemoryBarrier imageBarrier)
    {
        _currentFrameData->commandBuffer.pipelineBarrier(sourceFlag,
                                                         dstFlag,
                                                         dependencyFlags,
                                                         0, NULL,
                                                         0, NULL,
                                                         1, &imageBarrier);
    }

    vk::RenderPassCreateInfo VKRender::getRenderPassCreateInfo()
    {
        return _renderPassCI;
    }

    //put render color
    void VKRender::setBackgroundColor(float r, float g, float b, float a)
    {
        _backgroundColor = {r, g, b, a};
    }

    void VKRender::setBackgroundColor(glm::vec4 color)
    {
        _backgroundColor = color;
    }

    //get render color
    glm::vec4 VKRender::getBackgroundColor()
    {
        return _backgroundColor;
    }

    // Initializes the Device and rendering structures
    // UINT width: Width of the rendering surface
    // UINT height: Height of the rendering surface
    void VKRender::init(unsigned int width, unsigned int height)
    {
        _frameNumber = 0;
        _height = height;
        _width = width;

        std::array<float, 4> back = {_backgroundColor.x, _backgroundColor.y, _backgroundColor.z, _backgroundColor.w};
        _clearValues[0].color = vk::ClearColorValue(back);

        //clear depth at 1
        _clearValues[1].depthStencil.depth = 1.0f;
        _clearValues[1].depthStencil.stencil = 1;

        //build the swapChain and store the resources on _swapChain
        VKSwapChainBuilder builder(_globals->getCore(),
                                   _factory,
                                   _vkDeletionQueue);
        builder.build();
        _swapChain = builder.get();

        //store Swap Chain Extent
        _globals->getCore()->vkSwapChainExtent = _swapChain->vkExtent;

        createDefaultRenderPass();
        initFrameBuffers();
        createCommandBuffers();
        initSyncStructs();

        //create all descriptors..
        createDescriptors();
        initTransitionLayoutStructs();
    }

    void VKRender::initTransitionLayoutStructs()
    {
        auto size = _swapChain->vkSwapchainImages.size();
        _colorImageRange.resize(size);
        _depthImageRange.resize(size);
        _colorSampledBarrierBefore.resize(size);
        _colorSampledBarrierAfter.resize(size);
        _depthBarrierBefore.resize(size);
        _depthBarrierAfter.resize(size);

        for (int i=0; i<size; ++i)
        {
            //Transition layout to put the images in General Mode
            _colorImageRange[i].levelCount = 1;
            _colorImageRange[i].layerCount = 1;
            _colorImageRange[i].aspectMask = vk::ImageAspectFlagBits::eColor;

            _depthImageRange[i].levelCount = 1;
            _depthImageRange[i].layerCount = 1;
            _depthImageRange[i].aspectMask = vk::ImageAspectFlagBits::eDepth;


            //All images used in swapchain will start in GENERAL LAYOUT
            _colorSampledBarrierBefore[i].image = _swapChain->schSampleImages.at(i);
            _colorSampledBarrierBefore[i].oldLayout = vk::ImageLayout::eUndefined;
            _colorSampledBarrierBefore[i].newLayout = vk::ImageLayout::eGeneral;
            _colorSampledBarrierBefore[i].srcAccessMask = vk::AccessFlagBits::eTransferWrite;
            _colorSampledBarrierBefore[i].dstAccessMask = vk::AccessFlagBits::eTransferWrite;
            _colorSampledBarrierBefore[i].subresourceRange = _colorImageRange[i];

            _depthBarrierBefore[i].image = _swapChain->vkDepthImage.at(i).vkImage;
            _depthBarrierBefore[i].oldLayout = vk::ImageLayout::eUndefined;
            _depthBarrierBefore[i].newLayout = vk::ImageLayout::eGeneral;
            _depthBarrierBefore[i].srcAccessMask = vk::AccessFlagBits::eTransferWrite;
            _depthBarrierBefore[i].dstAccessMask = vk::AccessFlagBits::eTransferWrite;
            _depthBarrierBefore[i].subresourceRange = _depthImageRange[i];


            //AFTER clearing the images the Layout will be:
            //swapchain image: eColorAttachmentOptimal
            //ant aliasing temporal image: eColorAttachmentOptimal
            //depth image: eDepthStencilAttachmentOptimal
            _colorSampledBarrierAfter[i].image = _swapChain->schSampleImages.at(i);
            _colorSampledBarrierAfter[i].oldLayout = vk::ImageLayout::eGeneral;
            _colorSampledBarrierAfter[i].newLayout = vk::ImageLayout::eColorAttachmentOptimal;
            _colorSampledBarrierAfter[i].srcAccessMask = vk::AccessFlagBits::eTransferWrite;
            _colorSampledBarrierAfter[i].dstAccessMask = vk::AccessFlagBits::eTransferWrite;
            _colorSampledBarrierAfter[i].subresourceRange = _colorImageRange[i];

            _depthBarrierAfter[i].image = _swapChain->vkDepthImage.at(i).vkImage;
            _depthBarrierAfter[i].oldLayout = vk::ImageLayout::eGeneral;
            _depthBarrierAfter[i].newLayout = vk::ImageLayout::eDepthStencilAttachmentOptimal;
            _depthBarrierAfter[i].srcAccessMask = vk::AccessFlagBits::eTransferWrite;
            _depthBarrierAfter[i].dstAccessMask = vk::AccessFlagBits::eTransferWrite;
            _depthBarrierAfter[i].subresourceRange = _depthImageRange[i];
        }

    }

    unsigned int VKRender::getHeight() const
    {
        return _height;
    }

    unsigned int VKRender::getWidth() const
    {
        return _width;
    }

    int VKRender::getCurrentFramePosition() const
    {
        return _frameNumber % FRAME_OVERLAP;
    }

    shared_ptr<FrameData> VKRender::getCurrentFrame()
    {
        return _frameData[getCurrentFramePosition()];
    }

    shared_ptr<FrameData> VKRender::getFrameData(int idx)
    {
        return _frameData[idx];
    }

    void VKRender::draw(const shared_ptr<VKModel>& model)
    {
        auto constants = model->getTexturePushConstants();

        //upload the mesh to the gpu via pushconstants
        if (constants != nullptr)
            _currentFrameData->commandBuffer.pushConstants(_runningLayout,
                                                           vk::ShaderStageFlagBits::eFragment |
                                                           vk::ShaderStageFlagBits::eVertex,
                                                           0,
                                                           sizeof(ModelPushConstants), constants.get());

        VkDeviceSize offset = 0;
        vk::Buffer vertexBuffer = model->getVertexBuffer().vkBuffer;
        _currentFrameData->commandBuffer.bindVertexBuffers(0, 1, &vertexBuffer, &offset);
        _currentFrameData->commandBuffer.draw(model->getFacesQtty() * 3, 1, 0, 1);
    }

    void VKRender::initTextureLibrary()
    {
        for (auto & data : _frameData)
        {
            auto descMan = data->descManager;
            descMan->setTextureLibrary(_textureLibrary);
            descMan->initTextureLibrary();
        }
    }

    void VKRender::setTextureLibrary(shared_ptr<vector<vk::ImageView>> textures)
    {
        _textureLibrary = textures;
    }

    shared_ptr<vector<vk::DescriptorSetLayout>> VKRender::getDescSetsLayout()
    {
        return _descSetsLayout;
    }

    void VKRender::setAlbedoSampler(vk::Sampler albedo)
    {
        _albedoSampler = albedo;
    }

    void VKRender::setNMapSampler(vk::Sampler nMap)
    {
        _nMapSampler = nMap;
    }

    void VKRender::createDefaultRenderPass()
    {
        //we define an attachment description for our main color _image
        //the attachment is loaded as "clear" when renderpass start
        //the attachment is stored when renderpass ends
        //the attachment layout starts as "undefined", and transitions to "Present" so its possible to display it
        //we dont care about stencil, and dont use multisampling
        vk::AttachmentDescription colorAttachment = _factory->createAttachmentDesc(_swapChain->vkSwapchainImageFormat,
                                                                                   {},
                                                                                   _globals->getCore()->vkAntiAliasing,
                                                                                   vk::AttachmentLoadOp::eClear,
                                                                                   vk::AttachmentStoreOp::eStore,
                                                                                   vk::AttachmentLoadOp::eDontCare,
                                                                                   vk::AttachmentStoreOp::eDontCare,
                                                                                   vk::ImageLayout::eUndefined,
                                                                                   vk::ImageLayout::eColorAttachmentOptimal);

        vk::AttachmentReference colorAttachRef = {};
        colorAttachRef.attachment = 0;
        colorAttachRef.layout = vk::ImageLayout::eColorAttachmentOptimal;

        // Depth attachment
        vk::AttachmentDescription depthAttachment = _factory->createAttachmentDesc(_swapChain->vkDepthFormat,
                                                                                   {},
                                                                                   _globals->getCore()->vkAntiAliasing,
                                                                                   vk::AttachmentLoadOp::eClear,
                                                                                   vk::AttachmentStoreOp::eStore,
                                                                                   vk::AttachmentLoadOp::eClear,
                                                                                   vk::AttachmentStoreOp::eDontCare,
                                                                                   vk::ImageLayout::eUndefined,
                                                                                   vk::ImageLayout::eDepthStencilAttachmentOptimal);

        vk::AttachmentReference depthAttachRef = {};
        depthAttachRef.attachment = 1;
        depthAttachRef.layout = vk::ImageLayout::eDepthStencilAttachmentOptimal;

        vk::AttachmentDescription sChColorAttachment = _factory->createAttachmentDesc(
                _swapChain->vkSwapchainImageFormat,
                {},
                vk::SampleCountFlagBits::e1,
                vk::AttachmentLoadOp::eDontCare,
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

        _renderPassCI = _factory->createRenderPassCI(3, attachments,
                                                     1, &subpass,
                                                     1, &dependency);
        try
        {
            _renderPass = _factory->buildRenderPass(_renderPassCI);
        }
        catch (vk::SystemError& err)
        {
            throw std::runtime_error("failed to create render pass!");
        }
    }

    void VKRender::initFrameBuffers()
    {
        vk::FramebufferCreateInfo frameBufferCI =
                _factory->createFrameBufferCI(_renderPass,
                                              _globals->getCore()->vkSwapChainExtent);

        uint32_t schImageCount = _swapChain->vkSwapchainImages.size();

        //resize to the amount of images in the swapchain
        _swapChain->vkFrameBuffer.resize(schImageCount);
        _swapChain->schSampleImages.resize(schImageCount);
        _swapChain->schSampleImageView.resize(schImageCount);

        for (int i = 0; i < schImageCount; i++)
        {
            //color image for Anti Aliasing
            //create the colorImage create info
            auto colorImageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                        _swapChain->vkSwapchainImageFormat,
                                                        vk::ImageUsageFlagBits::eTransferDst |
                                                        vk::ImageUsageFlagBits::eColorAttachment,
                                                        _width, _height, 1,
                                                        1, 1, _globals->getCore()->vkAntiAliasing);


            //creating the colorImage itself
            auto allocatedColorImage = _factory->allocateImage(colorImageCI);
            _swapChain->schSampleImages[i] = allocatedColorImage.vkImage;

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
            _swapChain->schSampleImageView[i] = colorImageView;

            //need to attach the _image view of the swapchain and the depth _image view
            vk::ImageView attachments[3] =
                    {_swapChain->schSampleImageView[i],
                     _swapChain->vkDepthImageView[i],
                     _swapChain->vkSwapchainImageViews[i]};

            frameBufferCI.pAttachments = attachments;
            frameBufferCI.attachmentCount = 3;

            _swapChain->vkFrameBuffer[i] = _factory->buildFrameBuffer(frameBufferCI);

            _vkDeletionQueue->push(
                    make_shared<VKDeviceChildDestroyer<vk::ImageView>>(_device, _swapChain->vkSwapchainImageViews[i]));
        }
    }

    void VKRender::createCommandBuffers()
    {
        //create a command pool for commands submitted to the graphics queue.
        //we also want the pool to allow for resetting of individual command buffers
        vk::CommandPoolCreateInfo commandPoolCI = _factory->createCommandPoolCI(
                _globals->getCore()->vkGraphicsQueueFamily,
                vk::CommandPoolCreateFlagBits::eResetCommandBuffer);

        for (auto & data : _frameData)
        {
            data->commandPool = _factory->buildCommandPool(commandPoolCI);
            //allocate the default command buffer that we will use for rendering
            vk::CommandBufferAllocateInfo cmdAllocInfo = _factory->createCommandBufferAllocatedCI(
                    data->commandPool);

            data->commandBuffer = _factory->buildCommandBuffer(cmdAllocInfo);
        }
    }

    void VKRender::initSyncStructs()
    {
        //create synchronization structures
        //one fence to control when the gpu has finished rendering the frame,
        //and 2 semaphores to synchronize rendering with swapchain
        //we want the fence to start signalled so we can wait on it on the first frame
        vk::FenceCreateInfo fenceCreateInfo = _factory->createFenceCI(vk::FenceCreateFlagBits::eSignaled);
        vk::SemaphoreCreateInfo semaphoreCreateInfo = _factory->createSemaphoreCI({});


        for (auto & data : _frameData)
        {
            data->renderFence = _factory->buildFence(fenceCreateInfo);
            data->presentSemaphore = _factory->buildSemaphore(semaphoreCreateInfo);
            data->renderSemaphore = _factory->buildSemaphore(semaphoreCreateInfo);
        }
    }

    void VKRender::createDescriptors()
    {
        _descPoolManager.addDescSize({vk::DescriptorType::eUniformBuffer, DESCRIPTOR_POOL_SIZES::GLOBAL_BUFFER});
        _descPoolManager.addDescSize({vk::DescriptorType::eUniformBuffer, DESCRIPTOR_POOL_SIZES::FB_BUFFER});
        _descPoolManager.addDescSize({vk::DescriptorType::eCombinedImageSampler, DESCRIPTOR_POOL_SIZES::TEXTURE_LIB});
        _descPoolManager.addDescSize({vk::DescriptorType::eCombinedImageSampler, DESCRIPTOR_POOL_SIZES::PBR_SET});
        _descPoolManager.addDescSize({vk::DescriptorType::eCombinedImageSampler, DESCRIPTOR_POOL_SIZES::TEMPORAL_SET});
        _descPoolManager.addDescSize({vk::DescriptorType::eCombinedImageSampler, DESCRIPTOR_POOL_SIZES::CUBEMAP_SET});
        _descPoolManager.init();

        shared_ptr<DescriptorManager> descMan;

        for (auto & data : _frameData)
        {
            data->init(_globals);
            descMan = data->descManager;
//            descMan->setTextureLibrary(_textureLibrary);
            descMan->setAlbedoSampler(_albedoSampler);
            descMan->setNMapSampler(_nMapSampler);
            descMan->setDescriptorPool(_descPoolManager.getDescPool());
            descMan->init();
        }

        _descSetsLayout = _frameData[0]->descManager->getDescSetsLayout();
    }

    shared_ptr<SwapChain> VKRender::getSwapChain()
    {
        return _swapChain;
    }

    vk::Framebuffer VKRender::getCurrentSwapchainFB()
    {
        return _swapChain->vkFrameBuffer[_swapChainImageIndex];
    }

    int VKRender::getCurrentSwapchainIndex()
    {
        return _swapChainImageIndex;
    }

    vk::Image VKRender::getCurrentSwapchainImage()
    {
        return _swapChain->vkSwapchainImages[_swapChainImageIndex];
    }

    vk::ImageView VKRender::getCurrentSwapchainImageView()
    {
        return _swapChain->vkSwapchainImageViews.at(_swapChainImageIndex);
    }

    void VKRender::beginFrame()
    {
        _runningCommandBuffer = true;
        //getting the current frameData..
        _currentFrameData = getCurrentFrame();

        //clear the _image..
        //wait until the gpu has finished rendering the last frame. Timeout of 1 second
        VK_CHECK(_device.waitForFences(1, &_currentFrameData->renderFence, true, FRAME_WAIT));
        VK_CHECK(_device.resetFences(1, &_currentFrameData->renderFence));

        //now that we are sure that the commands finished executing, we can safely reset the command buffer to begin recording again.
        _currentFrameData->commandBuffer.reset();

        //request _image from the swapChain
        VK_CHECK(_device.acquireNextImageKHR(_swapChain->vkSwapChain, FRAME_WAIT, _currentFrameData->presentSemaphore,
                                             nullptr, &_swapChainImageIndex));

        //begin the command buffer recording. We will use this command buffer exactly once, so we want to let vulkan know that
        auto cmdBeginCI = _factory->createCommandBufferBeginInfo(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

        VK_CHECK(_currentFrameData->commandBuffer.begin(&cmdBeginCI));

        //creating a barrier to transfer the dst image to a state ready to clear
        bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                         vk::PipelineStageFlagBits::eTransfer,
                         vk::DependencyFlagBits::eByRegion,
                         _colorSampledBarrierBefore[_swapChainImageIndex]);

        bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                         vk::PipelineStageFlagBits::eTransfer,
                         vk::DependencyFlagBits::eByRegion,
                         _depthBarrierBefore[_swapChainImageIndex]);

        _currentFrameData->commandBuffer.clearColorImage(
                _swapChain->schSampleImages.at(_swapChainImageIndex),
                vk::ImageLayout::eGeneral,
                &_clearValues[0].color,
                1,
                &_colorImageRange[_swapChainImageIndex]);

        _currentFrameData->commandBuffer.clearDepthStencilImage(
                _swapChain->vkDepthImage.at(_swapChainImageIndex).vkImage,
                vk::ImageLayout::eGeneral,
                &_clearValues[1].depthStencil,
                1,
                &_depthImageRange[_swapChainImageIndex]);


        bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                         vk::PipelineStageFlagBits::eTransfer,
                         vk::DependencyFlagBits::eByRegion,
                         _depthBarrierAfter[_swapChainImageIndex]);

        bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                         vk::PipelineStageFlagBits::eTransfer,
                         vk::DependencyFlagBits::eByRegion,
                         _colorSampledBarrierAfter[_swapChainImageIndex]);

    }

    void VKRender::endFrame()
    {
        //finalize the command buffer (we can no longer add commands, but it can now be executed)
        _currentFrameData->commandBuffer.end();

        //prepare the submission to the queue.
        //we want to wait on the _presentSemaphore, as that semaphore is signaled when the swapchain is ready
        //we will signal the _renderSemaphore, to signal that rendering has finished
        vk::SubmitInfo submit = _factory->createSubmitInfo(&_currentFrameData->commandBuffer);
        vk::PipelineStageFlags waitStage = vk::PipelineStageFlagBits::eColorAttachmentOutput;
        submit.pWaitDstStageMask = &waitStage;
        submit.waitSemaphoreCount = 1;
        submit.pWaitSemaphores = &_currentFrameData->presentSemaphore;

        submit.signalSemaphoreCount = 1;
        submit.pSignalSemaphores = &_currentFrameData->renderSemaphore;

        //submit command buffer to the queue and execute it.
        // _renderFence will now block until the graphic commands finish execution
        VK_CHECK(_globals->getCore()->vkGraphicsQueue.submit(1, &submit, _currentFrameData->renderFence));

        //prepare present
        // this will put the _image we just rendered to into the visible window.
        // we want to wait on the _renderSemaphore for that,
        // as its necessary that drawing commands have finished before the _image is displayed to the user
        vk::PresentInfoKHR presentInfo = _factory->createPresentInfo();
        presentInfo.pSwapchains = &_swapChain->vkSwapChain;
        presentInfo.swapchainCount = 1;

        presentInfo.pWaitSemaphores = &_currentFrameData->renderSemaphore;
        presentInfo.waitSemaphoreCount = 1;

        presentInfo.pImageIndices = &_swapChainImageIndex;

        VK_CHECK(_globals->getCore()->vkGraphicsQueue.presentKHR(&presentInfo));

        //increase the number of frames drawn
        _frameNumber++;
        _runningCommandBuffer = false;
    }

    void VKRender::registerPass(shared_ptr<IRenderPass> renderPass)
    {
        _currentPass = renderPass;
    }

    void VKRender::beginPass()
    {
        auto renderPass = _currentPass->getRenderPass();
        _currentFrameData->commandBuffer.beginRenderPass(renderPass->getRenderPassBeginInfo(),
                                                         vk::SubpassContents::eInline);

        _currentFrameData->commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics,
                                                      renderPass->getPipeline()->getPipeline());


        _currentPass->bind(_currentFrameData->commandBuffer);
        _runningLayout = renderPass->getPipeline()->getPipelineLayout();
    }

    void VKRender::endPass()
    {
        //finalize the render pass
        _currentFrameData->commandBuffer.endRenderPass();
        _currentPass = nullptr;
    }

    VKRender::~VKRender()
    {
        _device.waitIdle();
        if (_runningCommandBuffer)
            endFrame();
        _vkDeletionQueue->flush();
    }
}