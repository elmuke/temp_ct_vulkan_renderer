//
// Created by Enrique on 31/10/2021.
//

#ifndef VULKAN_RENDERER_BUFFERCONFIGURATION_H
#define VULKAN_RENDERER_BUFFERCONFIGURATION_H
#include <Def/BufferSlots.h>

namespace scraphat::render::vulkan
{
    struct BufferConfiguration
    {
        int globalBufferConfig[GLOBAL_BUFFER_SIZE] = {0, 0, 0};
        int frameBufferConfig[FB_BUFFER_SIZE] = {0, 0, 0, 0, 0, 0, 0};
    };
}
#endif //VULKAN_RENDERER_BUFFERCONFIGURATION_H
