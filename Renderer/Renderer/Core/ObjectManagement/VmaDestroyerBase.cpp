//
// Created by Enrique on 15/02/2022.
//

#include "VmaDestroyerBase.h"
namespace scraphat::render::vulkan
{
    VmaDestroyerBase::VmaDestroyerBase(VmaAllocator vmaAllocator)
    {
        _allocator = vmaAllocator;
    }
}