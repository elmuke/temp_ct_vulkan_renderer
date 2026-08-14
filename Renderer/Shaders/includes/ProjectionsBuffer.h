//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_PROJECTIONSBUFFER_H
#define VULKAN_RENDERER_PROJECTIONSBUFFER_H

layout(set = 1, binding = 0) uniform ProjectionsBuffer
{
// View Matrix
    mat4 VP;
} PROJECTIONS_B;
#endif //VULKAN_RENDERER_PROJECTIONSBUFFER_H
