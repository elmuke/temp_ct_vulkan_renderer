//
// Created by Enrique on 20/07/2021.
//

#include "VKPipelineBuilder.h"

#include <utility>

namespace scraphat::render::vulkan
{
    VKPipelineBuilder::VKPipelineBuilder(shared_ptr<IResourceFactory> factory)
    {
        _factory = factory;
    }

	vk::Pipeline VKPipelineBuilder::buildPipeline(vk::RenderPass pass)
	{
		//make viewport state from our stored viewport and scissor.
		//at the moment we wont support multiple viewports or scissors
		vk::PipelineViewportStateCreateInfo viewportState = {};
		viewportState.viewportCount = 1;
		viewportState.pViewports = &viewport;
		viewportState.scissorCount = 1;
		viewportState.pScissors = &scissor;

		//setup dummy color blending. We arent using transparent objects yet
		//the blending is just "no blend", but we do write to the color attachment
		vk::PipelineColorBlendStateCreateInfo colorBlending = {};
		colorBlending.pNext = nullptr;
		colorBlending.logicOpEnable = VK_FALSE;
		colorBlending.logicOp = vk::LogicOp::eCopy;
		colorBlending.attachmentCount = 1;
		colorBlending.pAttachments = &colorBlendAttachment;

		//build the actual pipeline
		//we now use all of the info structs we have been writing into into this one to create the pipeline
		vk::GraphicsPipelineCreateInfo pipelineInfo = {};
		pipelineInfo.pNext = nullptr;

		pipelineInfo.stageCount = shaderStages->size();

		pipelineInfo.pStages = shaderStages->data();
		pipelineInfo.pVertexInputState = &vertexInputInfo;
		pipelineInfo.pInputAssemblyState = &inputAssembly;
		pipelineInfo.pViewportState = &viewportState;
		pipelineInfo.pRasterizationState = &rasterizer;
		pipelineInfo.pMultisampleState = &multisampling;
		pipelineInfo.pColorBlendState = &colorBlending;
		pipelineInfo.pDepthStencilState = &depthStencil;
		pipelineInfo.layout = pipelineLayout;
		pipelineInfo.renderPass = pass;
		pipelineInfo.subpass = subpassNumber;
		pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
        pipelineInfo.pDynamicState = NULL;

		if (dynamicStates != nullptr)
			pipelineInfo.pDynamicState = dynamicStates->data();

		//its easy to error out on create graphics pipeline, so we handle it a bit better than the common VK_CHECK case

		vk::Pipeline newPipeline;
		newPipeline = _factory->buildGraphicsPipeline(pipelineInfo);
		return newPipeline;
	}
}