//
// Created by Enrique on 19/07/2021.
//

#ifndef VULKAN_RENDERER_VS_INPUT_DATA_H
#define VULKAN_RENDERER_VS_INPUT_DATA_H
#include <vulkan/vulkan.hpp>

namespace scraphat::render::vulkan
{
	struct VS_INPUT_ELEMENT_DATA
	{
		//description name
		string description;

		//DXGI format
		vk::Format format;

		//size of the format
		int size;

		//per pixel or per vertex
		vk::VertexInputAttributeDescription attributeDescription;
	};
}
#endif //VULKAN_RENDERER_VS_INPUT_DATA_H
