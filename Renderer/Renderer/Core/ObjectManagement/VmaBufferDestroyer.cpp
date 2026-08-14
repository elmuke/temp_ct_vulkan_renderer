//
// Created by Enrique on 15/02/2022.
//

#include "VmaBufferDestroyer.h"
namespace scraphat::render::vulkan
{
    VmaBufferDestroyer::VmaBufferDestroyer(VmaAllocator vmaAllocator,
                                         vk::Buffer vkBuffer,
                                         VmaAllocation memoryAllocation):
            VmaDestroyerBase(vmaAllocator),
            _buffer(vkBuffer, memoryAllocation)
    {

    }

    void VmaBufferDestroyer::destroy()
    {
        vmaDestroyBuffer(_allocator, _buffer.vkBuffer, _buffer.memoryAllocation);
    }
}