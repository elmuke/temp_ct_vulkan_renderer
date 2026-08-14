//
// Created by Enrique on 24/06/2021.
//

#ifndef VULKAN_RENDERER_VKFACTORY_H
#define VULKAN_RENDERER_VKFACTORY_H

#include "IResourceFactory.h"
#include <vulkan/vulkan.hpp>
#include "Utils/ShadersReader.h"
#include "Vertex/Vertex.h"
#include <Def/AllocatedStructs.h>
#include <vk_mem_alloc.h>
#include <Renderer/Core/VKCommand.h>
#include <Renderer/Core/ObjectManagement/VmaAllocatorDestroyer.h>
#include <Renderer/Core/ObjectManagement/VmaBufferDestroyer.h>
#include <Renderer/Core/ObjectManagement/VmaImageDestroyer.h>
#include <Renderer/Core/ObjectManagement/VKDeviceChildDestroyer.h>
#include <Renderer/Core/ObjectManagement/VKDeviceDestroyer.h>


namespace scraphat::render::vulkan
{
    class VKFactory: public IResourceFactory
    {
    public:
        explicit VKFactory(shared_ptr<VKCore> core, bool enqueueDeletion);
        VKFactory(shared_ptr<VKCore> core, shared_ptr<DeletorQueue> queue, bool enqueueDeletion);

        vk::DescriptorSetLayout buildDescriptorSetLayout(vk::DescriptorSetLayoutCreateInfo dslCI);

        vk::CommandPool buildCommandPool(vk::CommandPoolCreateInfo commandPoolCI);

        vk::CommandBuffer buildCommandBuffer(vk::CommandBufferAllocateInfo);

        vk::Fence buildFence(vk::FenceCreateInfo fenceCI);

        vk::Semaphore buildSemaphore(vk::SemaphoreCreateInfo semaphoreCI);

        void setDeletor(shared_ptr<DeletorQueue> queue);

        void enqueueDeleteObjects(bool enqueue);

        VmaAllocator createVmaAllocator();

        vk::PresentInfoKHR createPresentInfo();
        vk::RenderPassBeginInfo  createRenderPassBeginCI(vk::RenderPass renderPass, vk::Extent2D windowExtent, vk::Framebuffer framebuffer,
                                                         int clearValueCount = 1);
        vk::FramebufferCreateInfo createFrameBufferCI(vk::RenderPass renderPass, vk::Extent2D extent, int layers=1);
        vk::FramebufferCreateInfo createFrameBufferCI(vk::RenderPass renderPass,
                                                      int width, int height,
                                                      int attachmentCount = 0,
                                                      vk::ImageView* pAttachments = nullptr,
                                                      int layers = 1,
                                                      vk::FramebufferCreateFlags flags = {});

        vk::CommandPoolCreateInfo createCommandPoolCI(uint32_t queueFamilyIndex, vk::CommandPoolCreateFlags flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer);
        vk::CommandBufferAllocateInfo createCommandBufferAllocatedCI(vk::CommandPool pool,
                                                                     uint32_t count=1,
                                                                     vk::CommandBufferLevel level = vk::CommandBufferLevel::ePrimary);

        vk::FenceCreateInfo createFenceCI();
        vk::FenceCreateInfo createFenceCI(vk::FenceCreateFlagBits flags);
        vk::SemaphoreCreateInfo createSemaphoreCI(vk::SemaphoreCreateFlagBits flags);

        vk::ImageCreateInfo createImageCI(vk::Format format, vk::ImageUsageFlags usageFlags, vk::Extent3D extent);

        /*
         * Create a descriptor set layout binding:
         * - when descriptor count is more than one (you can use this for Texture array)
         * */
        vk::DescriptorSetLayoutBinding createDescSetLayoutBinding(uint32_t binding,
                                                                  vk::DescriptorType type,
                                                                  vk::ShaderStageFlags stageFlags,
                                                                  uint32_t descriptorCount = 1);

        vk::ImageCreateInfo createImageCI(vk::ImageType imageType,
                                          vk::Format imageFormat,
                                          vk::Flags<vk::ImageUsageFlagBits> imageFlags,
                                          int width, int height, int depth = 1,
                                          int mipLevels = 1,
                                          int arrayLayers = 1,
                                          vk::SampleCountFlagBits samples = vk::SampleCountFlagBits::e1,
                                          vk::ImageLayout initialLayout = vk::ImageLayout::eUndefined,
                                          int queueFamilyIndexCount = 0,
                                          uint32_t *pQueueFamilyIndices = nullptr,
                                          vk::SharingMode sharingMode = vk::SharingMode::eExclusive);

        vk::ImageViewCreateInfo createImageViewCI(
                vk::Image image, vk::Format format,
                vk::ImageViewType viewType = vk::ImageViewType::e2D,
                vk::ComponentSwizzle r = vk::ComponentSwizzle::eR,
                vk::ComponentSwizzle g = vk::ComponentSwizzle::eG,
                vk::ComponentSwizzle b = vk::ComponentSwizzle::eB,
                vk::ComponentSwizzle a = vk::ComponentSwizzle::eA,
                vk::ImageAspectFlagBits aspectMask = vk::ImageAspectFlagBits::eDepth,
                int baseMipLevel = 1, int levelCount = 0,
                int baseArrayLayer = 0, int layerCount = 1);

        vk::Image buildImage(vk::ImageCreateInfo imageCreateInfo);

        vk::ImageView createImageView(vk::Image image,
                                      vk::Format swapChainImageFormat,
                                      vk::ImageAspectFlagBits aspectBits);

        vk::ImageView buildImageView(vk::ImageViewCreateInfo imageViewCI);

        vk::ImageViewCreateInfo createImageViewCI(vk::Image image,
                                                  vk::Format imageFormat,
                                                  vk::ImageAspectFlagBits aspectBits);

        vk::ImageView buildImageView(int width, int height, float* data);
        AllocatedImage buildImage(int width, int height, float* colors, vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat);
        vk::ImageView buildImageView(AllocatedImage image,
                                     vk::ImageViewType imageViewType,
                                     vk::Format formatToLoad = vk::Format::eR8G8B8A8Unorm);

        vk::AttachmentDescription createAttachmentDesc(vk::Format format,
                                                       vk::AttachmentDescriptionFlagBits flags = {},
                                                       vk::SampleCountFlagBits samples = vk::SampleCountFlagBits::e1,
                                                       vk::AttachmentLoadOp attLoadOp = vk::AttachmentLoadOp::eClear,
                                                       vk::AttachmentStoreOp attachStoreOp = vk::AttachmentStoreOp::eStore,
                                                       vk::AttachmentLoadOp stencilLoadOp = vk::AttachmentLoadOp::eDontCare,
                                                       vk::AttachmentStoreOp stencilStoreOp = vk::AttachmentStoreOp::eDontCare,
                                                       vk::ImageLayout initialLayout = vk::ImageLayout::eUndefined,
                                                       vk::ImageLayout finalLayout = vk::ImageLayout::eShaderReadOnlyOptimal);

        vk::SubpassDescription createSubpassDesc(vk::PipelineBindPoint pipelineBindPoint = vk::PipelineBindPoint::eGraphics,
                                                 vk::SubpassDescriptionFlags flags = {},
                                                 int inputAttachmentCount = 0, vk::AttachmentReference* pInputAttachments = nullptr,
                                                 int colorAttachmentCount = 0, vk::AttachmentReference* pColorAttachments = nullptr,
                                                 vk::AttachmentReference* pResolveAttachments = nullptr,
                                                 vk::AttachmentReference* pDepthStencilAttachment = nullptr,
                                                 int preserveAttachmentCount = 0,
                                                 uint32_t* pPreserveAttachments = nullptr);

        vk::RenderPassCreateInfo createRenderPassCI(int attachmentCount,
                                                    vk::AttachmentDescription* pAttachments = nullptr,
                                                    int subpassCount = 0,
                                                    vk::SubpassDescription* pSubpasses = nullptr,
                                                    int dependencyCount = 0,
                                                    vk::SubpassDependency* pDependencies = nullptr,
                                                    vk::RenderPassCreateFlags flags = {});


        //to create the shader from code..
        vk::ShaderModule buildShaderModule(const shared_ptr<vector<uint32_t>> code);

        vk::ShaderModule buildShaderModule(string filename);

        //shader description:
        //vk::ShaderStageFlagBits::eVertex -> vertex shader
        //vk::ShaderStageFlagBits::eFragment -> fragment shader
        vk::PipelineShaderStageCreateInfo createPipelineShaderStageCI(vk::ShaderModule &module,
                                                                      vk::ShaderStageFlagBits type,
                                                                      const char *iniFunction = "main");

        vk::PipelineInputAssemblyStateCreateInfo createInputAssemblyCI(vk::PrimitiveTopology topology = vk::PrimitiveTopology::eTriangleList);

        vk::Viewport createViewPort(vk::Extent2D extent);

        vk::Framebuffer buildFrameBuffer(vk::FramebufferCreateInfo fbCreateInfo);

        vk::Rect2D createScissor(vk::Extent2D extent);

        vk::PipelineViewportStateCreateInfo createPipelineViewportStateCI(vk::Viewport viewport, vk::Rect2D scissor);

        vk::PipelineRasterizationStateCreateInfo createRasterizerStateCI(vk::PolygonMode polygonMode = vk::PolygonMode::eFill,
                                                                         vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eNone,
                                                                         vk::FrontFace frontFace = vk::FrontFace::eClockwise);

        vk::PipelineMultisampleStateCreateInfo createMultisampleStateCI(vk::SampleCountFlagBits multiSample = vk::SampleCountFlagBits::e1);

        vk::PipelineColorBlendAttachmentState createAlphaBlendingColorBlendAttachState();

        vk::PipelineColorBlendStateCreateInfo createAlphaBlendingColorBlendStateCI(vk::PipelineColorBlendAttachmentState colorBlendAttachment);


        vk::PipelineDepthStencilStateCreateInfo createDepthStencilCI(bool bDepthTest = true, bool bDepthWrite = true, vk::CompareOp compareOp = vk::CompareOp::eLessOrEqual);

        vk::PipelineLayout buildPipelineLayout(int amountPushConstants = 0,
                                               vk::PushConstantRange* ranges = nullptr,
                                               shared_ptr<vector<vk::DescriptorSetLayout>> setsLayout = nullptr);

        vk::Pipeline buildGraphicsPipeline(
                vk::RenderPass &renderPass,
                vector<vk::PipelineShaderStageCreateInfo> &shaderStages,
                VertexInterface &vertex,
                vk::PipelineInputAssemblyStateCreateInfo &inputAssembly,
                vk::PipelineViewportStateCreateInfo &viewportState,
                vk::PipelineRasterizationStateCreateInfo &rasterizer,
                vk::PipelineMultisampleStateCreateInfo &multisampling,
                vk::PipelineColorBlendStateCreateInfo &colorBlending,
                vk::PipelineLayout &pipelineLayout);

        vk::Pipeline buildGraphicsPipeline(vk::GraphicsPipelineCreateInfo graphCI);

        vk::RenderPass buildRenderPass(vk::Format swapChainImageFormat);

        vk::RenderPass buildRenderPass(vk::RenderPassCreateInfo rpCI);

        AllocatedBuffer buildVertexBuffer(void *data, int sizeOfType, int numVerts);

        //will enqueue the destruction of the created buffer
        AllocatedBuffer buildBuffer(size_t allocSize, vk::BufferUsageFlags usage, VmaMemoryUsage memoryUsage);

        //will create the buffer and NOT enqueue deletion
        AllocatedBuffer allocateBuffer(size_t allocSize, vk::BufferUsageFlags usage, VmaMemoryUsage memoryUsage);


        vk::WriteDescriptorSet createWriteDescriptorBuffer(
                vk::DescriptorType type,
                vk::DescriptorSet dstSet,
                vk::DescriptorBufferInfo* bufferInfo,
                uint32_t binding);

        vk::WriteDescriptorSet createWriteDescriptorImage(
                vk::DescriptorType type,
                vk::DescriptorSet dstSet,
                vk::DescriptorImageInfo* bufferInfo,
                uint32_t binding,
                int descriptorCount = 1);

        vk::SamplerCreateInfo createSamplerCI(vk::Filter filters,
                                              vk::SamplerAddressMode samplerAdressMode = vk::SamplerAddressMode::eRepeat,
                                              vk::BorderColor borderColor = vk::BorderColor::eFloatOpaqueWhite,
                                              float mipLodBias = 0.0f,
                                              float maxAnisotropy = 1.0f,
                                              float minLod = 0.0f,
                                              float maxLod = std::numeric_limits<float>::max(),
                                              vk::CompareOp compareOp = vk::CompareOp::eLessOrEqual);


        vk::Sampler buildSampler(vk::Filter filters, vk::SamplerAddressMode samplerAdressMode = vk::SamplerAddressMode::eRepeat);
        vk::Sampler buildSampler(vk::SamplerCreateInfo createInfo);

        vk::CommandBufferBeginInfo createCommandBufferBeginInfo(vk::CommandBufferUsageFlagBits flags);
        vk::SubmitInfo createSubmitInfo(vk::CommandBuffer* cmd, int commandBufferCount = 1);

        //create an _image from file..
        AllocatedImage buildImageFromFile(string path, vk::Format formatToLoad);

        AllocatedImage allocateImage(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_GPU_ONLY, bool queueFreeMemory = true);

        shared_ptr<AllocatedImage> allocateImagePtr(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_GPU_ONLY, bool queueFreeMemory = true);

        //create _image from RGBA color
        AllocatedImage buildImageFromColor(glm::vec4 , vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat);

        //create _image from RGBA color
        vk::ImageView buildTextureFromColor(glm::vec4 color, vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat);

        AllocatedImage buildHDRFromFile(string path, vk::Format formatToLoad = vk::Format::eR32G32B32A32Sfloat);

        vk::Extent2D getTextureExtents(string path);
        AllocatedImage buildCubeMapFromFiles(shared_ptr<vector<string>> path, vk::Format formatToLoad = vk::Format::eR8G8B8A8Srgb, int mips = 1);
        AllocatedImage buildCubeMapFromFile(string path, vk::Format formatToLoad = vk::Format::eR8G8B8A8Srgb);
        AllocatedImage buildCubeBoxWithMipsFromFile(shared_ptr<unordered_map<int, shared_ptr<vector<string>>>> mipSizePath, vk::Format formatToLoad = vk::Format::eR8G8B8A8Srgb);

        //create _image from RGBA color
        vk::ImageView buildTextureFromFile(string path, vk::Format imageFormat = vk::Format::eR8G8B8A8Srgb);

        vk::DescriptorSet buildDescriptorSet(vk::DescriptorSetAllocateInfo descSetInfo);
        vk::DescriptorSet buildDescriptorSet(vk::DescriptorPool descPool, uint32_t descSetCount, vk::DescriptorSetLayout * descLayout);

        //init the buffer in GPU
        //send the data to GPU immediately
        void updateGPUBuffer(AllocatedBuffer& stagingBuffer, AllocatedBuffer& destBuffer, int bufferSize);

        //init the buffer in GPU
        //send the data to GPU immediately
        void updateGPUBuffer(void* dataToCopy, AllocatedBuffer& destBuffer, int bufferSize);

        AllocatedBuffer createStagingBuffer(void* dataToCopy, int bufferSize, vk::BufferUsageFlagBits flags = vk::BufferUsageFlagBits::eTransferSrc);

        //init the _image in GPU
        //send the data to GPU immediately
        void updateGPUImage(AllocatedBuffer& stagingBuffer,
                            AllocatedImage& destBuffer,
                            vk::Extent3D extent,
                            vk::ImageSubresourceLayers layers);

        void updateGPUImage(AllocatedBuffer& stagingBuffer,
                            AllocatedImage& destBuffer,
                            vk::Extent3D extent,
                            vk::ImageSubresourceRange range);

        //map the memoryPtr to buffer
        void mapMemory(AllocatedBuffer& stagingBuffer, void* memoryPtr, int bufferSize);

        shared_ptr<VKCore> getCore();

    private:
        shared_ptr<VKCore> _core;
        shared_ptr<DeletorQueue> _deletorQueue;
        bool _enqueueDelete = true;
        vk::Device _device;


        void copyImageInfo(vk::ImageCreateInfo srcImageCI, AllocatedImage& dstImage);
        int getFormatSize(vk::Format format);
    };


}
#endif //VULKAN_RENDERER_VKFACTORY_H
