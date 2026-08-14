//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_VMAIMAGEDESTROYER_H
#define VULKAN_RENDERER_VMAIMAGEDESTROYER_H
#include "VmaDestroyerBase.h"
#include <vulkan/vulkan.hpp>
#include <Def/AllocatedStructs.h>

namespace scraphat::render::vulkan
{
    class VmaImageDestroyer: public VmaDestroyerBase
    {
    public:
        VmaImageDestroyer(VmaAllocator vmaAllocator,
                          vk::Image vkImage,
                          VmaAllocation memoryAllocation);
        void destroy();
    protected:
        AllocatedImage _image;
    };
}

#endif //VULKAN_RENDERER_VMAIMAGEDESTROYER_H
