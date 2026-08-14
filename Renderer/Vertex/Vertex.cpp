//
// Created by Enrique on 25/06/2021.
//

#include "Vertex.h"

Vertex::Vertex(float x, float y, float z)
{
    Pos = glm::vec3(x,y,z);
}

Vertex::Vertex(glm::vec3 position)
{
    Pos = position;
}

Vertex::Vertex()
{
    Pos = glm::vec3(0,0,0);
}

void Vertex::setPosition(float x, float y, float z)
{
    Pos.x = x;
    Pos.y = y;
    Pos.z = z;
}

vk::VertexInputBindingDescription Vertex::getBindingDescription()
{
	vk::VertexInputBindingDescription bindingDescription = {};
	bindingDescription.binding = 0;
	bindingDescription.stride = sizeof(Vertex);
	bindingDescription.inputRate = vk::VertexInputRate::eVertex;

	return bindingDescription;
}

shared_ptr<std::vector<vk::VertexInputAttributeDescription>> Vertex::getAttributeDescription()
{
	shared_ptr<std::vector<vk::VertexInputAttributeDescription>> attributeDescriptions =
			make_shared<std::vector<vk::VertexInputAttributeDescription>>(1);

	attributeDescriptions->at(0).binding = 0;
	attributeDescriptions->at(0).location = 0;
	attributeDescriptions->at(0).format = vk::Format::eR32G32B32Sfloat;
	attributeDescriptions->at(0).offset = offsetof(Vertex, Pos);

	return attributeDescriptions;
}