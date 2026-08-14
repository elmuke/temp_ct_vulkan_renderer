//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_VMAALLOCATORDESTROYER_H
#define VULKAN_RENDERER_VMAALLOCATORDESTROYER_H

#include "VmaDestroyerBase.h"
#include <vulkan/vulkan.hpp>
#include <Def/AllocatedStructs.h>

namespace scraphat::render::vulkan
{
    class VmaAllocatorDestroyer: public VmaDestroyerBase
    {
    public:
        VmaAllocatorDestroyer(VmaAllocator vmaAllocator);
        void destroy();

    };
}


#endif //VULKAN_RENDERER_VMAALLOCATORDESTROYER_H
