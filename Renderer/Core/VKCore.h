//
// Created by Enrique on 7/8/2021.
//

#ifndef VULKAN_RENDERER_VKCORE_H
#define VULKAN_RENDERER_VKCORE_H
#include <MainWindow/Window.h>
#include <vulkan/vulkan.hpp>
#include <vk_mem_alloc.h>
#include "VKBufferTracker.h"
#include "VKDescriptorTracker.h"
#include <memory>
#include <Renderer/Core/ObjectManagement/DeletorQueue.h>
#include <VK-bootstrap/VkBootstrap.h>
using namespace std;

namespace scraphat::render::vulkan
{
    class VKCore
    {
    public:
        VKCore();

        vkb::Instance vkInstance;
        vk::Queue vkGraphicsQueue;
        vk::Queue vkPresentQueue;
        uint32_t vkGraphicsQueueFamily;

        vk::PhysicalDevice vkPhysicalDevice;
        vk::Device vkDevice = nullptr;
        shared_ptr<DeletorQueue> vkDeletionQueue;
        shared_ptr<Window> window = nullptr;

        shared_ptr<VKBufferTracker> bufferTracker;
        shared_ptr<VKDescriptorTracker> descriptorTracker;

        vk::Extent2D vkSwapChainExtent;
        vk::SampleCountFlagBits vkAntiAliasing;

        //vma lib allocator (for memory allocation)
        VmaAllocator vmaAllocator = NULL;

        ~VKCore();
    };
}

#endif //VULKAN_RENDERER_