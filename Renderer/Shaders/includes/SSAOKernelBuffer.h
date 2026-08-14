//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_SSAOKERNELBUFFER_H
#define VULKAN_RENDERER_SSAOKERNELBUFFER_H
#include "../../Def/BufferSlots.h"

#define MAX_KERNEL_SIZE 512
//SSAO kernel
layout(set = FB_BINDING, binding = FB_POISSON_KERNEL_BUFFER) uniform Kernel
{
    vec4 POSITION[MAX_KERNEL_SIZE];
} SSAO_KERNEL_B;

#endif //VULKAN_RENDERER_SSAOKERNELBUFFER_H
