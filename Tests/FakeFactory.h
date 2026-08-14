//
// Created by Enrique on 06/02/2022.
//

#ifndef RENDERERTEST_FAKEFACTORY_H
#define RENDERERTEST_FAKEFACTORY_H
#include <vulkan/vulkan.hpp>
#include <Factory/IResourceFactory.h>

using namespace scraphat::render::vulkan;

    class FakeFactory: public IResourceFactory
    {
    public:
        explicit FakeFactory(shared_ptr<VKCore> core)
        {
            _core = core;
        }

        void setDeletor(shared_ptr<DeletorQueue> queue)
        {

        }

        void enqueueDeleteObjects(bool enqueue)
        {

        }

        vk::Pipeline buildGraphicsPipeline(vk::GraphicsPipelineCreateInfo graphCI)
        {
            ++buildGraphicsPipelineCall;
            return vk::Pipeline();
        }

        vk::DescriptorSetLayout buildDescriptorSetLayout(vk::DescriptorSetLayoutCreateInfo dslCI)
        {
            ++buildDescriptorSetLayoutCall;
            return vk::DescriptorSetLayout();
        }

        vk::CommandPool buildCommandPool(vk::CommandPoolCreateInfo commandPoolCI)
        {
            ++buildCommandPoolCall;
            return vk::CommandPool();
        }

        vk::CommandBuffer buildCommandBuffer(vk::CommandBufferAllocateInfo)
        {
            ++buildCommandBufferCall;
            return vk::CommandBuffer();
        }

        vk::Fence buildFence(vk::FenceCreateInfo fenceCI)
        {
            ++buildFenceCall;
            return vk::Fence();
        }

        vk::Semaphore buildSemaphore(vk::SemaphoreCreateInfo semaphoreCI)
        {
            ++buildSemaphoreCall;
            return vk::Semaphore();
        }

        VmaAllocator createVmaAllocator()
        {
            ++createVmaAllocatorCall;
            return VmaAllocator();
        }

        vk::PresentInfoKHR createPresentInfo()
        {
            ++createPresentInfoCall;
            return vk::PresentInfoKHR();
        }

        vk::RenderPassBeginInfo
        createRenderPassBeginCI(vk::RenderPass renderPass, vk::Extent2D windowExtent, vk::Framebuffer framebuffer,
                                int clearValueCount = 1)
        {
            ++createRenderPassBeginCICall;
            return vk::RenderPassBeginInfo();
        }

        vk::FramebufferCreateInfo createFrameBufferCI(vk::RenderPass renderPass, vk::Extent2D extent, int layers = 1)
        {
            ++createFrameBufferCICall;
            return {};
        }

        vk::FramebufferCreateInfo createFrameBufferCI(vk::RenderPass renderPass,
                                                      int width, int height,
                                                      int attachmentCount = 0,
                                                      vk::ImageView *pAttachments = NULL,
                                                      int layers = 1,
                                                      vk::FramebufferCreateFlags flags = {})
        {
            ++createFrameBufferCICall;
            return {};
        }

        vk::CommandPoolCreateInfo createCommandPoolCI(uint32_t queueFamilyIndex,
                                                      vk::CommandPoolCreateFlags flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer)
        {
            ++createCommandPoolCICall;
            return {};
        }

        vk::CommandBufferAllocateInfo createCommandBufferAllocatedCI(vk::CommandPool pool,
                                                                     uint32_t count = 1,
                                                                     vk::CommandBufferLevel level = vk::CommandBufferLevel::ePrimary)
        {
            ++createCommandBufferAllocatedCICall;
            return {};
        }

        vk::FenceCreateInfo createFenceCI()
        {
            ++createFenceCICall;
            return {};
        }

        AllocatedBuffer allocateBuffer(size_t,vk::BufferUsageFlags,VmaMemoryUsage)
        {
            return {};
        }

        vk::FenceCreateInfo createFenceCI(vk::FenceCreateFlagBits flags)
        {
            ++createFenceCICall;
            return {};
        }

        vk::SemaphoreCreateInfo createSemaphoreCI(vk::SemaphoreCreateFlagBits flags)
        {
            ++createSemaphoreCICall;
            return {};
        }

        vk::ImageCreateInfo createImageCI(vk::Format format, vk::ImageUsageFlags usageFlags, vk::Extent3D extent)
        {
            ++createImageCICall;
            return {};
        }

        /*
         * Create a descriptor set layout binding:
         * - when descriptor count is more than one (you can use this for Texture array)
         * */
        vk::DescriptorSetLayoutBinding createDescSetLayoutBinding(uint32_t binding,
                                                                  vk::DescriptorType type,
                                                                  vk::ShaderStageFlags stageFlags,
                                                                  uint32_t descriptorCount = 1)
        {
            ++createDescSetLayoutBindingCall;
            return {};
        }

        vk::ImageCreateInfo createImageCI(vk::ImageType imageType,
                                          vk::Format imageFormat,
                                          vk::Flags<vk::ImageUsageFlagBits> imageFlags,
                                          int width, int height, int depth = 1,
                                          int mipLevels = 1,
                                          int arrayLayers = 1,
                                          vk::SampleCountFlagBits samples = vk::SampleCountFlagBits::e1,
                                          vk::ImageLayout initialLayout = vk::ImageLayout::eUndefined,
                                          int queueFamilyIndexCount = 0,
                                          uint32_t *pQueueFamilyIndices = NULL,
                                          vk::SharingMode sharingMode = vk::SharingMode::eExclusive)
        {
            ++createImageCICall;
            return {};
        }

        vk::ImageViewCreateInfo createImageViewCI(
                vk::Image image, vk::Format format,
                vk::ImageViewType viewType = vk::ImageViewType::e2D,
                vk::ComponentSwizzle r = vk::ComponentSwizzle::eR,
                vk::ComponentSwizzle g = vk::ComponentSwizzle::eG,
                vk::ComponentSwizzle b = vk::ComponentSwizzle::eB,
                vk::ComponentSwizzle a = vk::ComponentSwizzle::eA,
                vk::ImageAspectFlagBits aspectMask = vk::ImageAspectFlagBits::eDepth,
                int baseMipLevel = 1, int levelCount = 0,
                int baseArrayLayer = 0, int layerCount = 1)
        {
            ++createImageViewCICall;
            return {};
        }

        vk::Image buildImage(vk::ImageCreateInfo imageCreateInfo)
        {
            ++buildImageCall;
            return {};
        }

        vk::ImageView createImageView(vk::Image image,
                                      vk::Format swapChainImageFormat,
                                      vk::ImageAspectFlagBits aspectBits)
        {
            ++createImageViewCall;
            return {};
        }

        vk::ImageView buildImageView(vk::ImageViewCreateInfo imageViewCI)
        {
            ++buildImageViewCall;
            return {};
        }

        vk::ImageViewCreateInfo createImageViewCI(vk::Image image,
                                                  vk::Format imageFormat,
                                                  vk::ImageAspectFlagBits aspectBits)
        {
            ++createImageViewCICall;
            return {};
        }

        vk::ImageView buildImageView(int width, int height, float *data)
        {
            ++buildImageViewCall;
            return {};
        }

        AllocatedImage
        buildImage(int width, int height, float *colors, vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat)
        {
            ++buildImageCall;
            return {};
        }

        vk::AttachmentDescription createAttachmentDesc(vk::Format format,
                                                       vk::AttachmentDescriptionFlagBits flags = {},
                                                       vk::SampleCountFlagBits samples = vk::SampleCountFlagBits::e1,
                                                       vk::AttachmentLoadOp attLoadOp = vk::AttachmentLoadOp::eClear,
                                                       vk::AttachmentStoreOp attachStoreOp = vk::AttachmentStoreOp::eStore,
                                                       vk::AttachmentLoadOp stencilLoadOp = vk::AttachmentLoadOp::eDontCare,
                                                       vk::AttachmentStoreOp stencilStoreOp = vk::AttachmentStoreOp::eDontCare,
                                                       vk::ImageLayout initialLayout = vk::ImageLayout::eUndefined,
                                                       vk::ImageLayout finalLayout = vk::ImageLayout::eShaderReadOnlyOptimal)
        {
            ++createAttachmentDescCall;
            return {};
        }

        vk::SubpassDescription createSubpassDesc(vk::PipelineBindPoint pipelineBindPoint = vk::PipelineBindPoint::eGraphics,
                                                 vk::SubpassDescriptionFlags flags = {},
                                                 int inputAttachmentCount = 0, vk::AttachmentReference* pInputAttachments = NULL,
                                                 int colorAttachmentCount = 0, vk::AttachmentReference* pColorAttachments = NULL,
                                                 vk::AttachmentReference* pResolveAttachments = NULL,
                                                 vk::AttachmentReference* pDepthStencilAttachment = NULL,
                                                 int preserveAttachmentCount = 0,
                                                 uint32_t* pPreserveAttachments = NULL)
        {
            ++createSubpassDescCall;
            return {};
        }

        vk::RenderPassCreateInfo createRenderPassCI(int attachmentCount,
                                                    vk::AttachmentDescription* pAttachments = NULL,
                                                    int subpassCount = 0,
                                                    vk::SubpassDescription* pSubpasses = NULL,
                                                    int dependencyCount = 0,
                                                    vk::SubpassDependency* pDependencies = NULL,
                                                    vk::RenderPassCreateFlags flags = {})
        {
            ++createRenderPassCICall;
            return {};
        }


        //to create the shader from code..
        vk::ShaderModule buildShaderModule(const shared_ptr<vector<uint32_t>> code)
        {
            ++buildShaderModuleCall;
            return {};
        }

        vk::ShaderModule buildShaderModule(string filename)
        {
            ++buildShaderModuleCall;
            return {};
        }

        //shader description:
        //vk::ShaderStageFlagBits::eVertex -> vertex shader
        //vk::ShaderStageFlagBits::eFragment -> fragment shader
        vk::PipelineShaderStageCreateInfo createPipelineShaderStageCI(vk::ShaderModule &module,
                                                                      vk::ShaderStageFlagBits type,
                                                                      const char *iniFunction = "main")
        {
            ++createPipelineShaderStageCICall;
            return {};
        }

        vk::PipelineInputAssemblyStateCreateInfo createInputAssemblyCI(vk::PrimitiveTopology topology = vk::PrimitiveTopology::eTriangleList)
        {
            ++createInputAssemblyCICall;
            return {};
        }

        vk::Viewport createViewPort(vk::Extent2D extent)
        {
            ++createViewPortCall;
            return {};
        }

        vk::Framebuffer buildFrameBuffer(vk::FramebufferCreateInfo fbCreateInfo)
        {
            ++buildFrameBufferCall;
            return {};
        }

        vk::Rect2D createScissor(vk::Extent2D extent)
        {
            ++createScissorCall;
            return {};
        }

        vk::PipelineViewportStateCreateInfo createPipelineViewportStateCI(vk::Viewport viewport, vk::Rect2D scissor)
        {
            ++createPipelineViewportStateCICall;
            return {};
        }

        vk::PipelineRasterizationStateCreateInfo createRasterizerStateCI(vk::PolygonMode polygonMode = vk::PolygonMode::eFill,
                                                                         vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eNone,
                                                                         vk::FrontFace frontFace = vk::FrontFace::eClockwise)
        {
            ++createRasterizerStateCICall;
            return {};
        }

        vk::PipelineMultisampleStateCreateInfo createMultisampleStateCI(vk::SampleCountFlagBits multiSample = vk::SampleCountFlagBits::e1)
        {
            ++createMultisampleStateCICall;
            return {};
        }

        vk::PipelineColorBlendAttachmentState createColorBlendAttachState()
        {
            ++createColorBlendAttachStateCall;
            return {};
        }

        vk::PipelineColorBlendStateCreateInfo createColorBlendStateCI(vk::PipelineColorBlendAttachmentState colorBlendAttachment)
        {
            ++createColorBlendStateCICall;
            return {};
        }

        vk::PipelineDepthStencilStateCreateInfo createDepthStencilCI(bool bDepthTest = true, bool bDepthWrite = true, vk::CompareOp compareOp = vk::CompareOp::eLessOrEqual)
        {
            ++createDepthStencilCICall;
            return {};
        }

        vk::PipelineLayout buildPipelineLayout(int amountPushConstants = 0,
                                               vk::PushConstantRange* ranges = nullptr,
                                               shared_ptr<vector<vk::DescriptorSetLayout>> setsLayout = nullptr)
        {
            ++buildPipelineLayoutCall;
            return {};
        }

        vk::Pipeline buildGraphicsPipeline(
                vk::RenderPass &renderPass,
                vector<vk::PipelineShaderStageCreateInfo> &shaderStages,
                VertexInterface &vertex,
                vk::PipelineInputAssemblyStateCreateInfo &inputAssembly,
                vk::PipelineViewportStateCreateInfo &viewportState,
                vk::PipelineRasterizationStateCreateInfo &rasterizer,
                vk::PipelineMultisampleStateCreateInfo &multisampling,
                vk::PipelineColorBlendStateCreateInfo &colorBlending,
                vk::PipelineLayout &pipelineLayout)
        {
            ++buildGraphicsPipelineCall;
            return {};
        }

        vk::RenderPass buildRenderPass(vk::Format swapChainImageFormat)
        {
            ++buildRenderPassCall;
            return {};
        }

        vk::RenderPass buildRenderPass(vk::RenderPassCreateInfo rpCI)
        {
            ++buildRenderPassCall;
            return {};
        }

        AllocatedBuffer buildVertexBuffer(void *data, int sizeOfType, int numVerts)
        {
            ++buildVertexBufferCall;
            return {};
        }

        AllocatedBuffer buildBuffer(size_t allocSize, vk::BufferUsageFlags usage, VmaMemoryUsage memoryUsage)
        {
            ++buildBufferCall;
            return {};
        }

        vk::WriteDescriptorSet createWriteDescriptorBuffer(
                vk::DescriptorType type,
                vk::DescriptorSet dstSet,
                vk::DescriptorBufferInfo* bufferInfo,
                uint32_t binding)
        {
            ++createWriteDescriptorBufferCall;
            return {};
        }

        vk::WriteDescriptorSet createWriteDescriptorImage(
                vk::DescriptorType type,
                vk::DescriptorSet dstSet,
                vk::DescriptorImageInfo* bufferInfo,
                uint32_t binding,
                int descriptorCount = 1)
        {
            ++createWriteDescriptorImageCall;
            return {};
        }

        vk::SamplerCreateInfo createSamplerCI(vk::Filter filters,
                                              vk::SamplerAddressMode samplerAdressMode = vk::SamplerAddressMode::eRepeat,
                                              vk::BorderColor borderColor = vk::BorderColor::eFloatOpaqueWhite,
                                              float mipLodBias = 0.0f,
                                              float maxAnisotropy = 1.0f,
                                              float minLod = 0.0f,
                                              float maxLod = std::numeric_limits<float>::max(),
                                              vk::CompareOp compareOp = vk::CompareOp::eLessOrEqual)
        {
            ++createSamplerCICall;
            return {};
        }


        vk::Sampler buildSampler(vk::Filter filters, vk::SamplerAddressMode samplerAdressMode = vk::SamplerAddressMode::eRepeat)
        {
            ++buildSamplerCall;
            return {};
        }
        vk::Sampler buildSampler(vk::SamplerCreateInfo createInfo)
        {
            ++buildSamplerCall;
            return {};
        }

        vk::CommandBufferBeginInfo createCommandBufferBeginInfo(vk::CommandBufferUsageFlagBits flags)
        {
            ++createCommandBufferBeginInfoCall;
            return {};
        }

        vk::SubmitInfo createSubmitInfo(vk::CommandBuffer* cmd, int commandBufferCount = 1)
        {
            ++submitCommandBufferCall;
            return {};
        }

        //create an _image from file..
        AllocatedImage buildImageFromFile(string path, vk::Format formatToLoad)
        {
            ++buildImageFromFileCall;
            return {};
        }

        AllocatedImage allocateImage(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_GPU_ONLY, bool queueFreeMemory = true)
        {
            ++allocateImageCall;
            return {};
        }

        shared_ptr<AllocatedImage> allocateImagePtr(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_GPU_ONLY, bool queueFreeMemory = true)
        {
            ++allocateImagePtrCall;
            return {};
        }

        //create _image from RGBA color
        AllocatedImage buildImageFromColor(glm::vec4 , vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat)
        {
            ++buildImageFromColorCall;
            return {};
        }

        //create _image from RGBA color
        vk::ImageView buildTextureFromColor(glm::vec4 color, vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat)
        {
            ++buildTextureFromColorCall;
            return {};
        }

        //create _image from RGBA color
        vk::ImageView buildTextureFromFile(string path, vk::Format imageFormat = vk::Format::eR8G8B8A8Srgb)
        {
            ++buildTextureFromFileCall;
            return {};
        }

        vk::DescriptorSet buildDescriptorSet(vk::DescriptorSetAllocateInfo descSetInfo)
        {
            ++buildDescriptorSetCall;
            return {};

        }
        vk::DescriptorSet buildDescriptorSet(vk::DescriptorPool descPool, uint32_t descSetCount, vk::DescriptorSetLayout * descLayout)
        {
            ++buildDescriptorSetCall;
            return {};
        }

        //init the buffer in GPU
        //send the data to GPU immediately
        void updateGPUBuffer(AllocatedBuffer& stagingBuffer, AllocatedBuffer& destBuffer, int bufferSize)
        {
            ++updateGPUBufferCall;
        }

        //init the buffer in GPU
        //send the data to GPU immediately
        void updateGPUBuffer(void* dataToCopy, AllocatedBuffer& destBuffer, int bufferSize)
        {
            ++updateGPUBufferCall;
        }

        AllocatedBuffer createStagingBuffer(void* dataToCopy, int bufferSize, vk::BufferUsageFlagBits flags = vk::BufferUsageFlagBits::eTransferSrc)
        {
            ++createStagingBufferCall;
            return {};
        }

        //init the _image in GPU
        //send the data to GPU immediately
        void updateGPUImage(AllocatedBuffer& stagingBuffer, AllocatedImage& destBuffer)
        {
            ++updateGPUImageCall;
        }

        //map the memoryPtr to buffer
        void mapMemory(AllocatedBuffer& stagingBuffer, void* memoryPtr, int bufferSize)
        {
            ++mapMemoryCall;
        }

        shared_ptr<VKCore> getCore()
        {
            return _core;
        }


        AllocatedImage buildHDRFromFile(string path, vk::Format formatToLoad)
        {
            return AllocatedImage();
        }

        AllocatedImage buildCubeMapFromFiles(shared_ptr<vector<string>> path, vk::Format formatToLoad)
        {
            return AllocatedImage();
        }

        AllocatedImage buildCubeMapFromFile(string path, vk::Format formatToLoad)
        {
            return AllocatedImage();
        }

        vk::ImageView buildCubeMapImageView(vk::Image image, vk::Format formatToLoad)
        {
            return VK_NULL_HANDLE;
        }

        vk::ImageView buildImageView(AllocatedImage image,
                                     vk::ImageViewType imageViewType,
                                     vk::Format formatToLoad = vk::Format::eR8G8B8A8Unorm)
        {
            return VK_NULL_HANDLE;
        }

        vk::Extent2D getTextureExtents(string path)
        {
            return vk::Extent2D(0,0);
        }

        void updateGPUImage(AllocatedBuffer &alloc, AllocatedImage &dst, vk::Extent3D, vk::ImageSubresourceRange)
        {

        }

        void updateGPUImage(AllocatedBuffer &, AllocatedImage &, vk::Extent3D, vk::ImageSubresourceLayers)
        {

        }

        AllocatedImage buildCubeBoxWithMipsFromFile(shared_ptr<unordered_map<int, shared_ptr<vector<string>>>> mipSizePath, vk::Format formatToLoad = vk::Format::eR8G8B8A8Srgb)
        {
            return AllocatedImage();
        }

        AllocatedImage buildCubeMapFromFiles(shared_ptr<vector<string>> path, vk::Format formatToLoad = vk::Format::eR8G8B8A8Srgb, int mips = 1)
        {
            return AllocatedImage();
        }

        shared_ptr<VKCore> _core;

        int createVmaAllocatorCall = 0;
        int createPresentInfoCall = 0;
        int createSubmitInfoCall = 0;
        int createRenderPassBeginCICall = 0;
        int createFrameBufferCICall = 0;
        int createCommandPoolCICall = 0;
        int createCommandBufferAllocatedCICall = 0;
        int createFenceCICall = 0;
        int createImageCICall = 0;
        int createSemaphoreCICall = 0;
        int createImageViewCICall = 0;
        int createDescSetLayoutBindingCall = 0;

        int buildImageCall = 0;
        int buildImageViewCall = 0;
        int createImageViewCall = 0;
        int createAttachmentDescCall = 0;
        int createSubpassDescCall = 0;
        int createRenderPassCICall = 0;
        int buildShaderModuleCall = 0;
        int createPipelineShaderStageCICall = 0;
        int createInputAssemblyCICall = 0;
        int createViewPortCall = 0;
        int buildFrameBufferCall = 0;
        int createScissorCall = 0;
        int createPipelineViewportStateCICall = 0;
        int createRasterizerStateCICall = 0;
        int createMultisampleStateCICall = 0;
        int createColorBlendAttachStateCall = 0;
        int createColorBlendStateCICall = 0;
        int createDepthStencilCICall = 0;
        int buildPipelineLayoutCall = 0;
        int buildGraphicsPipelineCall = 0;
        int buildRenderPassCall = 0;
        int buildVertexBufferCall = 0;
        int buildBufferCall = 0;
        int createWriteDescriptorBufferCall = 0;
        int createWriteDescriptorImageCall = 0;
        int createSamplerCICall = 0;
        int buildSamplerCall = 0;
        int createCommandBufferBeginInfoCall = 0;
        int submitCommandBufferCall = 0;
        int buildImageFromFileCall = 0;
        int allocateImageCall = 0;
        int allocateImagePtrCall = 0;
        int buildTextureFromColorCall = 0;
        int buildImageFromColorCall = 0;
        int buildDescriptorSetCall = 0;
        int updateGPUBufferCall = 0;
        int createStagingBufferCall = 0;
        int updateGPUImageCall = 0;
        int mapMemoryCall = 0;
        int buildTextureFromFileCall = 0;
        int buildDescriptorSetLayoutCall = 0;
        int buildCommandPoolCall = 0;
        int buildCommandBufferCall = 0;
        int buildFenceCall = 0;
        int buildSemaphoreCall = 0;
    };


#endif //RENDERERTEST_FAKEFACTORY_H
