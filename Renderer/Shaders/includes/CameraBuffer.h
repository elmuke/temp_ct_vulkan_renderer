//
// Created by Enrique on 31/01/2022.
//

#ifndef VULKAN_RENDERER_CAMERABUFFER_H
#define VULKAN_RENDERER_CAMERABUFFER_H
//camera buffer to get the camera position etc..
layout(set = 0, binding = 0) uniform CameraBuffer
{
    vec3 POSITION;
    float PADDING;
} CAMERA_B;
#endif //VULKAN_RENDERER_CAMERABUFFER_H
