//
// Created by Enrique on 13/01/2022.
//

#include "IScreenRenderPass.h"

#include <utility>

namespace scraphat::render::vulkan
{
    IScreenRenderPass::IScreenRenderPass(const shared_ptr<Globals>& globals, int bufferingFrames)
    {
        _globals = globals;
        _device = _globals->getCore()->vkDevice;
        _bufferingFrames = bufferingFrames;
        _pipelineFilter = make_shared<Pipeline>(globals);
        _pushConstants = make_shared<vector<vk::PushConstantRange>>();
        _deletorQueue = make_shared<DeletorQueue>();

        _factory = make_shared<VKFactory>(_globals->getCore(), _deletorQueue, true);

        _globalDescSetLayout = make_shared<vector<vk::DescriptorSetLayout>>();
        _globalDescSetLayout->resize(DESCRIPTOR_SETS_SIZE);

        _frameBuffer.resize(bufferingFrames);
        _clearValues.resize(bufferingFrames);
        _rpBeginInfo.resize(bufferingFrames);
        _input.resize(bufferingFrames);
        _output.resize(_bufferingFrames);

        PSNAME = "";

        _rpBeginInfoCreated.resize(bufferingFrames);
        for (int i=0; i<bufferingFrames; ++i)
        {
            _rpBeginInfoCreated[i] = false;
            if (_output[i] == nullptr)
                _output[i] = make_shared<FilterOutput>();
        }
    }

    void IScreenRenderPass::setInput(int bufferingIdx,
                  shared_ptr<FilterOutput> input)
    {
        _input[bufferingIdx] = input;
    }

    void IScreenRenderPass::setInput(shared_ptr<FilterOutput> input)
    {
        _input[_bufferingIdx] = input;
    }

    void IScreenRenderPass::useInputAsAttachment(bool inputAsAttachment)
    {
        _inputAsAttachment = inputAsAttachment;
    }

    shared_ptr<Pipeline> IScreenRenderPass::getPipeline()
    {
        return _pipelineFilter;
    }

    void IScreenRenderPass::setPushConstants(shared_ptr<vector<vk::PushConstantRange>> ranges)
    {
        _pushConstants = ranges;
    }

    void IScreenRenderPass::addPushConstant(vk::PushConstantRange range)
    {
        _pushConstants->push_back(range);
    }

    shared_ptr<FilterOutput> IScreenRenderPass::getOutput()
    {
        return _output[_bufferingIdx];
    }


    void IScreenRenderPass::setOutputImageView(vk::ImageView view)
    {
        _output[_bufferingIdx]->setColorImageView(view);
    }

    void IScreenRenderPass::setOutputImage(vk::Image image)
    {
        _output[_bufferingIdx]->setColorImage(image);
    }

    void IScreenRenderPass::setPS(string ps)
    {
        PSNAME = ps;
    }

    void IScreenRenderPass::setVS(string vs)
    {
        VSNAME = vs;
    }

    void IScreenRenderPass::setDescSetLayout(shared_ptr<vector<vk::DescriptorSetLayout>> layouts)
    {
        _globalDescSetLayout = layouts;
    }

    void IScreenRenderPass::setScreenSize(int width, int height)
    {
        _width = width;
        _height = height;
    }

    int IScreenRenderPass::getWidth() const
    {
        return _width;
    }

    int IScreenRenderPass::getHeight() const
    {
        return _height;
    }

    //populate the _pipeline attribute
    void IScreenRenderPass::createPipeline(vk::SampleCountFlagBits antialiasing)
    {
        if (!_builtPipeline)
        {
            _pipelineFilter->setSetsLayout(_globalDescSetLayout);
            _pipelineFilter->setPS(PSNAME);
            _pipelineFilter->setVS(VSNAME);

            //pipeline params
            if (_pushConstants != nullptr)
                _pipelineFilter->setPushConstants(_pushConstants);
            _pipelineFilter->setScreenDimensions(_width, _height);
            _pipelineFilter->setRasterizer(_rasterizerFrontFace, _rasterizerPolygonMode, _rasterizerCullMode);
            _pipelineFilter->setMultiSample(antialiasing);

            InterpolatedColorVertex vertex;
            _pipelineFilter->setVertexInputAttrDesc(vertex.getAttributeDescription());
            _pipelineFilter->setVertexInputBindingDesc(vertex.getBindingDescription());
            _pipelineFilter->buildPipeline(_renderPass);

            _builtPipeline = true;
        }
    }

    void IScreenRenderPass::createPipeline(shared_ptr<std::vector<vk::VertexInputAttributeDescription>> attributeDesc,
                                            vk::VertexInputBindingDescription bindingDesc,
                                            vk::SampleCountFlagBits antialiasing)
    {
        if (!_builtPipeline)
        {
            _pipelineFilter->setSetsLayout(_globalDescSetLayout);
            _pipelineFilter->setPS(PSNAME);
            _pipelineFilter->setVS(VSNAME);

            //pipeline params
            if (_pushConstants != nullptr)
                _pipelineFilter->setPushConstants(_pushConstants);
            _pipelineFilter->setScreenDimensions(_width, _height);
            _pipelineFilter->setRasterizer(_rasterizerFrontFace, _rasterizerPolygonMode, _rasterizerCullMode);
            _pipelineFilter->setMultiSample(antialiasing);

            _pipelineFilter->setVertexInputAttrDesc(attributeDesc);
            _pipelineFilter->setVertexInputBindingDesc(bindingDesc);
            _pipelineFilter->buildPipeline(_renderPass);

            _builtPipeline = true;
        }
    }

    void IScreenRenderPass::setClearScreen(bool clearScreen)
    {
        _clearScreen = clearScreen;
    }

    void IScreenRenderPass::setBackground(glm::vec4 background)
    {
        _background = background;
    }

    void IScreenRenderPass::createRenderPassBeginInfo()
    {
        if (!_createdRPBeginInfo)
        {
            for (int i = 0; i < _bufferingFrames; ++i) {
                vk::ClearValue colorClearValue;
                std::array<float, 4> back = {_background.x, _background.y, _background.z, _background.w};
                colorClearValue = vk::ClearColorValue(back);

                vk::ClearValue depthClearValue;
                depthClearValue.depthStencil.depth = 1.0f;
                depthClearValue.depthStencil.stencil = 0;

                //setup the clearValue
                _clearValues[i].push_back(colorClearValue);
                _clearValues[i].push_back(depthClearValue);
                _clearValues[i].push_back(colorClearValue);

                //setting up the render pass begin info
                _rpBeginInfo[i].renderPass = _renderPass;
                _rpBeginInfo[i].framebuffer = _frameBuffer[i];
                _rpBeginInfo[i].renderArea.offset.x = 0;
                _rpBeginInfo[i].renderArea.offset.y = 0;
                _rpBeginInfo[i].renderArea.extent.width = _width;
                _rpBeginInfo[i].renderArea.extent.height = _height;
                _rpBeginInfo[i].clearValueCount = _clearValues[i].size();
                _rpBeginInfo[i].pClearValues = _clearValues[i].data();

                //setting up the viewport
                _viewport.width = _width;
                _viewport.height = _height;
                _viewport.minDepth = 0.0f;
                _viewport.maxDepth = 1.0f;
                _viewport.x = 0;
                _viewport.y = 0;

                //setting up the scissors
                _scissor.extent.width = _width;
                _scissor.extent.height = _height;
                _scissor.offset.x = 0;
                _scissor.offset.y = 0;
            }
            _createdRPBeginInfo = true;
        }
    }

    vk::RenderPassBeginInfo IScreenRenderPass::getRenderPassBeginInfo()
    {
        return _rpBeginInfo[_bufferingIdx];
    }

    vk::RenderPass IScreenRenderPass::getVkRenderPass()
    {
        return _renderPass;
    }

    void IScreenRenderPass::setRenderPassCI(vk::RenderPassCreateInfo createInfo)
    {
        _renderPassCI = createInfo;
    }

    vk::RenderPassCreateInfo IScreenRenderPass::getVkRenderPassCI()
    {
        return _renderPassCI;
    }

    vk::RenderPassBeginInfo IScreenRenderPass::getVkRenderPassBeginInfo()
    {
        return _rpBeginInfo[_bufferingIdx];
    }

    vk::Viewport IScreenRenderPass::getVkViewPort()
    {
        return _viewport;
    }

    vk::Rect2D IScreenRenderPass::getVkScissor()
    {
        return _scissor;
    }

    vk::Framebuffer IScreenRenderPass::getVkFrameBuffer()
    {
        return _frameBuffer[_bufferingIdx];
    }

    void IScreenRenderPass::setBufferingIndex(int idx)
    {
        _bufferingIdx = idx;
    }

    vk::PipelineLayout IScreenRenderPass::getVkPipelineLayout()
    {
        return _pipelineFilter->getPipelineLayout();
    }

    void IScreenRenderPass::setFrameBuffer(int bufferingIdx, vk::Framebuffer frameBuffer)
    {
        _frameBuffer[bufferingIdx] = frameBuffer;
    }

    vk::Pipeline IScreenRenderPass::getVkPipeline()
    {
        return _pipelineFilter->getPipeline();
    }

    void IScreenRenderPass::setRasterizer(vk::FrontFace clockwise, vk::PolygonMode fillMode, vk::CullModeFlagBits cullMode)
    {
        _rasterizerFrontFace = clockwise;
        _rasterizerCullMode = cullMode;
        _rasterizerPolygonMode = fillMode;
    }

    void IScreenRenderPass::setSwapChain(shared_ptr<SwapChain> swapChain)
    {
        _swapChain = swapChain;
    }

    void IScreenRenderPass::setSwapChainIndex(int index)
    {
        _swapChainIndex = index;
        _rpBeginInfo[_bufferingIdx].framebuffer = _swapChain->vkFrameBuffer[index];
    }

    void IScreenRenderPass::setSwapChainFrameBuffer(vk::Framebuffer swapChainFB)
    {
        _frameBuffer[_bufferingIdx] = swapChainFB;
    }

    IScreenRenderPass::~IScreenRenderPass()
    {
        _deletorQueue->flush();
    }
}
