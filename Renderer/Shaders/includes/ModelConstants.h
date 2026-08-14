//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_MODELCONSTANTS_H
#define VULKAN_RENDERER_MODELCONSTANTS_H
layout(push_constant) uniform PER_OBJECT
{
    mat4 World;

    int Albedo;
    int Nmap;
    int Metalness;
    int Roughness;
    int Mixing;
    int Solid;
    int AO;

    float Exposure;
} MODEL_CONSTANTS;
#endif //VULKAN_RENDERER_MODELCONSTANTS_H
