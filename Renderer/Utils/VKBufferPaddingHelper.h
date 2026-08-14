//
// Created by Enrique on 01/11/2021.
//

#ifndef VULKAN_RENDERER_VKBUFFERPADDINGHELPER_H
#define VULKAN_RENDERER_VKBUFFERPADDINGHELPER_H
namespace scraphat::render::vulkan
{
    class VKBufferPaddingHelper
    {
    public:
        static size_t padUniformBufferSize(vk::PhysicalDeviceProperties gpuProperties, size_t originalSize)
        {
            // Calculate required alignment based on minimum device offset alignment
            size_t minUboAlignment = gpuProperties.limits.minUniformBufferOffsetAlignment;
            size_t alignedSize = originalSize;
            if (minUboAlignment > 0)
            {
                alignedSize = (alignedSize + minUboAlignment - 1) & ~(minUboAlignment - 1);
            }
            return alignedSize;
        }
    };
}
#endif //VULKAN_RENDERER_VKBUFFERPADDINGHELPER_H
