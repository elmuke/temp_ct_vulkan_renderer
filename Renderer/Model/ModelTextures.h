//
// Created by Enrique on 18/07/2021.
//

#ifndef VULKAN_RENDERER_MODELTEXTURES_H
#define VULKAN_RENDERER_MODELTEXTURES_H
#include <vulkan/vulkan.hpp>
#include <glm/glm.hpp>
#include <Mesh/mesh_enums.h>

namespace scraphat::render::vulkan
{
	struct ModelTextures
	{
		string path = "";
		vk::ImageView texture = nullptr;
		glm::vec4 color = {};

		//to the VKModel decide how to load the texture as RGB or as SRGB
		TEXTURE_FORMAT loadTextureFormat = TEXTURE_FORMAT::TEXTURE_RGB;

	};
}



#endif //VULKAN_RENDERER_MODELTEXTURES_H
