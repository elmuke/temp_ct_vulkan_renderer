//
// Created by Enrique on 25/06/2021.
//

#ifndef VULKAN_RENDERER_VERTEX_H
#define VULKAN_RENDERER_VERTEX_H
#include <glm/glm.hpp>
#include <vulkan/vulkan.hpp>
#include "VertexInterface.h"
#include <stddef.h>

struct Vertex
{
public:
	// Vertex position
	glm::vec3 Pos;

	vk::VertexInputBindingDescription getBindingDescription();
	shared_ptr<std::vector<vk::VertexInputAttributeDescription>> getAttributeDescription();

	Vertex(float x, float y, float z);
	Vertex();
	Vertex(glm::vec3 position);

    void setPosition(float x, float y, float z);
};


#endif //VULKAN_RENDERER_VERTEX_H
