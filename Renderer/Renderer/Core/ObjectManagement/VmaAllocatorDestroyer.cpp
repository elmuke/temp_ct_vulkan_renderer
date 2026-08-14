//
// Created by Enrique on 15/02/2022.
//

#include "VmaAllocatorDestroyer.h"
namespace scraphat::render::vulkan
{
    VmaAllocatorDestroyer::VmaAllocatorDestroyer(VmaAllocator vmaAllocator):
        VmaDestroyerBase(vmaAllocator)
    {

    }

    void VmaAllocatorDestroyer::destroy()
    {
        vmaDestroyAllocator(_allocator);
    }
}