//
// Created by Enrique on 13/01/2022.
//

#ifndef VULKAN_RENDERER_ISCREENRENDERPASS_H
#define VULKAN_RENDERER_ISCREENRENDERPASS_H
#include <memory>
#include <Core/Globals.h>
#include <string>
#include <Renderer/Filters/FilterOutput.h>
#include <Renderer/Core/SwapChain.h>
#include <Renderer/Filters/Pipeline.h>
#include <Vertex/InterpolatedColorVertex.h>
#include <Renderer/Core/ObjectManagement/VKDeviceChildDestroyer.h>
#include <Renderer/Core/ObjectManagement/VmaImageDestroyer.h>
#include <Factory/VKFactory.h>
/**
 * IScreenRenderPass: Interface for all ScreenRenderPass: the way to render
 * (OnScreen, OffScreen Auxiliar, OffScreen Main, OffScreen Depth)
 * */

using namespace std;
namespace scraphat::render::vulkan
{
    class IScreenRenderPass
    {
    public:
        IScreenRenderPass(const shared_ptr<Globals>& globals, int bufferingFrames);

        shared_ptr<Pipeline> getPipeline();

        vk::RenderPass getVkRenderPass();
        vk::RenderPassCreateInfo getVkRenderPassCI();
        vk::RenderPassBeginInfo getVkRenderPassBeginInfo();
        vk::Pipeline getVkPipeline();

        vk::Viewport getVkViewPort();
        vk::Rect2D getVkScissor();
        vk::Framebuffer getVkFrameBuffer();
        vk::PipelineLayout getVkPipelineLayout();

        void setScreenSize(int width, int height);
        int getWidth() const;
        int getHeight() const;

        void setBufferingIndex(int idx);

        void setBackground(glm::vec4 background);
        void setClearScreen(bool clearScreen);

        //to use existing _image view to render to
        void setOutputImageView(vk::ImageView view);

        //to use existing _image to render to
        void setOutputImage(vk::Image image);

        shared_ptr<FilterOutput> getOutput();

        void setDescSetLayout(shared_ptr<vector<vk::DescriptorSetLayout>> layouts);

        //setup the ranges of the push constants used to build the pipeline
        void setPushConstants(shared_ptr<vector<vk::PushConstantRange>> ranges);
        void addPushConstant(vk::PushConstantRange range);

        void setPS(string ps);
        void setVS(string vs);

        void setFrameBuffer(int bufferingIdx, vk::Framebuffer frameBuffer);

        void setRasterizer(vk::FrontFace clockwise = vk::FrontFace::eClockwise,
                           vk::PolygonMode fillMode = vk::PolygonMode::eFill,
                           vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eNone);


        //populate the _pipeline attribute
        //Will use by default InterpolatedColorVertex to get
        //VertexInputAttributeDescription and VertexInputBindingDescription
        void createPipeline(vk::SampleCountFlagBits antialiasing = vk::SampleCountFlagBits::e1);

        //populate the _pipeline attribute
        //intended for pipelines with its own VertexInputAttributes
        void createPipeline(shared_ptr<std::vector<vk::VertexInputAttributeDescription>> attributeDesc,
                            vk::VertexInputBindingDescription bindingDesc,
                            vk::SampleCountFlagBits antialiasing = vk::SampleCountFlagBits::e1);

        //populate the _rpBeginInfo and _clearValues
        //also populate _viewport and _scissor
        void createRenderPassBeginInfo();

        void setRenderPassCI(vk::RenderPassCreateInfo createInfo);

        vk::RenderPassBeginInfo getRenderPassBeginInfo();

        /*This method will replace any other method to work with input..
        - bufferingIdx -> the framebuffer index
        - input -> color input of previous pass

        - useAsAttachment: when use the input as attachment
         If it is false the will create every buffer and image and will use 'input' as texture in a descriptor set

        - depth: if 'useAsAttachment' is 'true', if depth is null will create own depth texture
         and will discard any depth information of previous pass, else will use this param as depth texture

        - frameBuffer: if 'useAsAttachment' is 'true', if 'frameBuffer' is null will create own frameBuffer,
         else will create a new one
         */
        void setInput(int bufferingIdx,
                      shared_ptr<FilterOutput> input);

        void setInput(shared_ptr<FilterOutput> output);
        void useInputAsAttachment(bool inputAsAttachment);

        void setSwapChain(shared_ptr<SwapChain> swapChain);
        void setSwapChainIndex(int index);
        void setSwapChainFrameBuffer(vk::Framebuffer swapChainFB);

        //each need to create the subpass desc:
        //Attachments references
        //create the subpass desc: _subpassDesc
        virtual void createRenderPass() = 0;

        //create the framebuffer with its attachments: fill _frameBuffer
        virtual void createFrameBuffer() = 0;

        ~IScreenRenderPass();

    protected:
        shared_ptr<Globals> _globals;
        int _bufferingFrames;
        int _bufferingIdx;

        //the pipeline to execute with the subpass
        bool _builtPipeline = false;
        bool _createdRenderPass = false;
        bool _createdFrameBuffer = false;
        bool _createdRPBeginInfo = false;

        bool _clearScreen;
        glm::vec4 _background;
        int _width, _height;

        /********************* REFERENCES *************************************/
        //descriptor sets layouts
        shared_ptr<vector<vk::DescriptorSetLayout>> _globalDescSetLayout;

        vk::Device _device;

        shared_ptr<IResourceFactory> _factory;
        /*********************BEGIN RENDER PASS INFO FOR BINDING****************/
        //the render pass
        vk::RenderPass _renderPass;

        vk::RenderPassCreateInfo _renderPassCI;
        //render pass begin info for each buffering index
        vector<vk::RenderPassBeginInfo> _rpBeginInfo;

        vector<bool> _rpBeginInfoCreated;

        shared_ptr<Pipeline> _pipelineFilter = nullptr;

        //framebuffer to render to
        vector<vk::Framebuffer> _frameBuffer;

        //viewport and scissor will be the same for all the frames..
        vk::Viewport _viewport;

        vk::Rect2D _scissor;

        //clear values for each frame..
        vector< vector<vk::ClearValue> > _clearValues;
        vk::FrontFace _rasterizerFrontFace = vk::FrontFace::eClockwise;
        vk::PolygonMode _rasterizerPolygonMode = vk::PolygonMode::eFill;

        vk::CullModeFlagBits _rasterizerCullMode = vk::CullModeFlagBits::eNone;
        /**************************** PIPELINE *******************************/
        std::string PSNAME = "";

        std::string VSNAME = "";

        //setup the ranges of the push constants used to build the pipeline
        shared_ptr<vector<vk::PushConstantRange>> _pushConstants = nullptr;

        //filter output
        vector<shared_ptr<FilterOutput>> _output;

        bool _inputAsAttachment = false;
        vector<shared_ptr<FilterOutput>> _input;

        shared_ptr<SwapChain> _swapChain;
        int _swapChainIndex = 0;

        shared_ptr<DeletorQueue> _deletorQueue;

    };
}
#endif //VULKAN_RENDERER_ISCREENRENDERPASS_H
