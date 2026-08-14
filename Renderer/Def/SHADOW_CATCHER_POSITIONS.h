//
// Created by Enrique on 08/05/2024.
//

#ifndef VULKAN_RENDERER_SHADOW_CATCHER_POSITIONS_H
#define VULKAN_RENDERER_SHADOW_CATCHER_POSITIONS_H
#include <glm/glm.hpp>

namespace scraphat::render::vulkan
{
    int shadowCatcherVerticesAmount = 6;
    glm::vec3 shadowCatcherVertices[] =
            {
                    // positions
                    {-5.0f,  0.0f, -5.0f},
                    {-5.0f, 0.0f, 5.0f},
                    {5.0f,  0.0f, 5.0f},
                    {-5.0f,  0.0f, -5.0f},
                    {5.0f,  0.0f, 5.0f},
                    {5.0f,  0.0f, -5.0f}
            };
}

#endif //VULKAN_RENDERER_SHADOW_CATCHER_POSITIONS_H
