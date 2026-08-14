//
// Created by Enrique on 26/07/2021.
//

#ifndef VULKAN_RENDERER_PIPELINE_H
#define VULKAN_RENDERER_PIPELINE_H
#include <vulkan/vulkan.hpp>
#include <glm/glm.hpp>
#include <ResourcesManager/VKShaderManager.h>
#include <Utils/PathHelper.h>
#include <Renderer/Core/VKPipelineBuilder.h>
#include <iostream>
#include <Renderer/Camera.h>

namespace scraphat::render::vulkan
{
	class Pipeline
	{
		public:
			Pipeline(const shared_ptr<Globals>& _globals);

			void setScreenDimensions(int width, int height);
			void setScreenDimensions(vk::Extent2D extent2D);
			int getWidth() const;
			int getHeight() const;

			void setMultiSample(vk::SampleCountFlagBits multiSample = vk::SampleCountFlagBits::e1);

			vk::Pipeline getPipeline();
			vk::PipelineLayout getPipelineLayout();
			void buildPipeline(vk::RenderPass renderPass);

			//setup the ranges of the push constants used to build the pipeline
			void setPushConstants(shared_ptr<vector<vk::PushConstantRange>> ranges);
			void addPushConstant(vk::PushConstantRange range);

			void setVertexInputBindingDesc(vk::VertexInputBindingDescription vertexBindingDesc);
			void setVertexInputAttrDesc(shared_ptr<std::vector<vk::VertexInputAttributeDescription>> vertexAttributeDesc);

			void setRasterizer(vk::FrontFace frontFace = vk::FrontFace::eClockwise,
			                   vk::PolygonMode polygonMode = vk::PolygonMode::eFill,
                              vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eNone);

			void setDynamicStates(shared_ptr<vector<vk::PipelineDynamicStateCreateInfo>> dynamicStates);
			void setDynamicState(vk::PipelineDynamicStateCreateInfo dynamic);

			void setSetsLayout(shared_ptr<vector<vk::DescriptorSetLayout>> setsLayout);

			//will only init boolean variables to letting the DXState and DXRender to know how to use the filter
			//Example:
			//_updateToModelPS = false -> means that the model Pixel Shader will not be used in init method,
			//							 instead will be used own filter Pixel Shader
			void init(vk::RenderPass renderPass);

			void setPS(std::string ps);
			void setVS(std::string vs);

			~Pipeline();

		protected:
			std::string PSNAME;
			std::string VSNAME;

			// Vertex Shader pointer
			vk::ShaderModule _vertexShader = {};

			// Pixel Shader pointer
			vk::ShaderModule _pixelShader = {};
			vk::Extent2D _extent2D;

    		bool _builtPipeline = false;
            bool _dirtyDimensions = false;
            vk::SampleCountFlagBits _multiSample = vk::SampleCountFlagBits::e1;

			shared_ptr<Globals> _globals = nullptr;
			shared_ptr<IResourceFactory> _factory;
			shared_ptr<DeletorQueue> _deletorQueue;

			//setup the ranges of the push constants used to build the pipeline
			shared_ptr<vector<vk::PushConstantRange>> _pushConstants;

			//the vertex description used to build the pipeline
			//this comes with the model..
			vk::VertexInputBindingDescription _vertexBindingDesc;
			shared_ptr<std::vector<vk::VertexInputAttributeDescription>> _vertexAttributeDesc;
			shared_ptr<vector<vk::PipelineDynamicStateCreateInfo>> _dynamicStates;

			vk::FrontFace _rasterizerFrontFace = vk::FrontFace::eClockwise;
			vk::PolygonMode _rasterizerPolygonMode = vk::PolygonMode::eFill;
			vk::CullModeFlagBits _rasterizerCullMode = vk::CullModeFlagBits::eNone;



			vk::Pipeline _pipeline;
			vk::PipelineLayout _pipelineLayout;

			shared_ptr<vector<vk::DescriptorSetLayout>> _descSetsLayout;

	};
}


#endif //VULKAN_RENDERER_PIPELINE_H
