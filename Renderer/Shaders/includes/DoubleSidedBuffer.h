 //
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_DOUBLESIDEDBUFFER_H
#define VULKAN_RENDERER_DOUBLESIDEDBUFFER_H
layout(set = 1, binding = 2) uniform DoubleSidedBuffer
{
        vec4 normal;
} DOUBLE_SIDED_B;
#endif //VULKAN_RENDERER_DOUBLESIDEDBUFFER_H
