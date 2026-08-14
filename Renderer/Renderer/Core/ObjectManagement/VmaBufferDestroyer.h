//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_VMABUFFERDESTROYER_H
#define VULKAN_RENDERER_VMABUFFERDESTROYER_H

#include "VmaDestroyerBase.h"
#include <vulkan/vulkan.hpp>
#include <Def/AllocatedStructs.h>

namespace scraphat::render::vulkan
{
    class VmaBufferDestroyer: public VmaDestroyerBase
    {
    public:
        VmaBufferDestroyer(VmaAllocator vmaAllocator,
                          vk::Buffer vkBuffer,
                          VmaAllocation memoryAllocation);
        void destroy();
    protected:
        AllocatedBuffer _buffer;
    };
}


#endif //VULKAN_RENDERER_VMABUFFERDESTROYER_H
