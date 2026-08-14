//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_RESOLUTIONBUFFER_H
#define VULKAN_RENDERER_RESOLUTIONBUFFER_H
#include "../../Def/BufferSlots.h"

//for the array of lights
layout(set = FB_BINDING, binding = FB_RESOLUTION_BUFFER) uniform RESOLUTION
{
    vec4 Current;
    vec4 ShadowMap;
} RESOLUTION_B;
#endif //VULKAN_RENDERER_RESOLUTIONBUFFER_H
