//
// Created by Enrique on 08/05/2024.
//

#ifndef VULKAN_RENDERER_BACKGROUND_VERTICES_H
#define VULKAN_RENDERER_BACKGROUND_VERTICES_H
#include <glm/glm.hpp>
#include <Vertex/BackgroundVertex.h>

namespace scraphat::render::vulkan
{
    int backgroundVerticesAmount = 6;

    BackgroundVertex backgroundVertices[] =
            {
                    // positions
                    {{-1.0f, -1.0f, 1.0f},{0.0f, 0.0f}},
                    {{-1.0f, 1.0f, 1.0f},{0.0f, 1.0f}},
                    {{1.0f, -1.0f, 1.0f},{1.0f, 0.0f}},
                    {{-1.0f, 1.0f, 1.0f},{0.0f, 1.0f}},
                    {{1.0f,  1.0f, 1.0f},{1.0f, 1.0f}},
                    {{1.0f, -1.0f, 1.0f},{1.0f, 0.0f}}
            };
}
#endif //VULKAN_RENDERER_BACKGROUND_VERTICES_H
