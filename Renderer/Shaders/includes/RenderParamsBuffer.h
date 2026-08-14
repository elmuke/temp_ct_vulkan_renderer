//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_RENDERPARAMSBUFFER_H
#define VULKAN_RENDERER_RENDERPARAMSBUFFER_H
#include "../../Def/BufferSlots.h"
layout(set = GLOBAL_BUFFER_BINDING, binding = GLOBAL_RENDER_PARAMS_BUFFER) uniform render_params
{
    float ATTENUATION_A;
    float ATTENUATION_B;
    float EXPOSURE;
    float AMBIENT_INTENSITY;
} RENDER_PARAMS;

#endif //VULKAN_RENDERER_RENDERPARAMSBUFFER_H
