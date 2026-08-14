//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_GAUSSBUFFER_H
#define VULKAN_RENDERER_GAUSSBUFFER_H
#include "../../Def/BufferSlots.h"
layout(set = FB_BINDING, binding = FB_GAUSSIAN_DISTRIBUTION_BUFFER) uniform GAUSS_BUFFER
{
    vec4 offsets[64];
    vec4 weight[32];
} GAUSS_B;

#endif //VULKAN_RENDERER_GAUSSBUFFER_H
