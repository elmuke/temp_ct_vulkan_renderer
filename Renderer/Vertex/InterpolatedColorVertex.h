//
// Created by Enrique on 25/06/2021.
//

#ifndef VULKAN_RENDERER_INTERPOLATEDCOLORVERTEX_H
#define VULKAN_RENDERER_INTERPOLATEDCOLORVERTEX_H
#include "Vertex.h"

struct InterpolatedColorVertex
{
public:

    // Vertex normal
    glm::vec3 Pos;

    // Vertex normal
	glm::vec3 Norm;

	// Vertex texture coordinate
	glm::vec2 Text;

	// Vertex normal tangent
	glm::vec4 Tangent;

	// Vertex BiTangent
	//glm::vec4 BiTangent;

	// Vertex color
	glm::vec4 Color;

	vk::VertexInputBindingDescription getBindingDescription();
	shared_ptr<std::vector<vk::VertexInputAttributeDescription>> getAttributeDescription();

};

#endif //VULKAN_RENDERER_INTERPOLATEDCOLORVERTEX_H
