//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_VMADESTROYERBASE_H
#define VULKAN_RENDERER_VMADESTROYERBASE_H
#include <vk_mem_alloc.h>
#include <Def/VKObjectManagement.h>
#include "ObjectDestroyerBase.h"
using namespace std;

namespace scraphat::render::vulkan
{
    class VmaDestroyerBase: public ObjectDestroyerBase
    {
    public:
        VmaDestroyerBase(VmaAllocator vmaAllocator);

    protected:
        VmaAllocator _allocator;
    };
}

#endif //VULKAN_RENDERER_VMADESTROYERBASE_H
