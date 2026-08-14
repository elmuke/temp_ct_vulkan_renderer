//
// Created by Enrique on 20/07/2021.
//

#ifndef VULKAN_RENDERER_VKPIPELINEBUILDER_H
#define VULKAN_RENDERER_VKPIPELINEBUILDER_H
#include <vector>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <Factory/IResourceFactory.h>
using namespace std;

namespace scraphat::render::vulkan
{
	class VKPipelineBuilder
	{
	public:
        VKPipelineBuilder(shared_ptr<IResourceFactory> factory);

        shared_ptr<std::vector<vk::PipelineShaderStageCreateInfo>> shaderStages;
		vk::PipelineVertexInputStateCreateInfo vertexInputInfo;
		vk::PipelineInputAssemblyStateCreateInfo inputAssembly;
		vk::Viewport viewport;
		vk::Rect2D scissor;
		vk::PipelineRasterizationStateCreateInfo rasterizer;
		vk::PipelineColorBlendAttachmentState colorBlendAttachment;
		vk::PipelineMultisampleStateCreateInfo multisampling;
		vk::PipelineLayout pipelineLayout;
		vk::PipelineDepthStencilStateCreateInfo depthStencil;
		int subpassNumber = 0;

		//to setup Dynamic states..
		shared_ptr<vector<vk::PipelineDynamicStateCreateInfo>> dynamicStates = nullptr;
		vk::Pipeline buildPipeline(vk::RenderPass pass);

    protected:
        shared_ptr<IResourceFactory> _factory;
	};
}

#endif //VULKAN_RENDERER_VKPIPELINEBUILDER_H
