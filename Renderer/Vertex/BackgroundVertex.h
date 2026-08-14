//
// Created by Enrique on 08/05/2024.
//

#ifndef VULKAN_RENDERER_BACKGROUNDVERTEX_H
#define VULKAN_RENDERER_BACKGROUNDVERTEX_H

#include "Vertex.h"

struct BackgroundVertex
{
    // Vertex normal
    glm::vec3 Pos;

    // Vertex texture coordinate
    glm::vec2 Text;

    vk::VertexInputBindingDescription getBindingDescription();
    shared_ptr<std::vector<vk::VertexInputAttributeDescription>> getAttributeDescription();
};


#endif //VULKAN_RENDERER_BACKGROUNDVERTEX_H
