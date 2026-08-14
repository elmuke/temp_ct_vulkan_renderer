//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_MODELBUFFER_H
#define VULKAN_RENDERER_MODELBUFFER_H
#include "../../Def/BufferSlots.h"
layout(set = FB_BINDING, binding = FB_MODEL_BUFFER) uniform ModelBuffer
{
    vec4 SSAO_COLOR;
} MODEL_B;
#endif //VULKAN_RENDERER_MODELBUFFER_H
