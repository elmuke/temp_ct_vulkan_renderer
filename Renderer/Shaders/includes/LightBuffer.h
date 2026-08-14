//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_LIGHTBUFFER_H
#define VULKAN_RENDERER_LIGHTBUFFER_H
#include "../../Def/BufferSlots.h"
struct SingleLightBufferType
{
    vec4 SPECULAR_COLOR;
    vec4 LIGHT_POSITION;
    mat4 LIGHT_VP;
    vec4 LIGHT_COLOR;
    vec4 LIGHT_PARAMS;
};


//for the array of lights
layout(set = GLOBAL_BUFFER_BINDING, binding = GLOBAL_LIGHT_BUFFER) uniform LIGHTS
{
    SingleLightBufferType light[MAX_LIGHT_NUMBER];

    float LIGHT_SIZE;
    float SPECULAR_POWER;
    float A;
    float B;

} LIGHTS_B;
#endif //VULKAN_RENDERER_LIGHTBUFFER_H
