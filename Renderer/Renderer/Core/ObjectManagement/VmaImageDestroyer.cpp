//
// Created by Enrique on 15/02/2022.
//

#include "VmaImageDestroyer.h"
namespace scraphat::render::vulkan
{
    VmaImageDestroyer::VmaImageDestroyer(VmaAllocator vmaAllocator,
                                        vk::Image vkImage,
                                        VmaAllocation memoryAllocation):
            VmaDestroyerBase(vmaAllocator),
            _image(vkImage, vk::Format::eR32G32B32A32Sfloat,memoryAllocation)
    {

    }

    void VmaImageDestroyer::destroy()
    {
        vmaDestroyImage(_allocator, _image.vkImage, _image.memoryAllocation);
    }
}