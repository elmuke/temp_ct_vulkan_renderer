//
// Created by Enrique on 25/11/2021.
//

#ifndef VULKAN_RENDERER_DESCRIPTORSCONFIGURATION_H
#define VULKAN_RENDERER_DESCRIPTORSCONFIGURATION_H
#include "BufferSlots.h"

namespace scraphat::render::vulkan
{
    //configuration for descriptor sets..
    //
    struct DescConfig
    {
        int slots[DESCRIPTOR_SETS_SIZE] = {0, 0, 0, 0, 0, 0};
    };
}
#endif //VULKAN_RENDERER_DESCRIPTORSCONFIGURATION_H
