//
// Created by Enrique on 18/07/2021.
//

#ifndef VULKAN_RENDERER_UPLOADCONTEXT_H
#define VULKAN_RENDERER_UPLOADCONTEXT_H
#include <vulkan/vulkan.hpp>

namespace scraphat::render::vulkan
{
	struct UploadContext
	{
		vk::Fence uploadFence;
		vk::CommandPool commandPool;
	};
}
#endif //VULKAN_RENDERER_UPLOADCONTEXT_H
