//
// Created by Enrique on 7/8/2021.
//

#ifndef VULKAN_RENDERER_IRESOURCEFACTORY_H
#define VULKAN_RENDERER_IRESOURCEFACTORY_H

#include <Core/VKCore.h>
#include <vulkan/vulkan.hpp>
#include <memory>
#include <Vertex/VertexInterface.h>
#include <Vertex/Vertex.h>
#include <Def/AllocatedStructs.h>
#include <glm/glm.hpp>
#include <memory>
#include <unordered_map>

using namespace std;
namespace scraphat::render::vulkan
{
    /*
     * NAME CONVENTION:
     * create* -> will not queue a deletion of the resource
     * build* -> will queue the deletion of the resource
     * */

    class IResourceFactory
    {
    public:
        virtual VmaAllocator createVmaAllocator() = 0;

        virtual void setDeletor(shared_ptr<DeletorQueue> queue) = 0;

        virtual void enqueueDeleteObjects(bool enqueue) = 0;

        virtual vk::DescriptorSetLayout buildDescriptorSetLayout(vk::DescriptorSetLayoutCreateInfo dslCI) = 0;

        virtual vk::CommandPool buildCommandPool(vk::CommandPoolCreateInfo commandPoolCI) = 0;

        virtual vk::CommandBuffer buildCommandBuffer(vk::CommandBufferAllocateInfo) = 0;

        virtual vk::Fence buildFence(vk::FenceCreateInfo fenceCI) = 0;

        virtual vk::Semaphore buildSemaphore(vk::SemaphoreCreateInfo semaphoreCI) = 0;

        virtual vk::PresentInfoKHR createPresentInfo() = 0;
        virtual vk::RenderPassBeginInfo createRenderPassBeginCI(
                vk::RenderPass renderPass,
                vk::Extent2D windowExtent,
                vk::Framebuffer framebuffer,
                int clearValueCount = 1) = 0;

        virtual vk::ImageCreateInfo createImageCI(vk::ImageType imageType,
                                                  vk::Format imageFormat,
                                                  vk::Flags<vk::ImageUsageFlagBits> imageFlags,
                                                  int width, int height, int depth = 1,
                                                  int mipLevels = 1,
                                                  int arrayLayers = 1,
                                                  vk::SampleCountFlagBits samples = vk::SampleCountFlagBits::e1,
                                                  vk::ImageLayout initialLayout = vk::ImageLayout::eUndefined,
                                                  int queueFamilyIndexCount = 0,
                                                  uint32_t *pQueueFamilyIndices = NULL,
                                                  vk::SharingMode sharingMode = vk::SharingMode::eExclusive) = 0;

        virtual vk::ImageCreateInfo createImageCI(vk::Format format, vk::ImageUsageFlags usageFlags, vk::Extent3D extent) = 0;
        virtual vk::Image buildImage(vk::ImageCreateInfo imageCreateInfo) = 0;
        virtual vk::ImageView createImageView(vk::Image image, vk::Format imageFormat, vk::ImageAspectFlagBits aspectBits) = 0;
        virtual vk::ImageView buildImageView(vk::ImageViewCreateInfo imageViewCI) = 0;
        virtual vk::ImageView buildImageView(int width, int height, float* data) = 0;

        virtual vk::ImageView buildImageView(AllocatedImage image,
                                             vk::ImageViewType imageViewType,
                                             vk::Format formatToLoad = vk::Format::eR8G8B8A8Unorm) = 0;

        virtual vk::ImageViewCreateInfo createImageViewCI(
                vk::Image image, vk::Format format,
                vk::ImageViewType viewType = vk::ImageViewType::e2D,
                vk::ComponentSwizzle r = vk::ComponentSwizzle::eR,
                vk::ComponentSwizzle g = vk::ComponentSwizzle::eG,
                vk::ComponentSwizzle b = vk::ComponentSwizzle::eB,
                vk::ComponentSwizzle a = vk::ComponentSwizzle::eA,
                vk::ImageAspectFlagBits aspectMask = vk::ImageAspectFlagBits::eDepth,
                int baseMipLevel = 1, int levelCount = 0,
                int baseArrayLayer = 0, int layerCount = 1) = 0;

        virtual vk::ImageViewCreateInfo createImageViewCI(vk::Image image,
                                                          vk::Format imageFormat,
                                                          vk::ImageAspectFlagBits aspectBits) = 0;

        virtual vk::AttachmentDescription createAttachmentDesc(vk::Format format,
                                                               vk::AttachmentDescriptionFlagBits flags = {},
                                                               vk::SampleCountFlagBits samples = vk::SampleCountFlagBits::e1,
                                                               vk::AttachmentLoadOp attLoadOp = vk::AttachmentLoadOp::eClear,
                                                               vk::AttachmentStoreOp attachStoreOp = vk::AttachmentStoreOp::eStore,
                                                               vk::AttachmentLoadOp stencilLoadOp = vk::AttachmentLoadOp::eDontCare,
                                                               vk::AttachmentStoreOp stencilStoreOp = vk::AttachmentStoreOp::eDontCare,
                                                               vk::ImageLayout initialLayout = vk::ImageLayout::eUndefined,
                                                               vk::ImageLayout finalLayout = vk::ImageLayout::eShaderReadOnlyOptimal) = 0;

        virtual vk::SubpassDescription createSubpassDesc(vk::PipelineBindPoint pipelineBindPoint = vk::PipelineBindPoint::eGraphics,
                                                         vk::SubpassDescriptionFlags flags = {},
                                                         int inputAttachmentCount = 0, vk::AttachmentReference* pInputAttachments = NULL,
                                                         int colorAttachmentCount = 0, vk::AttachmentReference* pColorAttachments = NULL,
                                                         vk::AttachmentReference* pResolveAttachments = NULL,
                                                         vk::AttachmentReference* pDepthStencilAttachment = NULL,
                                                         int preserveAttachmentCount = 0,
                                                         uint32_t* pPreserveAttachments = NULL) = 0;

        virtual vk::RenderPassCreateInfo createRenderPassCI(int attachmentCount,
                                                            vk::AttachmentDescription* pAttachments = NULL,
                                                            int subpassCount = 0,
                                                            vk::SubpassDescription* pSubpasses = NULL,
                                                            int dependencyCount = 0,
                                                            vk::SubpassDependency* pDependencies = NULL,
                                                            vk::RenderPassCreateFlags flags = {}) = 0;

        //to create the shader from code..
        virtual vk::ShaderModule buildShaderModule(const shared_ptr<vector<uint32_t>> code) = 0;

        virtual vk::ShaderModule buildShaderModule(string filename) = 0;

        //shader description:
        //vk::ShaderStageFlagBits::eVertex -> vertex shader
        //vk::ShaderStageFlagBits::eFragment -> fragment shader
        virtual vk::PipelineShaderStageCreateInfo createPipelineShaderStageCI(vk::ShaderModule &module,
                                                                              vk::ShaderStageFlagBits type,
                                                                              const char *iniFunction = "main") = 0;

        virtual vk::FramebufferCreateInfo createFrameBufferCI(vk::RenderPass renderPass, vk::Extent2D extent, int layers=1) = 0;
        virtual vk::FramebufferCreateInfo createFrameBufferCI(vk::RenderPass renderPass,
                                                              int width, int height,
                                                              int attachmentCount = 0,
                                                              vk::ImageView* pAttachments = NULL,
                                                              int layers = 1,
                                                              vk::FramebufferCreateFlags flags = {}) = 0;

        virtual vk::CommandPoolCreateInfo createCommandPoolCI(uint32_t queueFamilyIndex, vk::CommandPoolCreateFlags flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer) = 0;

        virtual vk::CommandBufferAllocateInfo createCommandBufferAllocatedCI(vk::CommandPool pool,
                                                                             uint32_t count=1,
                                                                             vk::CommandBufferLevel level = vk::CommandBufferLevel::ePrimary) = 0;

        virtual vk::FenceCreateInfo createFenceCI() = 0;
        virtual vk::FenceCreateInfo createFenceCI(vk::FenceCreateFlagBits flags) = 0;
        virtual vk::SemaphoreCreateInfo createSemaphoreCI(vk::SemaphoreCreateFlagBits flags) = 0;

        virtual vk::DescriptorSetLayoutBinding createDescSetLayoutBinding(uint32_t binding,
                                                                          vk::DescriptorType type,
                                                                          vk::ShaderStageFlags stageFlags,
                                                                          uint32_t descriptorCount = 1) = 0;


        virtual vk::PipelineInputAssemblyStateCreateInfo createInputAssemblyCI(vk::PrimitiveTopology topology = vk::PrimitiveTopology::eTriangleList) = 0;

        virtual vk::Viewport createViewPort(vk::Extent2D extent) = 0;
        virtual vk::Framebuffer buildFrameBuffer(vk::FramebufferCreateInfo fbCreateInfo) = 0;

        virtual vk::Rect2D createScissor(vk::Extent2D extent) = 0;

        virtual vk::PipelineViewportStateCreateInfo createPipelineViewportStateCI(vk::Viewport viewport, vk::Rect2D scissor) = 0;

        virtual  vk::PipelineRasterizationStateCreateInfo createRasterizerStateCI(vk::PolygonMode polygonMode = vk::PolygonMode::eFill,
                                                                                  vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eNone,
                                                                                  vk::FrontFace frontFace = vk::FrontFace::eClockwise) = 0;

        virtual vk::PipelineMultisampleStateCreateInfo createMultisampleStateCI(vk::SampleCountFlagBits multiSample = vk::SampleCountFlagBits::e1) = 0;

        virtual vk::PipelineColorBlendAttachmentState createAlphaBlendingColorBlendAttachState() = 0;

        virtual vk::PipelineColorBlendStateCreateInfo
        createAlphaBlendingColorBlendStateCI(vk::PipelineColorBlendAttachmentState colorBlendAttachment) = 0;

        virtual vk::PipelineLayout buildPipelineLayout(int amountPushConstants = 0, vk::PushConstantRange* ranges = nullptr, shared_ptr<vector<vk::DescriptorSetLayout>> setsLayout = nullptr) = 0;

        virtual vk::Pipeline buildGraphicsPipeline(
                vk::RenderPass &renderPass,
                vector<vk::PipelineShaderStageCreateInfo> &shaderStages,
                VertexInterface &vertex,
                vk::PipelineInputAssemblyStateCreateInfo &inputAssembly,
                vk::PipelineViewportStateCreateInfo &viewportState,
                vk::PipelineRasterizationStateCreateInfo &rasterizer,
                vk::PipelineMultisampleStateCreateInfo &multisampling,
                vk::PipelineColorBlendStateCreateInfo &colorBlending,
                vk::PipelineLayout &pipelineLayout) = 0;

        virtual vk::Pipeline buildGraphicsPipeline(vk::GraphicsPipelineCreateInfo graphCI) = 0;

        virtual vk::RenderPass buildRenderPass(vk::Format swapChainImageFormat) = 0;
        virtual vk::RenderPass buildRenderPass(vk::RenderPassCreateInfo rpCI) = 0;

        virtual AllocatedBuffer buildVertexBuffer(void *data, int sizeOfType, int numVerts) = 0;

        //will enqueue the destruction of the created buffer
        virtual AllocatedBuffer buildBuffer(size_t allocSize, vk::BufferUsageFlags usage, VmaMemoryUsage memoryUsage) = 0;

        //will create the buffer and NOT enqueue deletion
        virtual AllocatedBuffer allocateBuffer(size_t allocSize, vk::BufferUsageFlags usage, VmaMemoryUsage memoryUsage) = 0;

        virtual vk::CommandBufferBeginInfo createCommandBufferBeginInfo(vk::CommandBufferUsageFlagBits flags) = 0;
        virtual vk::SubmitInfo createSubmitInfo(vk::CommandBuffer* cmd, int commandBufferCount = 1) = 0;

        virtual vk::WriteDescriptorSet createWriteDescriptorBuffer(
                vk::DescriptorType type,
                vk::DescriptorSet dstSet,
                vk::DescriptorBufferInfo* bufferInfo,
                uint32_t binding) = 0;

        virtual vk::WriteDescriptorSet createWriteDescriptorImage(
                vk::DescriptorType type,
                vk::DescriptorSet dstSet,
                vk::DescriptorImageInfo* bufferInfo,
                uint32_t binding,
                int descriptorCount = 1) = 0;

        virtual vk::SamplerCreateInfo createSamplerCI(vk::Filter filters,
                                                      vk::SamplerAddressMode samplerAdressMode = vk::SamplerAddressMode::eRepeat,
                                                      vk::BorderColor borderColor = vk::BorderColor::eFloatOpaqueBlack,
                                                      float mipLodBias = 0.0f,
                                                      float maxAnisotropy = 0.0f,
                                                      float minLod = 0.0f,
                                                      float maxLod = VK_LOD_CLAMP_NONE,
                                                      vk::CompareOp compareOp = vk::CompareOp::eLessOrEqual) = 0;

        virtual vk::PipelineDepthStencilStateCreateInfo createDepthStencilCI(bool bDepthTest = true, bool bDepthWrite = true, vk::CompareOp compareOp = vk::CompareOp::eLessOrEqual) = 0;
        virtual vk::Sampler buildSampler(vk::Filter filters, vk::SamplerAddressMode samplerAdressMode = vk::SamplerAddressMode::eRepeat) = 0;
        virtual vk::Sampler buildSampler(vk::SamplerCreateInfo createInfo) = 0;

        virtual AllocatedImage buildHDRFromFile(string path, vk::Format formatToLoad = vk::Format::eR32G32B32A32Sfloat) = 0;

        virtual vk::Extent2D getTextureExtents(string path) = 0;
        virtual AllocatedImage buildCubeMapFromFiles(shared_ptr<vector<string>> path, vk::Format formatToLoad = vk::Format::eR8G8B8A8Unorm, int mips = 1) = 0;
        virtual AllocatedImage buildCubeMapFromFile(string path, vk::Format formatToLoad = vk::Format::eR8G8B8A8Unorm) = 0;

        virtual AllocatedImage buildImageFromFile(string path, vk::Format formatToLoad = vk::Format::eR8G8B8A8Srgb) = 0;
        virtual AllocatedImage allocateImage(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_GPU_ONLY, bool queueFreeMemory = true) = 0;
        virtual shared_ptr<AllocatedImage> allocateImagePtr(vk::ImageCreateInfo createInfo, VmaMemoryUsage memoryUsage = VMA_MEMORY_USAGE_GPU_ONLY, bool queueFreeMemory = true) = 0;
        virtual AllocatedImage buildImageFromColor(glm::vec4 color, vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat) = 0;
        virtual AllocatedImage buildImage(int width, int height, float* colors, vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat) = 0;

        virtual vk::ImageView buildTextureFromColor(glm::vec4 color, vk::Format imageFormat = vk::Format::eR32G32B32A32Sfloat) = 0;
        virtual vk::ImageView buildTextureFromFile(string path, vk::Format imageFormat = vk::Format::eR8G8B8A8Srgb) = 0;
        virtual vk::DescriptorSet buildDescriptorSet(vk::DescriptorSetAllocateInfo descSetInfo) = 0;
        virtual vk::DescriptorSet buildDescriptorSet(vk::DescriptorPool descPool, uint32_t descSetCount, vk::DescriptorSetLayout * descLayout) = 0;


        //init the buffer in GPU
        //send the data to GPU immediately
        virtual void updateGPUBuffer(AllocatedBuffer& stagingBuffer, AllocatedBuffer& destBuffer, int bufferSize) = 0;

        //init the buffer in GPU
        //send the data to GPU immediately
        virtual void updateGPUBuffer(void* dataToCopy, AllocatedBuffer& destBuffer, int bufferSize) = 0;

        virtual AllocatedBuffer createStagingBuffer(void* dataToCopy, int bufferSize, vk::BufferUsageFlagBits flags = vk::BufferUsageFlagBits::eTransferSrc) = 0;

        //init the _image in GPU
        //send the data to GPU immediately
        virtual void updateGPUImage(AllocatedBuffer& stagingBuffer,
                                    AllocatedImage& destBuffer,
                                    vk::Extent3D extent,
                                    vk::ImageSubresourceLayers layers) = 0;

        //init the _image in GPU
        //send the data to GPU immediately
        virtual void updateGPUImage(AllocatedBuffer& stagingBuffer,
                                    AllocatedImage& destBuffer,
                                    vk::Extent3D extent,
                                    vk::ImageSubresourceRange range) = 0;


        //map the memoryPtr to buffer
        virtual void mapMemory(AllocatedBuffer& stagingBuffer, void* memoryPtr, int bufferSize) = 0;

        virtual shared_ptr<VKCore> getCore() = 0;

        //path for each texture mip ordered by cube face
        //example:
        /*
         * 1024: ("c:/1024/left.png",
         *      "c:/1024/right.png",
         *      "c:/1024/top.png",
         *      "c:/1024/bottom.png",
         *      "c:/1024/front.png",
         *      "c:/1024/back.png")
         * 512: ("c:/512/left.png",
         *      "c:/512/right.png",
         *      "c:/512/top.png",
         *      "c:/512/bottom.png",
         *      "c:/512/front.png",
         *      "c:/512/back.png")*/
        virtual AllocatedImage buildCubeBoxWithMipsFromFile(shared_ptr<unordered_map<int, shared_ptr<vector<string>>>> mipSizePath, vk::Format formatToLoad = vk::Format::eR8G8B8A8Unorm) = 0;
    };
}

#endif //VULKAN_RENDERER_IRESOURCEFACTORY_H
