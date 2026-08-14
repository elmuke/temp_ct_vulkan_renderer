//
// Created by Enrique on 25/06/2021.
//

#ifndef VULKAN_RENDERER_VERTEXINTERFACE_H
#define VULKAN_RENDERER_VERTEXINTERFACE_H
#include <glm/glm.hpp>
#include <vulkan/vulkan.hpp>
#include <memory>

using namespace std;

struct VertexInterface
{
public:
	virtual vk::VertexInputBindingDescription getBindingDescription() = 0;
	virtual shared_ptr<std::vector<vk::VertexInputAttributeDescription>> getAttributeDescription() = 0;
};


#endif //VULKAN_RENDERER_VERTEXINTERFACE_H
