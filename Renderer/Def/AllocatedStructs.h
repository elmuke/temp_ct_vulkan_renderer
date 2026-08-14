//
// Created by Enrique on 7/9/2021.
//

#ifndef VULKAN_RENDERER_ALLOCATEDSTRUCTS_H
#define VULKAN_RENDERER_ALLOCATEDSTRUCTS_H

#include <vulkan/vulkan.hpp>
#include <vk_mem_alloc.h>
namespace scraphat::render::vulkan
{
    struct AllocatedBuffer
    {
        AllocatedBuffer(){}
        AllocatedBuffer(vk::Buffer buffer, VmaAllocation vmaAllocation)
        {
            vkBuffer = buffer;
            memoryAllocation = vmaAllocation;
        }

        vk::Buffer vkBuffer;
        VmaAllocation memoryAllocation;
    };

    struct AllocatedImage
    {
        AllocatedImage()
        {
            //default 2D image
            range.aspectMask = vk::ImageAspectFlagBits::eColor;
            range.baseMipLevel = 0;
            range.levelCount = 1;
            range.baseArrayLayer = 0;
            range.layerCount = 1;

        }

        AllocatedImage(vk::Image image, vk::Format imageFormat, VmaAllocation vmaAllocation)
        {
            vkImage = image;
            memoryAllocation = vmaAllocation;

            //default 2D image
            range.aspectMask = vk::ImageAspectFlagBits::eColor;
            range.baseMipLevel = 0;
            range.levelCount = 1;
            range.baseArrayLayer = 0;
            range.layerCount = 1;

            vkFormat = imageFormat;
        }

        vk::Image vkImage = nullptr;
        VmaAllocation memoryAllocation = nullptr;
        vk::Extent3D vkExtent = {0,0,0};
        vk::ImageSubresourceRange range = {};
        vk::Format vkFormat;
    };
}
#endif //VULKAN_RENDERER_ALLOCATEDSTRUCTS_H
