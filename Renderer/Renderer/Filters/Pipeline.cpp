//
// Created by Enrique on 26/07/2021.
//

#include "Pipeline.h"

#include <utility>
namespace scraphat::render::vulkan
{
    Pipeline::Pipeline(const shared_ptr<Globals>& globals)
    {
        _extent2D.width = 0;
        _extent2D.height = 0;
        _globals = globals;
        _deletorQueue = make_shared<DeletorQueue>();

        _factory = make_shared<VKFactory>(globals->getCore(), _deletorQueue, true);
        _pushConstants = make_shared<vector<vk::PushConstantRange>>();
        _dynamicStates = make_shared<vector<vk::PipelineDynamicStateCreateInfo>>();
    }

    void Pipeline::setScreenDimensions(int width, int height)
    {
        if (_extent2D.width != width || _extent2D.height != height)
        {
            _extent2D.width = width;
            _extent2D.height = height;
            _dirtyDimensions = true;
        }
    }

    void Pipeline::setScreenDimensions(vk::Extent2D extent2D)
    {
        if (_extent2D.width != extent2D.width || _extent2D.height != extent2D.height)
        {
            _extent2D = extent2D;
            _dirtyDimensions = true;
        }
    }

    int Pipeline::getWidth() const
    {
        return _extent2D.width;
    }

    int Pipeline::getHeight() const
    {
        return _extent2D.height;
    }

    void Pipeline::setMultiSample(vk::SampleCountFlagBits multiSample)
    {
        _multiSample = multiSample;
    }

    vk::Pipeline Pipeline::getPipeline()
    {
        return _pipeline;
    }

    vk::PipelineLayout Pipeline::getPipelineLayout()
    {
        return _pipelineLayout;
    }

    void Pipeline::buildPipeline(vk::RenderPass renderPass)
    {
        if (!_builtPipeline)
        {
            //getting the pixel and vertex shaders..
            auto shaderMan = _globals->getResources()->getShaderManager();
            string vsAbsPath = PathHelper::getAbsolute(_globals->getShadersPath()) + VSNAME;

            //TODO: improve this when Compute shader will be used
            shared_ptr<std::vector<vk::PipelineShaderStageCreateInfo>> shaderStages = make_shared<std::vector<vk::PipelineShaderStageCreateInfo>>();
            shaderStages->reserve(2);

            if (shaderMan->exist(SHADER_TYPE::VERTEX_SHADER, vsAbsPath))
                _vertexShader = shaderMan->get(SHADER_TYPE::VERTEX_SHADER, vsAbsPath);
            else
                _vertexShader = shaderMan->buildShaderModule(vsAbsPath, SHADER_TYPE::VERTEX_SHADER);

            shaderStages->push_back(
                    _factory->createPipelineShaderStageCI(_vertexShader, vk::ShaderStageFlagBits::eVertex));

            if (!PSNAME.empty())
            {
                string psAbsPath = PathHelper::getAbsolute(_globals->getShadersPath()) + PSNAME;
                if (shaderMan->exist(SHADER_TYPE::PIXEL_SHADER, psAbsPath))
                    _pixelShader = shaderMan->get(SHADER_TYPE::PIXEL_SHADER, psAbsPath);
                else
                    _pixelShader = shaderMan->buildShaderModule(psAbsPath, SHADER_TYPE::PIXEL_SHADER);

                shaderStages->push_back(
                        _factory->createPipelineShaderStageCI(_pixelShader, vk::ShaderStageFlagBits::eFragment));
            }

            vk::PipelineVertexInputStateCreateInfo vertexInputInfo = {};
            //setting up the binding description
            vertexInputInfo.vertexBindingDescriptionCount = 1;
            vertexInputInfo.pVertexBindingDescriptions = &_vertexBindingDesc;
            //setting up the vertex attribute descriptions
            vertexInputInfo.vertexAttributeDescriptionCount = _vertexAttributeDesc->size();
            vertexInputInfo.pVertexAttributeDescriptions = _vertexAttributeDesc->data();

            _pipelineLayout = _factory->buildPipelineLayout(
                    _pushConstants->size(),
                    _pushConstants->data(),
                    _descSetsLayout);

            vk::Viewport viewPort = _factory->createViewPort(_extent2D);

            VKPipelineBuilder builder(_factory);
            //default blend attachment
            builder.colorBlendAttachment = _factory->createAlphaBlendingColorBlendAttachState();
            builder.depthStencil = _factory->createDepthStencilCI();
            builder.inputAssembly = _factory->createInputAssemblyCI();
            builder.multisampling = _factory->createMultisampleStateCI(_multiSample);
            builder.pipelineLayout = _pipelineLayout;
            builder.scissor = _factory->createScissor(_extent2D);
            builder.shaderStages = shaderStages;
            builder.vertexInputInfo = vertexInputInfo;
            builder.viewport = viewPort;
            builder.rasterizer = _factory->createRasterizerStateCI(_rasterizerPolygonMode, _rasterizerCullMode,
                                                                   _rasterizerFrontFace);
            if (_dynamicStates->empty())
                builder.dynamicStates = _dynamicStates;

            //build the pipeline
            _pipeline = builder.buildPipeline(renderPass);
            _builtPipeline = true;
        }
    }

    void Pipeline::setPushConstants(shared_ptr<vector<vk::PushConstantRange>> ranges)
    {
        _pushConstants = ranges;
    }

    void Pipeline::addPushConstant(vk::PushConstantRange range)
    {
        _pushConstants->push_back(range);
    }

    void Pipeline::setVertexInputBindingDesc(vk::VertexInputBindingDescription vertexBindingDesc)
    {
        _vertexBindingDesc = vertexBindingDesc;
    }

    void
    Pipeline::setVertexInputAttrDesc(shared_ptr<std::vector<vk::VertexInputAttributeDescription>> vertexAttributeDesc)
    {
        _vertexAttributeDesc = vertexAttributeDesc;
    }

    void Pipeline::setRasterizer(vk::FrontFace frontFace,
                                vk::PolygonMode polygonMode,
                                vk::CullModeFlagBits cullMode)
    {
        _rasterizerFrontFace = frontFace;
        _rasterizerPolygonMode = polygonMode;
        _rasterizerCullMode = cullMode;
    }

    void Pipeline::setDynamicStates(shared_ptr<vector<vk::PipelineDynamicStateCreateInfo>> dynamicStates)
    {
        _dynamicStates = dynamicStates;
    }

    void Pipeline::setSetsLayout(shared_ptr<vector<vk::DescriptorSetLayout>> setsLayout)
    {
        _descSetsLayout = setsLayout;
    }

    void Pipeline::setDynamicState(vk::PipelineDynamicStateCreateInfo dynamic)
    {
        _dynamicStates->push_back(dynamic);
    }

    void Pipeline::init(vk::RenderPass renderPass)
    {
        if (!_builtPipeline)
            buildPipeline(renderPass);
    }

    void Pipeline::setPS(std::string ps)
    {
        PSNAME = ps;
    }

    void Pipeline::setVS(std::string vs)
    {
        VSNAME = vs;
    }

    Pipeline::~Pipeline()
    {
        _deletorQueue->flush();
    }
}