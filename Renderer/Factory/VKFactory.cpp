//
// Created by Enrique on 24/06/2021.
//
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include "VKFactory.h"
namespace scraphat::render::vulkan {

    VKFactory::VKFactory(shared_ptr<VKCore> core, bool enqueueDeletion)
    {
        _core = std::move(core);
        _device = _core->vkDevice;
        _deletorQueue = _core->vkDeletionQueue;
        _enqueueDelete = enqueueDeletion;
    }

    VKFactory::VKFactory(shared_ptr<VKCore> core, shared_ptr<DeletorQueue> queue, bool enqueueDeletion)
    {
        _core = std::move(core);
        _deletorQueue = queue;
        _device = _core->vkDevice;
        _enqueueDelete = enqueueDeletion;
    }

    vk::DescriptorSetLayout VKFactory::buildDescriptorSetLayout(vk::DescriptorSetLayoutCreateInfo dslCI)
    {
        auto descSetLayout = _device.createDescriptorSetLayout(dslCI);
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::DescriptorSetLayout>>(_device, descSetLayout));
        return descSetLayout;
    }

    vk::CommandPool VKFactory::buildCommandPool(vk::CommandPoolCreateInfo commandPoolCI)
    {
        auto commandPool = _device.createCommandPool(commandPoolCI);
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::CommandPool>>(_device, commandPool));
        return commandPool;
    }

    vk::CommandBuffer VKFactory::buildCommandBuffer(vk::CommandBufferAllocateInfo commandBufferCI)
    {
        auto commandBuffer = _device.allocateCommandBuffers(commandBufferCI).at(0);
//        if (_enqueueDelete)
//            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::CommandBuffer>>(_device, commandBuffer));
        return commandBuffer;
    }

    vk::Fence VKFactory::buildFence(vk::FenceCreateInfo fenceCI)
    {
        auto fence = _device.createFence(fenceCI);
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::Fence>>(_device, fence));
        return fence;
    }

    vk::Semaphore VKFactory::buildSemaphore(vk::SemaphoreCreateInfo semaphoreCI)
    {
        auto semaphore = _device.createSemaphore(semaphoreCI);
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::Semaphore>>(_device, semaphore));
        return semaphore;
    }

    void VKFactory::setDeletor(shared_ptr<DeletorQueue> queue)
    {
        _deletorQueue = queue;
    }

    void VKFactory::enqueueDeleteObjects(bool enqueue)
    {
        _enqueueDelete = enqueue;
    }

    /*
     * it is recommended to use ONLY one allocator per instance in VULKAN
     * */
    VmaAllocator VKFactory::createVmaAllocator() {
        //initialize the memory allocator
        VmaAllocatorCreateInfo allocatorInfo = { };

        VmaVulkanFunctions vulkanFunctions = {};
        vulkanFunctions.vkGetInstanceProcAddr = &vkGetInstanceProcAddr;
        vulkanFunctions.vkGetDeviceProcAddr = &vkGetDeviceProcAddr;

//        allocatorInfo.vulkanApiVersion = VK_API_VERSION_1_3;
        allocatorInfo.physicalDevice = _core->vkPhysicalDevice;
        allocatorInfo.device = _core->vkDevice;
        allocatorInfo.instance = _core->vkInstance;
        allocatorInfo.pVulkanFunctions = &vulkanFunctions;
        VmaAllocator allocator;
        vmaCreateAllocator(&allocatorInfo, &allocator);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaAllocatorDestroyer>(allocator));

        return allocator;
    }

    vk::PresentInfoKHR VKFactory::createPresentInfo() {
        vk::PresentInfoKHR info = {};
        info.pNext = nullptr;
        info.pNext = nullptr;
        info.swapchainCount = 0;
        info.pSwapchains = nullptr;
        info.pWaitSemaphores = nullptr;
        info.waitSemaphoreCount = 0;
        info.pImageIndices = nullptr;

        return info;
    }

    vk::RenderPassBeginInfo VKFactory::createRenderPassBeginCI(
            vk::RenderPass renderPass,
            vk::Extent2D windowExtent,
            vk::Framebuffer framebuffer,
            int clearValueCount) {
        vk::RenderPassBeginInfo info = {};
        info.renderPass = renderPass;
        info.renderArea.offset.x = 0;
        info.renderArea.offset.y = 0;
        info.renderArea.extent = windowExtent;
        info.clearValueCount = clearValueCount;
        info.pClearValues = nullptr;
        info.framebuffer = framebuffer;

        return info;
    }

    vk::FramebufferCreateInfo VKFactory::createFrameBufferCI(vk::RenderPass renderPass,
                                                             vk::Extent2D extent,
                                                             int layers) {
        vk::FramebufferCreateInfo info = {};
        info.pNext = nullptr;

        info.renderPass = renderPass;
        info.attachmentCount = 1;
        info.width = extent.width;
        info.height = extent.height;
        info.layers = layers;

        return info;
    }

    vk::FramebufferCreateInfo VKFactory::createFrameBufferCI(vk::RenderPass renderPass,
                                                             int width, int height,
                                                             int attachmentCount,
                                                             vk::ImageView* pAttachments,
                                                             int layers,
                                                             vk::FramebufferCreateFlags flags)
    {
        vk::FramebufferCreateInfo fbCI;
        fbCI.renderPass = renderPass;
        fbCI.attachmentCount = attachmentCount;
        fbCI.pAttachments = pAttachments;
        fbCI.width = width;
        fbCI.height = height;
        fbCI.layers = layers;
        fbCI.flags = flags;
        return fbCI;
    }

    vk::Framebuffer VKFactory::buildFrameBuffer(vk::FramebufferCreateInfo fbCreateInfo)
    {
        vk::Framebuffer fb;
        try {
            fb = _core->vkDevice.createFramebuffer(fbCreateInfo);

            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::Framebuffer>>(_core->vkDevice, fb));
        }
        catch (vk::SystemError &err)
        {
            throw std::runtime_error("failed to create shader module!");
        }
        return fb;
    }

    vk::CommandPoolCreateInfo VKFactory::createCommandPoolCI(uint32_t queueFamilyIndex,
                                                             vk::CommandPoolCreateFlags flags) {
        vk::CommandPoolCreateInfo info = {};
        info.queueFamilyIndex = queueFamilyIndex;
        info.pNext = nullptr;

        info.flags = flags;
        return info;
    }

    vk::CommandBufferAllocateInfo VKFactory::createCommandBufferAllocatedCI(vk::CommandPool pool,
                                                                            uint32_t count,
                                                                            vk::CommandBufferLevel level) {
        vk::CommandBufferAllocateInfo info = {};
        info.pNext = nullptr;

        info.commandPool = pool;
        info.commandBufferCount = count;
        info.level = level;
        return info;
    }

    vk::CommandBufferBeginInfo VKFactory::createCommandBufferBeginInfo(vk::CommandBufferUsageFlagBits flags) {
        vk::CommandBufferBeginInfo info = {};
        info.pInheritanceInfo = nullptr;
        info.flags = flags;
        return info;
    }

    vk::SubmitInfo VKFactory::createSubmitInfo(vk::CommandBuffer *cmd, int commandBufferCount) {
        vk::SubmitInfo info = {};
        info.waitSemaphoreCount = 0;
        info.pWaitSemaphores = nullptr;
        info.pWaitDstStageMask = nullptr;
        info.commandBufferCount = commandBufferCount;
        info.pCommandBuffers = cmd;
        info.signalSemaphoreCount = 0;
        info.pSignalSemaphores = nullptr;

        return info;
    }

    vk::FenceCreateInfo VKFactory::createFenceCI()
    {
        return vk::FenceCreateInfo();
    }

    vk::FenceCreateInfo VKFactory::createFenceCI(vk::FenceCreateFlagBits flags) {
        vk::FenceCreateInfo info = {};
        info.pNext = nullptr;
        info.flags = flags;

        return info;
    }

    vk::SemaphoreCreateInfo VKFactory::createSemaphoreCI(vk::SemaphoreCreateFlagBits flags) {
        vk::SemaphoreCreateInfo info = {};
        info.pNext = nullptr;
        info.flags = flags;
        return info;
    }

    vk::ImageCreateInfo VKFactory::createImageCI(vk::ImageType imageType,
                                                 vk::Format imageFormat,
                                                 vk::Flags<vk::ImageUsageFlagBits> usageFlags,
                                                 int width, int height, int depth,
                                                 int mipLevels,
                                                 int arrayLayers,
                                                 vk::SampleCountFlagBits samples,
                                                 vk::ImageLayout initialLayout,
                                                 int queueFamilyIndexCount,
                                                 uint32_t* pQueueFamilyIndices,
                                                 vk::SharingMode sharingMode)
    {
        vk::ImageCreateInfo imageCI;
        imageCI.pNext = NULL;
        imageCI.imageType = imageType;
        imageCI.format = imageFormat;
        imageCI.extent.width = width;
        imageCI.extent.height = height;
        imageCI.extent.depth = depth;
        imageCI.mipLevels = mipLevels;
        imageCI.arrayLayers = arrayLayers;
        imageCI.samples = samples;
        imageCI.initialLayout = initialLayout;
        imageCI.usage = usageFlags;
        imageCI.queueFamilyIndexCount = queueFamilyIndexCount;
        imageCI.pQueueFamilyIndices = pQueueFamilyIndices;
        imageCI.sharingMode = sharingMode;
        imageCI.tiling = vk::ImageTiling::eOptimal;
        return imageCI;
    }

    vk::ImageCreateInfo VKFactory::createImageCI(vk::Format format,
                                                 vk::ImageUsageFlags usageFlags,
                                                 vk::Extent3D extent) {
        vk::ImageCreateInfo info = {};
        info.pNext = nullptr;

        info.imageType = vk::ImageType::e2D;

        info.format = format;
        info.extent = extent;

        info.mipLevels = 1;
        info.arrayLayers = 1;
        info.samples = vk::SampleCountFlagBits::e1;
        info.tiling = vk::ImageTiling::eOptimal;
        info.usage = usageFlags;

        return info;
    }

    vk::ImageViewCreateInfo VKFactory::createImageViewCI(
            vk::Image image, vk::Format format, vk::ImageViewType viewType,
            vk::ComponentSwizzle r, vk::ComponentSwizzle g, vk::ComponentSwizzle b, vk::ComponentSwizzle a,
            vk::ImageAspectFlagBits aspectMask,
            int baseMipLevel, int levelCount, int baseArrayLayer, int layerCount)
    {
        vk::ImageViewCreateInfo imageViewCI;
        imageViewCI.image = image;
        imageViewCI.format = format;
        imageViewCI.components.r = r;
        imageViewCI.components.g = g;
        imageViewCI.components.b = b;
        imageViewCI.components.a = a;
        imageViewCI.subresourceRange.aspectMask = aspectMask;
        imageViewCI.subresourceRange.baseMipLevel = baseMipLevel;
        imageViewCI.subresourceRange.levelCount = levelCount;
        imageViewCI.subresourceRange.baseArrayLayer = baseArrayLayer;
        imageViewCI.subresourceRange.layerCount = layerCount;
        imageViewCI.viewType = viewType;
        return imageViewCI;
    }

    vk::Image VKFactory::buildImage(vk::ImageCreateInfo imageCreateInfo)
    {
        auto image = _core->vkDevice.createImage(imageCreateInfo);
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::Image>>(_core->vkDevice, image));
        return image;
    }

    vk::ImageViewCreateInfo VKFactory::createImageViewCI(vk::Image image,
                                                         vk::Format imageFormat,
                                                         vk::ImageAspectFlagBits aspectBits) {
        vk::ImageViewCreateInfo createInfo;
        createInfo.image = image;
        createInfo.viewType = vk::ImageViewType::e2D;
        createInfo.format = imageFormat;
//        createInfo.components.r = vk::ComponentSwizzle::eIdentity;
//        createInfo.components.g = vk::ComponentSwizzle::eIdentity;
//        createInfo.components.b = vk::ComponentSwizzle::eIdentity;
//        createInfo.components.a = vk::ComponentSwizzle::eIdentity;
        createInfo.subresourceRange.baseMipLevel = 0;
        createInfo.subresourceRange.levelCount = 1;
        createInfo.subresourceRange.baseArrayLayer = 0;
        createInfo.subresourceRange.layerCount = 1;
        createInfo.subresourceRange.aspectMask = aspectBits;

        return createInfo;
    }

    vk::ImageView VKFactory::buildImageView(int width, int height, float* data)
    {
        auto image = buildImage(width, height, data);
        auto imageViewCI = createImageViewCI(image.vkImage, vk::Format::eR32G32B32A32Sfloat,
                                             vk::ImageAspectFlagBits::eColor);
        vk::ImageView imageView = buildImageView(imageViewCI);
        return imageView;
    }

    vk::ImageView VKFactory::buildImageView(vk::ImageViewCreateInfo imageViewCI) {
        vk::ImageView imageView;
        try {
            imageView = _core->vkDevice.createImageView(imageViewCI);
            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::ImageView>>(_core->vkDevice, imageView));
        }
        catch (vk::SystemError err) {
            throw std::runtime_error("Failed to create ImageView!");
        }
        return imageView;
    }

    vk::ImageView VKFactory::createImageView(vk::Image image,
                                             vk::Format swapChainImageFormat,
                                             vk::ImageAspectFlagBits aspectBits) {
        auto createInfo = createImageViewCI(image, swapChainImageFormat, aspectBits);

        return buildImageView(createInfo);
    }

    vk::AttachmentDescription VKFactory::createAttachmentDesc(vk::Format format,
                                                              vk::AttachmentDescriptionFlagBits flags,
                                                              vk::SampleCountFlagBits samples,
                                                              vk::AttachmentLoadOp attLoadOp,
                                                              vk::AttachmentStoreOp attachStoreOp,
                                                              vk::AttachmentLoadOp stencilLoadOp,
                                                              vk::AttachmentStoreOp stencilStoreOp,
                                                              vk::ImageLayout initialLayout,
                                                              vk::ImageLayout finalLayout)
    {
        vk::AttachmentDescription attachmentDesc;
        attachmentDesc.format = format;
        attachmentDesc.samples = samples;
        attachmentDesc.loadOp = attLoadOp;
        attachmentDesc.storeOp = attachStoreOp;
        attachmentDesc.stencilLoadOp = stencilLoadOp;
        attachmentDesc.stencilStoreOp = stencilStoreOp;
        attachmentDesc.initialLayout = initialLayout;
        attachmentDesc.finalLayout = finalLayout;

        return attachmentDesc;
    }

    vk::SubpassDescription VKFactory::createSubpassDesc(vk::PipelineBindPoint pipelineBindPoint,
                                                        vk::SubpassDescriptionFlags flags,
                                                        int inputAttachmentCount, vk::AttachmentReference* pInputAttachments,
                                                        int colorAttachmentCount, vk::AttachmentReference* pColorAttachments,
                                                        vk::AttachmentReference* pResolveAttachments,
                                                        vk::AttachmentReference* pDepthStencilAttachment,
                                                        int preserveAttachmentCount,
                                                        uint32_t* pPreserveAttachments
    )
    {
        vk::SubpassDescription subpass;
        subpass.flags = flags;
        subpass.pipelineBindPoint = pipelineBindPoint;
        subpass.inputAttachmentCount = inputAttachmentCount;
        subpass.pInputAttachments = pInputAttachments;
        subpass.colorAttachmentCount = colorAttachmentCount;
        subpass.pColorAttachments = pColorAttachments;
        subpass.pResolveAttachments = pResolveAttachments;
        subpass.pDepthStencilAttachment = pDepthStencilAttachment;
        subpass.preserveAttachmentCount = preserveAttachmentCount;
        subpass.pPreserveAttachments = pPreserveAttachments;
        return subpass;

    }

    vk::RenderPassCreateInfo VKFactory::createRenderPassCI(int attachmentCount,
                                                           vk::AttachmentDescription* pAttachments,
                                                           int subpassCount,
                                                           vk::SubpassDescription* pSubpasses ,
                                                           int dependencyCount,
                                                           vk::SubpassDependency* pDependencies,
                                                           vk::RenderPassCreateFlags flags)
    {
        vk::RenderPassCreateInfo rpCI;

        rpCI.attachmentCount = attachmentCount;
        rpCI.pAttachments = pAttachments;
        rpCI.subpassCount = subpassCount;
        rpCI.pSubpasses = pSubpasses;
        rpCI.dependencyCount = dependencyCount;
        rpCI.pDependencies = pDependencies;
        rpCI.flags = flags;
        return rpCI;
    }


    vk::ShaderModule VKFactory::buildShaderModule(const shared_ptr<std::vector<uint32_t>> code) {
        try {
            auto shaderModule = _core->vkDevice.createShaderModule
                    (
                            {
                                    vk::ShaderModuleCreateFlags(),
                                    code->size() * sizeof(uint32_t),
                                    code->data()
                            });
            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::ShaderModule>>(_core->vkDevice, shaderModule));

            return shaderModule;
        }
        catch (vk::SystemError err) {
            throw std::runtime_error("failed to create shader module!");
        }
    }

    vk::ShaderModule VKFactory::buildShaderModule(string filename) {
        ShadersReader reader;
        auto code = reader.read(filename);
        return buildShaderModule(code);
    }

    vk::PipelineShaderStageCreateInfo VKFactory::createPipelineShaderStageCI(vk::ShaderModule &module,
                                                                             vk::ShaderStageFlagBits type,
                                                                             const char *iniFunction) {
        vk::PipelineShaderStageCreateInfo shaderStage =
                {
                        vk::PipelineShaderStageCreateFlags(),
                        type,
                        module,
                        iniFunction
                };

        return shaderStage;
    }

    vk::PipelineInputAssemblyStateCreateInfo VKFactory::createInputAssemblyCI(vk::PrimitiveTopology topology) {
        vk::PipelineInputAssemblyStateCreateInfo inputAssembly = {};
        inputAssembly.topology = topology;
        inputAssembly.primitiveRestartEnable = VK_FALSE;
        return inputAssembly;
    }

    vk::Viewport VKFactory::createViewPort(vk::Extent2D extent) {
        vk::Viewport viewport = {};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = (float) extent.width;
        viewport.height = (float) extent.height;
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;
        return viewport;
    }

    vk::Rect2D VKFactory::createScissor(vk::Extent2D extent) {
        vk::Rect2D scissor = {};
        scissor.offset = vk::Offset2D{0, 0};
        scissor.extent = extent;
        return scissor;
    }

    vk::PipelineViewportStateCreateInfo
    VKFactory::createPipelineViewportStateCI(vk::Viewport viewport, vk::Rect2D scissor) {
        vk::PipelineViewportStateCreateInfo viewportState = {};
        viewportState.viewportCount = 1;
        viewportState.pViewports = &viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &scissor;
        return viewportState;
    };

    vk::PipelineRasterizationStateCreateInfo VKFactory::createRasterizerStateCI(vk::PolygonMode polygonMode,
                                                                                vk::CullModeFlagBits cullMode,
                                                                                vk::FrontFace frontFace) {
        vk::PipelineRasterizationStateCreateInfo rasterizer = {};
        rasterizer.depthClampEnable = VK_FALSE;
        rasterizer.rasterizerDiscardEnable = VK_FALSE;
        rasterizer.polygonMode = polygonMode;
        rasterizer.lineWidth = 1.0f;
        rasterizer.cullMode = cullMode;
        rasterizer.frontFace = frontFace;
        //TODO: study about this
        rasterizer.depthBiasEnable = VK_FALSE;
        rasterizer.depthBiasConstantFactor = 0.0f;
        rasterizer.depthBiasClamp = 0.0f;
        rasterizer.depthBiasSlopeFactor = 0.0f;
        return rasterizer;
    }

    vk::PipelineMultisampleStateCreateInfo VKFactory::createMultisampleStateCI(vk::SampleCountFlagBits multiSample) {
        vk::PipelineMultisampleStateCreateInfo multisampling = {};
        multisampling.sampleShadingEnable = VK_FALSE;
        multisampling.rasterizationSamples = multiSample;
        multisampling.minSampleShading = 1.0f;
        multisampling.pSampleMask = nullptr;
        multisampling.alphaToCoverageEnable = VK_FALSE;
        multisampling.alphaToOneEnable = VK_FALSE;
        return multisampling;
    }

    vk::PipelineColorBlendAttachmentState VKFactory::createAlphaBlendingColorBlendAttachState() {
        vk::PipelineColorBlendAttachmentState colorBlendAttachment = {};
//        colorBlendAttachment.blendEnable = VK_FALSE;
        colorBlendAttachment.colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG | vk::ColorComponentFlagBits::eB |
                                              vk::ColorComponentFlagBits::eA;
        colorBlendAttachment.blendEnable = VK_TRUE;
        colorBlendAttachment.srcColorBlendFactor = vk::BlendFactor::eSrcAlpha;
        colorBlendAttachment.dstColorBlendFactor = vk::BlendFactor::eOneMinusSrcAlpha;
        colorBlendAttachment.colorBlendOp = vk::BlendOp::eAdd;
        colorBlendAttachment.srcAlphaBlendFactor = vk::BlendFactor::eOne;
        colorBlendAttachment.dstAlphaBlendFactor = vk::BlendFactor::eZero;
        colorBlendAttachment.alphaBlendOp = vk::BlendOp::eAdd;
        return colorBlendAttachment;
    }

    vk::PipelineDepthStencilStateCreateInfo
    VKFactory::createDepthStencilCI(bool bDepthTest, bool bDepthWrite, vk::CompareOp compareOp) {
        vk::PipelineDepthStencilStateCreateInfo info = {};
        info.pNext = nullptr;

        info.depthTestEnable = bDepthTest ? VK_TRUE : VK_FALSE;
        info.depthWriteEnable = bDepthWrite ? VK_TRUE : VK_FALSE;
        info.depthCompareOp = bDepthTest ? compareOp : vk::CompareOp::eAlways;
        info.depthBoundsTestEnable = VK_FALSE;
        info.minDepthBounds = 0.0f; // Optional
        info.maxDepthBounds = 1.0f; // Optional
        info.stencilTestEnable = VK_FALSE;

        return info;
    }


    vk::PipelineColorBlendStateCreateInfo VKFactory::createAlphaBlendingColorBlendStateCI(
            vk::PipelineColorBlendAttachmentState colorBlendAttachment) {
        vk::PipelineColorBlendStateCreateInfo colorBlending = {};
        colorBlending.logicOpEnable = VK_FALSE;
        colorBlending.logicOp = vk::LogicOp::eAnd;
        colorBlending.attachmentCount = 1;
        colorBlending.pAttachments = &colorBlendAttachment;
        colorBlending.blendConstants[0] = 0.0f;
        colorBlending.blendConstants[1] = 0.0f;
        colorBlending.blendConstants[2] = 0.0f;
        colorBlending.blendConstants[3] = 0.0f;
        return colorBlending;
    }

    vk::PipelineLayout VKFactory::buildPipelineLayout(int amountPushConstants,
                                                      vk::PushConstantRange *ranges,
                                                      shared_ptr<vector<vk::DescriptorSetLayout>> setsLayout) {
        vk::PipelineLayoutCreateInfo pipelineLayoutInfo = {};
        pipelineLayoutInfo.setLayoutCount = 0;
        pipelineLayoutInfo.pushConstantRangeCount = amountPushConstants;

        if (setsLayout != nullptr)
        {
            pipelineLayoutInfo.pSetLayouts = setsLayout->data();
            pipelineLayoutInfo.setLayoutCount = setsLayout->size();
        }

        if (amountPushConstants > 0)
            pipelineLayoutInfo.pPushConstantRanges = ranges;

        vk::PipelineLayout pipelineLayout;
        try
        {
            pipelineLayout = _core->vkDevice.createPipelineLayout(pipelineLayoutInfo);
            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::PipelineLayout>>(_core->vkDevice, pipelineLayout));
        }
        catch (vk::SystemError err)
        {
            throw std::runtime_error("failed to create pipeline layout!");
        }

        return pipelineLayout;
    }

    vk::Pipeline VKFactory::buildGraphicsPipeline(
            vk::RenderPass &renderPass,
            vector<vk::PipelineShaderStageCreateInfo> &shaderStages,
            VertexInterface &vertex,
            vk::PipelineInputAssemblyStateCreateInfo &inputAssembly,
            vk::PipelineViewportStateCreateInfo &viewportState,
            vk::PipelineRasterizationStateCreateInfo &rasterizer,
            vk::PipelineMultisampleStateCreateInfo &multisampling,
            vk::PipelineColorBlendStateCreateInfo &colorBlending,
            vk::PipelineLayout &pipelineLayout) {
        //create the pipeline vertex input state here because
        //bindingDescription loses it value, this is because of stack creation variables.

        vk::PipelineVertexInputStateCreateInfo vertexInputInfo = {};
        vertexInputInfo.vertexBindingDescriptionCount = 0;
        vertexInputInfo.vertexAttributeDescriptionCount = 0;

        vk::VertexInputBindingDescription bindingDescription = vertex.getBindingDescription();
        auto attributeDescriptions = vertex.getAttributeDescription();

        vertexInputInfo.vertexBindingDescriptionCount = 1;
        vertexInputInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions->size());
        vertexInputInfo.pVertexBindingDescriptions = &bindingDescription;
        vertexInputInfo.pVertexAttributeDescriptions = attributeDescriptions->data();


        vk::Pipeline graphicsPipeline;
        vk::GraphicsPipelineCreateInfo pipelineInfo = {};
        pipelineInfo.stageCount = 2;
        pipelineInfo.pStages = shaderStages.data();
        pipelineInfo.pVertexInputState = &vertexInputInfo;
        pipelineInfo.pInputAssemblyState = &inputAssembly;
        pipelineInfo.pViewportState = &viewportState;
        pipelineInfo.pRasterizationState = &rasterizer;
        pipelineInfo.pMultisampleState = &multisampling;
        pipelineInfo.pColorBlendState = &colorBlending;
        pipelineInfo.layout = pipelineLayout;
        pipelineInfo.renderPass = renderPass;
        pipelineInfo.subpass = 0;
        pipelineInfo.basePipelineHandle = nullptr;

        graphicsPipeline = buildGraphicsPipeline(pipelineInfo);
        return graphicsPipeline;
    }

    vk::Pipeline VKFactory::buildGraphicsPipeline(vk::GraphicsPipelineCreateInfo graphCI)
    {
        vk::Pipeline graphicsPipeline;
        try
        {
            graphicsPipeline = _core->vkDevice.createGraphicsPipeline(nullptr, graphCI).value;
            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::Pipeline>>(_core->vkDevice, graphicsPipeline));
        }
        catch (vk::SystemError err)
        {
            throw std::runtime_error("failed to create graphics pipeline!");
        }
        return graphicsPipeline;
    }

/*
	The loadOp and storeOp determine what to do with the data in the attachment before rendering and after rendering. We have the following choices for loadOp:

	VK_ATTACHMENT_LOAD_OP_LOAD: Preserve the existing contents of the attachment
	VK_ATTACHMENT_LOAD_OP_CLEAR: Clear the values to a constant at the start
	VK_ATTACHMENT_LOAD_OP_DONT_CARE: Existing contents are undefined; we don't care about them
	In our case we're going to use the clear operation to clear the framebuffer to black before drawing a new frame. There are only two possibilities for the storeOp:

	VK_ATTACHMENT_STORE_OP_STORE: Rendered contents will be stored in memory and can be read later
	VK_ATTACHMENT_STORE_OP_DONT_CARE: Contents of the framebuffer will be undefined after the rendering operation

	Textures and framebuffers in Vulkan are represented by VkImage objects with a certain pixel format, however the layout of the pixels in memory can change based on what you're trying to do with an _image.

	Some of the most common layouts are:

	VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL: Images used as color attachment
	VK_IMAGE_LAYOUT_PRESENT_SRC_KHR: Images to be presented in the swap chain
	VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL: Images to be used as destination for a memory copy operation
 * */
    vk::RenderPass VKFactory::buildRenderPass(vk::Format swapChainImageFormat) {
        vk::RenderPass renderPass;

        vk::AttachmentDescription colorAttachment = {};
        colorAttachment.format = swapChainImageFormat;
        colorAttachment.samples = vk::SampleCountFlagBits::e1;
        colorAttachment.loadOp = vk::AttachmentLoadOp::eClear;
        colorAttachment.storeOp = vk::AttachmentStoreOp::eStore;
        colorAttachment.stencilLoadOp = vk::AttachmentLoadOp::eDontCare;
        colorAttachment.stencilStoreOp = vk::AttachmentStoreOp::eDontCare;
        colorAttachment.initialLayout = vk::ImageLayout::eUndefined;
        colorAttachment.finalLayout = vk::ImageLayout::ePresentSrcKHR;

        vk::AttachmentReference colorAttachmentRef = {};
        colorAttachmentRef.attachment = 0;
        colorAttachmentRef.layout = vk::ImageLayout::eColorAttachmentOptimal;

        vk::SubpassDescription subpass = {};
        subpass.pipelineBindPoint = vk::PipelineBindPoint::eGraphics;
        subpass.colorAttachmentCount = 1;
        subpass.pColorAttachments = &colorAttachmentRef;

        vk::SubpassDependency dependency = {};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
        dependency.dstSubpass = 0;
        dependency.srcStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput;
        //dependency.srcAccessMask = 0;
        dependency.dstStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput;
        dependency.dstAccessMask = vk::AccessFlagBits::eColorAttachmentRead | vk::AccessFlagBits::eColorAttachmentWrite;

        vk::RenderPassCreateInfo renderPassInfo = {};
        renderPassInfo.attachmentCount = 1;
        renderPassInfo.pAttachments = &colorAttachment;
        renderPassInfo.subpassCount = 1;
        renderPassInfo.pSubpasses = &subpass;
        renderPassInfo.dependencyCount = 1;
        renderPassInfo.pDependencies = &dependency;

        try {
            renderPass = buildRenderPass(renderPassInfo);

        }
        catch (vk::SystemError err) {
            throw std::runtime_error("failed to create render pass!");
        }
        return renderPass;
    }

    vk::RenderPass VKFactory::buildRenderPass(vk::RenderPassCreateInfo rpCI)
    {
        vk::RenderPass renderPass;
        try {
            renderPass = _core->vkDevice.createRenderPass(rpCI);
            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::RenderPass>>(_core->vkDevice, renderPass));
        }
        catch (vk::SystemError err) {
            throw std::runtime_error("failed to create render pass!");
        }

        return renderPass;
    }


    AllocatedBuffer VKFactory::buildVertexBuffer(void *data, int sizeOfType, int numVerts) {
        AllocatedBuffer allocatedBuffer;

        const size_t bufferSize = numVerts * sizeOfType;

        //allocate staging buffer
        vk::BufferCreateInfo stagingBufferInfo = {};
        stagingBufferInfo.pNext = nullptr;
        stagingBufferInfo.size = bufferSize;
        stagingBufferInfo.usage = vk::BufferUsageFlagBits::eTransferSrc;

        //let the VMA library know that this data should be on CPU RAM
        VmaAllocationCreateInfo vmaallocInfo = {};
        vmaallocInfo.pUserData = data;
        vmaallocInfo.usage = VMA_MEMORY_USAGE_CPU_ONLY;

        AllocatedBuffer stagingBuffer;

        VkBufferCreateInfo stBuffInfo = stagingBufferInfo.operator VkBufferCreateInfo &();
        VkBuffer stagBuff = stagingBuffer.vkBuffer;

        //allocate the buffer
        if (vmaCreateBuffer(_core->vmaAllocator,
                            &stBuffInfo,
                            &vmaallocInfo,
                            &stagBuff,
                            &stagingBuffer.memoryAllocation,
                            nullptr) != VK_SUCCESS)
            throw "VKFactory::buildVertexBuffer::Error creating staging buffer";

        stagingBuffer.vkBuffer = stagBuff;

        mapMemory(stagingBuffer, data, bufferSize);
        //copy vertex data
        /*void* data1 = nullptr;
        vmaMapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation, &data1);

        memcpy(data1, data, bufferSize);

        vmaUnmapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation);
*/
        //allocate staging buffer
        vk::BufferCreateInfo vertexBufferInfo = {};
        vertexBufferInfo.pNext = nullptr;
        vertexBufferInfo.size = bufferSize;
        vertexBufferInfo.usage = vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst;

        //let the VMA library know that this data should be GPU native
        vmaallocInfo.usage = VMA_MEMORY_USAGE_GPU_ONLY;


        VkBufferCreateInfo vertBuffInfo = vertexBufferInfo.operator VkBufferCreateInfo &();
        VkBuffer allocBuff = allocatedBuffer.vkBuffer;

        //allocate the buffer
        if (vmaCreateBuffer(_core->vmaAllocator,
                            &vertBuffInfo,
                            &vmaallocInfo,
                            &allocBuff,
                            &allocatedBuffer.memoryAllocation,
                            nullptr) != VK_SUCCESS)
            throw "VKFactory::buildVertexBuffer::Error creating Vertex Buffer";
        allocatedBuffer.vkBuffer = allocBuff;

        updateGPUBuffer(stagingBuffer, allocatedBuffer, bufferSize);

        //enqueue destroy the buffer
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaBufferDestroyer>(_core->vmaAllocator, allocatedBuffer.vkBuffer, allocatedBuffer.memoryAllocation));

#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);

        return allocatedBuffer;
    }

    //**** THIS WILL NOT QUEUE DELETION STAGING BUFFER
    AllocatedBuffer VKFactory::createStagingBuffer(void *dataToCopy, int bufferSize, vk::BufferUsageFlagBits flags) {
        //allocate staging buffer
        vk::BufferCreateInfo stagingBufferInfo = {};
        stagingBufferInfo.pNext = nullptr;
        stagingBufferInfo.size = bufferSize;
        stagingBufferInfo.usage = flags;

        //let the VMA library know that this data should be on CPU RAM
        VmaAllocationCreateInfo vmaallocInfo = {};
        vmaallocInfo.usage = VMA_MEMORY_USAGE_CPU_ONLY;

        AllocatedBuffer stagingBuffer;

        //allocate the buffer
        if (vmaCreateBuffer(_core->vmaAllocator,
                            reinterpret_cast<const VkBufferCreateInfo *>(&stagingBufferInfo),
                            &vmaallocInfo,
                            reinterpret_cast<VkBuffer *>(&stagingBuffer.vkBuffer),
                            &stagingBuffer.memoryAllocation,
                            nullptr) != VK_SUCCESS)
            throw "VKFactory::buildVertexBuffer::Error creating staging buffer";

        mapMemory(stagingBuffer, dataToCopy, bufferSize);

        return stagingBuffer;
    }

    void VKFactory::updateGPUBuffer(AllocatedBuffer &stagingBuffer, AllocatedBuffer &destBuffer, int bufferSize) {
        shared_ptr<VKFactory> factory = make_shared<VKFactory>(_core, true);
        VKCommand command(factory);
        command.beginImmediateSend();

        vk::BufferCopy copy;
        copy.dstOffset = 0;
        copy.srcOffset = 0;
        copy.size = bufferSize;

        command.getCommandBuffer().copyBuffer(stagingBuffer.vkBuffer, destBuffer.vkBuffer, 1, &copy);

        command.endImmediateSend();
    }

    void VKFactory::updateGPUBuffer(void *dataToCopy, AllocatedBuffer &destBuffer, int bufferSize) {
        shared_ptr<VKFactory> factory = make_shared<VKFactory>(_core, true);
        VKCommand command(factory);
        command.beginImmediateSend();

        auto stagingBuffer = createStagingBuffer(dataToCopy, bufferSize);

        vk::BufferCopy copy;
        copy.dstOffset = 0;
        copy.srcOffset = 0;
        copy.size = bufferSize;

        command.getCommandBuffer().copyBuffer(stagingBuffer.vkBuffer, destBuffer.vkBuffer, 1, &copy);

        command.endImmediateSend();

        //destroy staging buffer immediately because will not be used again
#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);
        factory.reset();
    }

    void VKFactory::updateGPUImage(AllocatedBuffer &stagingBuffer,
                                   AllocatedImage &destBuffer,
                                   vk::Extent3D extent,
                                   vk::ImageSubresourceLayers layers)
   {
        shared_ptr<VKFactory> factory = make_shared<VKFactory>(_core, true);

        VKCommand command(factory);
        command.beginImmediateSend();

        vk::ImageMemoryBarrier imageBarrier_toTransfer = {};
        imageBarrier_toTransfer.oldLayout = vk::ImageLayout::eUndefined; //VK_IMAGE_LAYOUT_UNDEFINED
        imageBarrier_toTransfer.newLayout = vk::ImageLayout::eTransferDstOptimal; //VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
        imageBarrier_toTransfer.image = destBuffer.vkImage;
        imageBarrier_toTransfer.subresourceRange = vk::ImageSubresourceRange{layers.aspectMask,
                                                                             layers.mipLevel,
                                                                             1,
                                                                             layers.baseArrayLayer,
                                                                             layers.layerCount};

        imageBarrier_toTransfer.dstAccessMask = vk::AccessFlagBits::eTransferWrite;//VK_ACCESS_TRANSFER_WRITE_BIT


        command.bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                 vk::PipelineStageFlagBits::eTransfer,
                                 vk::DependencyFlagBits::eByRegion,
                                 imageBarrier_toTransfer);

        vk::BufferImageCopy copyRegion = {};
        copyRegion.bufferOffset = 0;
        copyRegion.bufferRowLength = 0;
        copyRegion.bufferImageHeight = 0;
        copyRegion.imageSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
        copyRegion.imageSubresource = layers;
        copyRegion.imageExtent = extent;

        //copy the buffer into the _image
        command.getCommandBuffer().copyBufferToImage(
                stagingBuffer.vkBuffer,
                destBuffer.vkImage,
                vk::ImageLayout::eTransferDstOptimal,
                1,
                &copyRegion
        );


        vk::ImageMemoryBarrier imageBarrier_toReadable = imageBarrier_toTransfer;
        imageBarrier_toReadable.oldLayout = vk::ImageLayout::eTransferDstOptimal;
        imageBarrier_toReadable.newLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
        imageBarrier_toReadable.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
        imageBarrier_toReadable.dstAccessMask = vk::AccessFlagBits::eShaderRead;

        command.bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                         vk::PipelineStageFlagBits::eFragmentShader,
                         vk::DependencyFlagBits::eByRegion,
                                 imageBarrier_toReadable);

        command.endImmediateSend();
    }

    void VKFactory::updateGPUImage(AllocatedBuffer &stagingBuffer,
                                   AllocatedImage &destBuffer,
                                   vk::Extent3D extent,
                                   vk::ImageSubresourceRange range)
    {
        shared_ptr<VKFactory> factory = make_shared<VKFactory>(_core, true);

        VKCommand command(factory);
        command.beginImmediateSend();

        vk::ImageMemoryBarrier imageBarrier_toTransfer = {};
        imageBarrier_toTransfer.oldLayout = vk::ImageLayout::eUndefined; //VK_IMAGE_LAYOUT_UNDEFINED
        imageBarrier_toTransfer.newLayout = vk::ImageLayout::eTransferDstOptimal; //VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
        imageBarrier_toTransfer.image = destBuffer.vkImage;
        imageBarrier_toTransfer.subresourceRange = range;

        imageBarrier_toTransfer.dstAccessMask = vk::AccessFlagBits::eTransferWrite;//VK_ACCESS_TRANSFER_WRITE_BIT


        command.bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                 vk::PipelineStageFlagBits::eTransfer,
                                 vk::DependencyFlagBits::eByRegion,
                                 imageBarrier_toTransfer);

        vk::BufferImageCopy copyRegion = {};
        copyRegion.bufferOffset = 0;
        copyRegion.bufferRowLength = 0;
        copyRegion.bufferImageHeight = 0;
        copyRegion.imageSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
        copyRegion.imageSubresource.mipLevel = range.baseMipLevel;
        copyRegion.imageSubresource.baseArrayLayer = range.baseArrayLayer;
        copyRegion.imageSubresource.layerCount = range.layerCount;
        copyRegion.imageExtent = extent;

        //copy the buffer into the _image
        command.getCommandBuffer().copyBufferToImage(
                stagingBuffer.vkBuffer,
                destBuffer.vkImage,
                vk::ImageLayout::eTransferDstOptimal,
                1,
                &copyRegion
        );


        vk::ImageMemoryBarrier imageBarrier_toReadable = imageBarrier_toTransfer;
        imageBarrier_toReadable.oldLayout = vk::ImageLayout::eTransferDstOptimal;
        imageBarrier_toReadable.newLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
        imageBarrier_toReadable.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
        imageBarrier_toReadable.dstAccessMask = vk::AccessFlagBits::eShaderRead;

        command.bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                 vk::PipelineStageFlagBits::eFragmentShader,
                                 vk::DependencyFlagBits::eByRegion,
                                 imageBarrier_toReadable);

        command.endImmediateSend();
    }

    void VKFactory::mapMemory(AllocatedBuffer &stagingBuffer, void *memoryPtr, int bufferSize)
    {
        void *data = nullptr;
        vmaMapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation, &data);

        memcpy(data, memoryPtr, bufferSize);

        vmaUnmapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation);

    }

    vk::DescriptorSetLayoutBinding VKFactory::createDescSetLayoutBinding(uint32_t binding,
                                                                         vk::DescriptorType type,
                                                                         vk::ShaderStageFlags stageFlags,
                                                                         uint32_t descriptorCount
    )
    {
        vk::DescriptorSetLayoutBinding setbind = {};
        setbind.binding = binding;
        setbind.descriptorCount = descriptorCount;
        setbind.descriptorType = type;
        setbind.pImmutableSamplers = nullptr;
        setbind.stageFlags = stageFlags;

        return setbind;
    }

    AllocatedBuffer VKFactory::buildBuffer(size_t allocSize, vk::BufferUsageFlags usage, VmaMemoryUsage memoryUsage)
    {
        AllocatedBuffer newBuffer = allocateBuffer(allocSize, usage, memoryUsage);
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaBufferDestroyer>(_core->vmaAllocator, newBuffer.vkBuffer, newBuffer.memoryAllocation));

        return newBuffer;
    }

    AllocatedBuffer VKFactory::allocateBuffer(size_t allocSize, vk::BufferUsageFlags usage, VmaMemoryUsage memoryUsage)
    {
        //allocate vertex buffer
        vk::BufferCreateInfo bufferInfo = {};
        bufferInfo.pNext = nullptr;
        bufferInfo.size = allocSize;
        bufferInfo.usage = usage;

        VkBufferCreateInfo buffInfo = bufferInfo.operator VkBufferCreateInfo &();

        //let the VMA library know that this data should be writeable by CPU, but also readable by GPU
        VmaAllocationCreateInfo vmaallocInfo = {};
        vmaallocInfo.usage = memoryUsage;

        AllocatedBuffer newBuffer;

        //allocate the buffer
        if (vmaCreateBuffer(_core->vmaAllocator,
                            &buffInfo,
                            &vmaallocInfo,
                            reinterpret_cast<VkBuffer *>(&newBuffer.vkBuffer),
                            &newBuffer.memoryAllocation,
                            nullptr) != VK_SUCCESS)
            throw "Error creating buffer";

        return newBuffer;
    }

    vk::WriteDescriptorSet VKFactory::createWriteDescriptorBuffer(
            vk::DescriptorType type,
            vk::DescriptorSet dstSet,
            vk::DescriptorBufferInfo *bufferInfo,
            uint32_t binding) {
        vk::WriteDescriptorSet write = {};
        write.pNext = nullptr;

        write.dstBinding = binding;
        write.dstSet = dstSet;
        write.descriptorCount = 1;
        write.descriptorType = type;
        write.pBufferInfo = bufferInfo;

        return write;
    }

    vk::WriteDescriptorSet VKFactory::createWriteDescriptorImage(
            vk::DescriptorType type,
            vk::DescriptorSet dstSet,
            vk::DescriptorImageInfo *bufferInfo,
            uint32_t binding,
            int descriptorCount)
    {
        vk::WriteDescriptorSet write = {};

        write.dstArrayElement = 0;
        write.dstBinding = binding;
        write.dstSet = dstSet;
        write.descriptorCount = descriptorCount;
        write.descriptorType = type;
        write.pBufferInfo = 0;
        write.pImageInfo = bufferInfo;

        return write;
    }

    vk::SamplerCreateInfo VKFactory::createSamplerCI(vk::Filter filters,
                                                     vk::SamplerAddressMode samplerAdressMode,
                                                     vk::BorderColor borderColor,
                                                     float mipLodBias,
                                                     float maxAnisotropy,
                                                     float minLod,
                                                     float maxLod,
                                                     vk::CompareOp compareOp)
    {
        vk::SamplerCreateInfo info = {};
        info.pNext = nullptr;

        info.magFilter = filters;
        info.minFilter = filters;
        info.addressModeU = samplerAdressMode;
        info.addressModeV = samplerAdressMode;
        info.addressModeW = samplerAdressMode;
        info.borderColor = borderColor;
        info.mipLodBias = mipLodBias;
        info.maxAnisotropy = maxAnisotropy;
        info.compareOp = compareOp;
        info.minLod = minLod;
        info.maxLod = maxLod;

        return info;
    }

    vk::Sampler VKFactory::buildSampler(vk::Filter filters, vk::SamplerAddressMode samplerAdressMode) {
        auto samplerCI = createSamplerCI(filters, samplerAdressMode);

        vk::Sampler sampler = _core->vkDevice.createSampler(samplerCI);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::Sampler>>(_core->vkDevice, sampler));
        return sampler;
    }

    vk::Sampler VKFactory::buildSampler(vk::SamplerCreateInfo createInfo) {
        vk::Sampler sampler = _core->vkDevice.createSampler(createInfo);
        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::Sampler>>(_core->vkDevice, sampler));
        return sampler;
    }

    vk::Extent2D VKFactory::getTextureExtents(string path)
    {
        int texWidth, texHeight, texChannels;
        auto *pixelPtr = stbi_load(path.c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);
        vk::Extent2D extent = {static_cast<uint32_t>(texWidth), static_cast<uint32_t>(texHeight)};
        return extent;
    }


    AllocatedImage VKFactory::buildCubeMapFromFiles(shared_ptr<vector<string>> path,
                                                    vk::Format formatToLoad,
                                                    int mips)
    {
        unsigned char* textures[6];
        int width, height, channels;
        stbi_set_flip_vertically_on_load(false);
        for (int i=0; i<6; i++)
        {
            //read the _image from file
            auto *pixelPtr = stbi_load(path->at(i).c_str(), &width, &height, &channels, STBI_rgb_alpha);
            if (!pixelPtr)
                throw "VKFactory::buildCubeMapFromFile::Failed to load texture file " + path->at(i);
            textures[i] = pixelPtr;
        }

        vk::DeviceSize layerSize, imageSize;
        layerSize = width * height * getFormatSize(formatToLoad);

        //imageSize will be: height * width * RGBA * 6 faces of cubemap
        imageSize = layerSize * 6;
        vk::Format imageFormat = formatToLoad;

        //create a staging buffer
        AllocatedBuffer stagingBuffer = allocateBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc,
                                                       VMA_MEMORY_USAGE_CPU_ONLY);

        void *data = nullptr;
        vmaMapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation, &data);
        for (int i=0; i<6; i++)
        {
            unsigned char* ptr = static_cast<unsigned char *>(data) + (layerSize*i);

            //freeing the _image from CPU.. (now it is in the staging buffer)
            memcpy(ptr,
                   textures[i],
                   static_cast<size_t>(layerSize));

            stbi_image_free(textures[i]);
        }
        vmaUnmapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation);

        //new Image
        AllocatedImage newImage;
        vk::ImageCreateInfo imageCi = createImageCI(
                imageFormat,
                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eTransferSrc,
                vk::Extent3D(static_cast<uint32_t>(width), static_cast<uint32_t>(height), 1));

        //layers for cubemap
        imageCi.arrayLayers = 6;
        imageCi.flags = vk::ImageCreateFlagBits::eCubeCompatible;
        imageCi.mipLevels = mips;//floor(log2(std::max(width, height))) + 1;
        imageCi.initialLayout = vk::ImageLayout::eUndefined;

        copyImageInfo(imageCi, newImage);

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&imageCi),
                       &imgAllocCI,
                       reinterpret_cast<VkImage *>(&newImage.vkImage),
                       &newImage.memoryAllocation,
                       nullptr);

        updateGPUImage(stagingBuffer, newImage, newImage.vkExtent, newImage.range);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);

        return newImage;
    }

    AllocatedImage VKFactory::buildCubeMapFromFile(string path, vk::Format formatToLoad)
    {
        void* textures[6];
        int width, height, channels;
        stbi_set_flip_vertically_on_load(false);
        for (int i=0; i<6; i++)
        {
            //read the _image from file
            string strI = std::to_string(i);
            string tmpPath = path + strI;
            auto *pixelPtr = stbi_load(tmpPath.c_str(), &width, &height, &channels, STBI_rgb_alpha);
            if (!pixelPtr)
                throw "VKFactory::buildCubeMapFromFile::Failed to load texture file " + tmpPath;
            textures[i] = pixelPtr;
        }

        //each layer size
        vk::DeviceSize layerSize = width * height * 4;

        //imageSize will be: height * width * RGBA * 6 faces of cubemap
        vk::DeviceSize imageSize = layerSize * 6;
        vk::Format imageFormat = formatToLoad;

        //create a staging buffer
        AllocatedBuffer stagingBuffer = allocateBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc,
                                                       VMA_MEMORY_USAGE_CPU_ONLY);

        void *data = nullptr;
        vmaMapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation, &data);
        for (int i=0; i<6; i++)
        {
            //freeing the _image from CPU.. (now it is in the staging buffer)
            memcpy(static_cast<unsigned char*>(data) + layerSize * i,
                   textures[i],
                   static_cast<size_t>(layerSize));

            stbi_image_free(textures[i]);
        }
        vmaUnmapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation);

        //new Image
        AllocatedImage newImage;

        // calculate num of mip maps
        // numLevels = 1 + floor(log2(max(w, h, d)))
        // Calculated as log2(max(width, height, depth))c + 1 (see specs)
//        texture.mipLevels = floor(log2(std::max(texture.width, texture.height))) + 1;

        vk::ImageCreateInfo imageCi = createImageCI(
                imageFormat,
                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst,
                vk::Extent3D(static_cast<uint32_t>(width), static_cast<uint32_t>(height),1));

        //layers for cubemap
        imageCi.arrayLayers = 6;
        imageCi.flags = vk::ImageCreateFlagBits::eCubeCompatible;
//        imageCi.mipLevels = floor(log2(std::max(texture.width, texture.height))) + 1;

        copyImageInfo(imageCi, newImage);

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&imageCi),
                       &imgAllocCI,
                       reinterpret_cast<VkImage *>(&newImage.vkImage),
                       &newImage.memoryAllocation,
                       nullptr);

        updateGPUImage(stagingBuffer, newImage, newImage.vkExtent, newImage.range);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);
        return newImage;
    }

    vk::ImageView VKFactory::buildImageView(AllocatedImage image,
                                            vk::ImageViewType imageViewType,
                                            vk::Format formatToLoad)
    {
        auto ivCI = createImageViewCI(image.vkImage, formatToLoad, imageViewType,
                                      vk::ComponentSwizzle::eR,
                                      vk::ComponentSwizzle::eG,
                                      vk::ComponentSwizzle::eB,
                                      vk::ComponentSwizzle::eA,
                                      vk::ImageAspectFlagBits::eColor,
                                      image.range.baseMipLevel,
                                      image.range.levelCount,
                                      image.range.baseArrayLayer,
                                      image.range.layerCount);
        auto imageView = buildImageView(ivCI);
        return imageView;
    }

    AllocatedImage VKFactory::buildHDRFromFile(string path, vk::Format formatToLoad)
    {
        int width, height, channels;
        auto cpath = path.c_str();
        stbi_set_flip_vertically_on_load(true);
        //read the _image from file
        float *pixelPtr = stbi_loadf(cpath, &width, &height, &channels, STBI_rgb_alpha);

        if (!pixelPtr)
            throw "VKFactory::buildHDRFromFile::Failed to load texture file ";

        //imageSize will be: height * width * RGBA * size of float because ach channel will be 32bits
        vk::DeviceSize imageSize = width * height * 4 * sizeof(float);

        vk::Format imageFormat = formatToLoad;

        //create a staging buffer
        AllocatedBuffer stagingBuffer = allocateBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc,
                                                       VMA_MEMORY_USAGE_CPU_ONLY);

        //copy the _image to a staging buffer
        mapMemory(stagingBuffer, pixelPtr, static_cast<size_t>(imageSize));

        //freeing the _image from CPU.. (now it is in the staging buffer)
        stbi_image_free(pixelPtr);

        //new Image
        AllocatedImage newImage;

        vk::ImageCreateInfo imageCi = createImageCI(
                imageFormat,
                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst,
                vk::Extent3D(static_cast<uint32_t>(width), static_cast<uint32_t>(height),1));

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        copyImageInfo(imageCi, newImage);

        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&imageCi),
                       &imgAllocCI,
                       reinterpret_cast<VkImage *>(&newImage.vkImage),
                       &newImage.memoryAllocation,
                       nullptr);

        updateGPUImage(stagingBuffer, newImage, newImage.vkExtent, newImage.range);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);

        return newImage;
    }

    AllocatedImage VKFactory::buildImageFromFile(string path, vk::Format formatToLoad) {
        int width, height, channels;
        auto cpath = path.c_str();

        //read the _image from file
        stbi_uc *pixels = stbi_load(cpath, &width, &height, &channels, STBI_rgb_alpha);

        if (!pixels)
            throw "VKFactory::buildImageFromFile::Failed to load texture file ";

        void *pixelPtr = pixels;

        //imageSize will be: height * width * RGBA
        vk::DeviceSize imageSize = width * height * 4;

        vk::Format imageFormat = formatToLoad;

        //create a staging buffer
        AllocatedBuffer stagingBuffer = allocateBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc,
                                                       VMA_MEMORY_USAGE_CPU_ONLY);

        //copy the _image to a staging buffer
        mapMemory(stagingBuffer, pixelPtr, static_cast<size_t>(imageSize));

        //freeing the _image from CPU.. (now it is in the staging buffer)
        stbi_image_free(pixels);

        //new Image
        AllocatedImage newImage;

        vk::ImageCreateInfo imageCi = createImageCI(
                imageFormat,
                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst,
                vk::Extent3D(static_cast<uint32_t>(width), static_cast<uint32_t>(height),1));

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        copyImageInfo(imageCi, newImage);

        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&imageCi),
                       &imgAllocCI,
                       reinterpret_cast<VkImage *>(&newImage.vkImage),
                       &newImage.memoryAllocation,
                       nullptr);

        updateGPUImage(stagingBuffer, newImage, newImage.vkExtent, newImage.range);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);

        return newImage;
    }

    AllocatedImage VKFactory::allocateImage(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage, bool queueFreeMemory)
    {
        //new Image
        AllocatedImage newImage;
        copyImageInfo(createInfo, newImage);

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = memoryUsage;

        VkImage image;
        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&createInfo),
                       &imgAllocCI,
                       &image,
                       &newImage.memoryAllocation,
                       nullptr);
        newImage.vkImage = image;

        if (queueFreeMemory)
            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

        return newImage;
    }

    shared_ptr<AllocatedImage> VKFactory::allocateImagePtr(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage, bool queueFreeMemory)
    {
//new Image
        shared_ptr<AllocatedImage> newImage = make_shared<AllocatedImage>();

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = memoryUsage;

        copyImageInfo(createInfo, *newImage.get());

        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&createInfo),
                       &imgAllocCI,
                       reinterpret_cast<VkImage *>(&newImage->vkImage),
                       &newImage->memoryAllocation,
                       nullptr);

        if (queueFreeMemory)
            if (_enqueueDelete)
                _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage->vkImage, newImage->memoryAllocation));

        return newImage;
    }

    AllocatedImage VKFactory::buildImage(int width, int height, float* colors, vk::Format imageFormat)
    {
        //imageSize will be: height * width * RGBA
        vk::DeviceSize imageSize = width * height * 4 * sizeof(float);

        //create a staging buffer
        AllocatedBuffer stagingBuffer = allocateBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc,
                                                       VMA_MEMORY_USAGE_CPU_ONLY);

        //copy the _image to a staging buffer
        mapMemory(stagingBuffer, colors, static_cast<size_t>(imageSize));

        //new Image
        AllocatedImage newImage;

        vk::ImageCreateInfo imageCi = createImageCI(
                imageFormat,
                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst,
                vk::Extent3D(static_cast<uint32_t>(width), static_cast<uint32_t>(height),1));

        copyImageInfo(imageCi, newImage);

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        VkImage image = newImage.vkImage;
        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&imageCi),
                       &imgAllocCI,
                       &image,
                       &newImage.memoryAllocation,
                       nullptr);
        newImage.vkImage = image;

        updateGPUImage(stagingBuffer, newImage, newImage.vkExtent, newImage.range);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);

        return newImage;
    }

    AllocatedImage VKFactory::buildImageFromColor(glm::vec4 color, vk::Format imageFormat) {
        int texWidth = 1, texHeight = 1;

        float pixels[4] = {color.x, color.y, color.z, color.w};
        void *pixelPtr = pixels;

        //imageSize will be: height * width * RGBA
        vk::DeviceSize imageSize = texWidth * texHeight * 4 * sizeof(float);

        //create a staging buffer
        AllocatedBuffer stagingBuffer = allocateBuffer(imageSize, vk::BufferUsageFlagBits::eTransferSrc,
                                                       VMA_MEMORY_USAGE_CPU_ONLY);

        //copy the _image to a staging buffer
        mapMemory(stagingBuffer, pixelPtr, static_cast<size_t>(imageSize));

        //new Image
        AllocatedImage newImage;

        vk::ImageCreateInfo imageCi = createImageCI(
                imageFormat,
                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst,
                vk::Extent3D(static_cast<uint32_t>(texWidth), static_cast<uint32_t>(texHeight),1));

        imageCi.initialLayout = vk::ImageLayout::eUndefined;

        copyImageInfo(imageCi, newImage);

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        VkImageCreateInfo info = imageCi.operator VkImageCreateInfo &();
        VkImage image;

        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       &info,
                       &imgAllocCI,
                       &image,
                       &newImage.memoryAllocation,
                       nullptr);

        newImage.vkImage = image;

        updateGPUImage(stagingBuffer, newImage, newImage.vkExtent, newImage.range);

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

#pragma omp critical(Destroy)
        vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);

        return newImage;
    }

    vk::ImageView VKFactory::buildTextureFromColor(glm::vec4 color, vk::Format imageFormat)
    {
        auto image = buildImageFromColor(color);
        auto imageViewCI = createImageViewCI(image.vkImage, imageFormat,
                                             vk::ImageAspectFlagBits::eColor);
        vk::ImageView imageView = buildImageView(imageViewCI);
        return imageView;
    }

    vk::ImageView VKFactory::buildTextureFromFile(string path, vk::Format imageFormat) {
        auto image = buildImageFromFile(path, imageFormat);
        auto imageViewCI = createImageViewCI(image.vkImage, imageFormat, vk::ImageAspectFlagBits::eColor);
        vk::ImageView imageView = buildImageView(imageViewCI);
        return imageView;
    }

    vk::DescriptorSet VKFactory::buildDescriptorSet(vk::DescriptorSetAllocateInfo descSetInfo)
    {
        vk::DescriptorSet descSet;
        try
        {
            descSet = _core->vkDevice.allocateDescriptorSets(descSetInfo).front();
//            if (_enqueueDelete)
//                _deletorQueue->push(make_shared<VKDeviceChildDestroyer<vk::DescriptorSet>>(_core->vkDevice, descSet));
        }
        catch (vk::SystemError err)
        {
            std::cerr << err.what();
            throw std::runtime_error("Failed to build DescriptorSet ");
        }
        return descSet;
    }

    vk::DescriptorSet VKFactory::buildDescriptorSet(vk::DescriptorPool descPool, uint32_t descSetCount, vk::DescriptorSetLayout * descLayout)
    {
        //preparing for reserving memory..
        vk::DescriptorSetAllocateInfo descSetInfo = {};
        descSetInfo.descriptorPool = descPool;
        descSetInfo.descriptorSetCount = descSetCount;
        descSetInfo.pSetLayouts = descLayout;

        return buildDescriptorSet(descSetInfo);
    }

    AllocatedImage VKFactory::buildCubeBoxWithMipsFromFile(
            shared_ptr<unordered_map<int, shared_ptr<vector<string>>>> mipSizePath,
            vk::Format formatToLoad)
    {

        stbi_set_flip_vertically_on_load(false);

        unordered_map<int, shared_ptr<vector<string>>>::iterator it = mipSizePath->begin();

        int totalTextureSize = 0;
        int maxTextureSize = 0;
        for (; it!=mipSizePath->end(); ++it)
        {
            auto width = it->first;
            if (width > maxTextureSize)
                maxTextureSize = width;

            vk::DeviceSize formatSize = getFormatSize(formatToLoad);
            //total layer size:
            //width * height * format size * amount of textures of this mip
            totalTextureSize += width * width * formatSize * it->second->size();
        }

        //new Image
        AllocatedImage newImage;
        vk::ImageCreateInfo imageCi = createImageCI(
                formatToLoad,
                vk::ImageUsageFlagBits::eSampled | vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eTransferSrc,
                vk::Extent3D(static_cast<uint32_t>(maxTextureSize), static_cast<uint32_t>(maxTextureSize), 1));

        //layers for cubemap
        imageCi.arrayLayers = 6;
        imageCi.flags = vk::ImageCreateFlagBits::eCubeCompatible;
        imageCi.mipLevels = mipSizePath->size();
        imageCi.initialLayout = vk::ImageLayout::eUndefined;

        copyImageInfo(imageCi, newImage);

        VmaAllocationCreateInfo imgAllocCI = {};
        imgAllocCI.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        //allocate and create the _image
        vmaCreateImage(_core->vmaAllocator,
                       reinterpret_cast<VkImageCreateInfo *>(&imageCi),
                       &imgAllocCI,
                       reinterpret_cast<VkImage *>(&newImage.vkImage),
                       &newImage.memoryAllocation,
                       nullptr);


        // NEED TO ORDER THE KEYS FROM BIGGER TO LOWER
        vector<int> keys(mipSizePath->size());
        int idx = 0;
        for (it = mipSizePath->begin(); it!=mipSizePath->end(); ++it)
            keys.at(idx++) = it->first;
        sort(keys.begin(), keys.end(), greater<>());

        //iterate over the mips, read images, generate mip maps
        int mipLevel = 0;
        vector<int>::iterator keyIt;
        for (keyIt = keys.begin(); keyIt != keys.end(); ++keyIt, ++mipLevel)
        {
            auto mipSize = *keyIt;
            auto path = mipSizePath->at(mipSize);

            //calculate the layer size for each texture
            vk::DeviceSize layerSize = mipSize * mipSize * getFormatSize(formatToLoad);

            //memory for buffer
            int textureSize = layerSize * path->size();

            //create a staging buffer for the texture
            AllocatedBuffer stagingBuffer = allocateBuffer(textureSize,
                                                           vk::BufferUsageFlagBits::eTransferSrc,
                                                           VMA_MEMORY_USAGE_CPU_ONLY);

            void *data = nullptr;
            vmaMapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation, &data);

            int width, height, channels;
            for (int i=0; i<6; i++)
            {
                //read the _image from file
                auto *pixelPtr = stbi_load(path->at(i).c_str(), &width, &height, &channels, STBI_rgb_alpha);

                //the texture need to be SQUARED and same dimensions as read texture
                if (mipSize != width || mipSize != height)
                    throw std::runtime_error("VKFactory::buildCubeBoxWithMipsFromFile::the texture need to be SQUARED and same dimensions as read texture");

                if (!pixelPtr)
                    throw std::runtime_error("VKFactory::buildCubeBoxWithMipsFromFile::Failed to load texture file");

                //getting the pointer to the memory to be written
                //base memory ptr + comulative sum of previous texture + this texture size * amount textures
                unsigned char* ptr = static_cast<unsigned char *>(data) + (layerSize*i);

                //freeing the _image from CPU.. (now it is in the staging buffer)
                memcpy(ptr,
                       pixelPtr,
                       static_cast<size_t>(layerSize));

                stbi_image_free(pixelPtr);
            }
            vmaUnmapMemory(_core->vmaAllocator, stagingBuffer.memoryAllocation);

            updateGPUImage(stagingBuffer,
                           newImage,
                           vk::Extent3D{static_cast<uint32_t>(mipSize),static_cast<uint32_t>(mipSize),1},
                           vk::ImageSubresourceLayers {vk::ImageAspectFlagBits::eColor,
                                                              static_cast<uint32_t>(mipLevel),
                                                              0,
                                                              static_cast<uint32_t>(path->size())});

#pragma omp critical(Destroy)
            vmaDestroyBuffer(_core->vmaAllocator, stagingBuffer.vkBuffer, stagingBuffer.memoryAllocation);
        }

        if (_enqueueDelete)
            _deletorQueue->push(make_shared<VmaImageDestroyer>(_core->vmaAllocator, newImage.vkImage, newImage.memoryAllocation));

        return newImage;
    }

    shared_ptr<VKCore> VKFactory::getCore() {
        return _core;
    }

    void VKFactory::copyImageInfo(vk::ImageCreateInfo srcImageCI, AllocatedImage& dstImage)
    {
        dstImage.range.layerCount = srcImageCI.arrayLayers;
        dstImage.range.baseArrayLayer = 0;
        dstImage.range.levelCount = srcImageCI.mipLevels;
        dstImage.range.baseMipLevel = 0;
        dstImage.vkExtent = srcImageCI.extent;
        dstImage.vkFormat = srcImageCI.format;
    }

    int VKFactory::getFormatSize(vk::Format format)
    {
        switch (format)
        {
            case vk::Format::eR32G32Sfloat:
                return 2 * sizeof(float);

            case vk::Format::eR32Sfloat:
                return sizeof(float);

            case vk::Format::eR32G32B32A32Sfloat:
                return 4 * sizeof(float);

            case vk::Format::eR8G8B8A8Unorm:
            case vk::Format::eR8G8B8A8Srgb:
                return 4;

        }
        return 0;
    }
}

