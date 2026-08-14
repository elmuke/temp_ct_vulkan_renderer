//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_SHADERBUFFER_H
#define VULKAN_RENDERER_SHADERBUFFER_H
#include "../../Def/BufferSlots.h"
layout(set = FB_BINDING, binding = FB_SHADER_BUFFER) uniform SHADER_BUFFER
{
    float POISSON_RATIO; //sampler size (PCF_SIZE*2)
    float Ks; //specular refletivity constant
    float Kd; //diffuse constant
    float A; //shininess (specular lights size)
} SHADER_B;
#endif //VULKAN_RENDERER_SHADERBUFFER_H
