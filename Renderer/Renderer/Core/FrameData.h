//
// Created by Enrique on 23/07/2021.
//

#ifndef VULKAN_RENDERER_FRAMEDATA_H
#define VULKAN_RENDERER_FRAMEDATA_H
#include <vulkan/vulkan.hpp>
#include <Def/BufferType.h>
#include <Def/AllocatedStructs.h>
#include <Renderer/Core/DescriptorManager.h>
namespace scraphat::render::vulkan
{
	struct FrameData
	{
		vk::Semaphore presentSemaphore, renderSemaphore;
		vk::Fence renderFence;

		vk::CommandPool commandPool;
		vk::CommandBuffer commandBuffer;

		shared_ptr<DescriptorManager> descManager;

		void init(const shared_ptr<Globals>& globals)
        {
		    descManager = make_shared<DescriptorManager>(globals);
        }

    };
}
#endif //VULKAN_RENDERER_FRAMEDATA_H
