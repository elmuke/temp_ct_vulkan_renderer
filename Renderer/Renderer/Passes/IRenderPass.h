//
// Created by Enrique on 05/10/2021.
//

#ifndef VULKAN_RENDERER_IRENDERPASS_H
#define VULKAN_RENDERER_IRENDERPASS_H
#include <Renderer/Filters/Pipeline.h>
#include <Renderer/Filters/FilterOutput.h>
#include <unordered_map>
#include <vector>
#include <Renderer/Core/VKPipelineBuilder.h>
#include <Def/DescriptorsConfiguration.h>
#include <Renderer/Core/DescriptorManager.h>
#include <Vertex/InterpolatedColorVertex.h>
#include "IScreenRenderPass.h"
#include "OffScreenAuxRenderPass.h"
#include "OffScreenMainRenderPass.h"
#include "OnScreenRenderPass.h"
#include "OffScreenDepthRenderPass.h"
#include <Def/SCREEN_RENDER_TYPE.h>
#include <memory>

/*
 * IRenderPass: Interface class for all Render Passes, have nearly all common methods
 *
 * */


using namespace std;

namespace scraphat::render::vulkan
{
    class IRenderPass
    {
    public:
        IRenderPass(shared_ptr<Globals> globals,
                    int bufferingFrames,
                    SCREEN_RENDER_TYPE renderType = SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR);

        void setScreenRenderType(SCREEN_RENDER_TYPE screenRenderType);

        SCREEN_RENDER_TYPE getScreenRenderType();

        // Buffering index to use for rendering (for double, triple buffering)
        void setBufferingIndex(int idx);

        // descriptor manager used for the buffering index
        void setDescriptorManager(int idx, shared_ptr<DescriptorManager> descManager);

        // if there is any attachment in this index
        void setAttachments(int bufferingIdx, vk::ImageView colorAttachment, vk::ImageView depthAttachment);

        //setup the output texture size
        void setOutputSize(int width, int height);

        //getters
        int getWidth() const;
        int getHeight() const;

        //to clear the screen before rendering
        void setClearScreen(bool clearScreen);

        //setup the background color
        void setBackground(glm::vec4 background);

        //setup the input for this buffering index
        void setInput(int bufferingIdx, shared_ptr<FilterOutput> input);

        //to use the input as attachment instead of using it as texture
        void useInputAsAttachment(bool inputAsAttachment);

        //to call all the abstract methods and create all the subpass elements
        virtual void init() = 0;

        //to update all to be updated(buffers, write descriptors and anything..)
        virtual void update() = 0;

        //to init states of buffering index
        virtual void initTextures(int bufferingIdx) = 0;

        //to be called from the VKRender and record Pass commands
        void bind(vk::CommandBuffer commandBuffer);


        void setRenderPassCI(vk::RenderPassCreateInfo createInfo);

        //to each Pass request its own buffer slot..
        void requestBufferSlots();

        //to each pass request its descriptors slots..
        void requestDescriptors();

        //to calculate the Dynamic Framebuffer offsets(from Framebuffer Descriptor set)
        void calculateDynamicFBOffsets();

        //return motor of the render pass (IScreenRenderPass)
        shared_ptr<IScreenRenderPass> getRenderPass();

        //setup camera
        void setCamera(shared_ptr<Camera> camera);

        ~IRenderPass();

    protected:
        shared_ptr<Camera> _camera;
        shared_ptr<IScreenRenderPass> _screenRenderPass = nullptr;
        SCREEN_RENDER_TYPE _screenRenderType;

        //to calculate the dynamicOffsets
        uint32_t _dynamicFBOffsets[FB_BUFFER_SIZE];

        //for each buffer slot used by the render pass
        vector<int> _usedFBSlots;

        //used to create the new descriptor sets (if any)
        vector<int> _createDescSets;

        //to declare the used descriptor sets
        bool _usedDescriptorSets[DESCRIPTOR_SETS_SIZE];

        /********************* REFERENCES *************************************/
        shared_ptr<Globals> _globals;
        vk::Device _device;

        shared_ptr<IResourceFactory> _factory;

        vector< shared_ptr<DescriptorManager> > _descManager;
        /*********************END RENDER PASS INFO FOR BINDING****************/

        bool _clearScreen;
        glm::vec4 _background;

        //image views used as input attachments
        //TO BE FILLED FROM OUTSIDE
        //THE ATTACHMENT IN POSITION 0 WILL ALWAYS BE THE OUTPUT
        int _attachmentIdx = 1;
        vector<vk::ImageView> _colorAttachments;
        vector<vk::ImageView> _depthAttachments;

        bool _setupAttachments = false;
        bool _descriptorsRequested = false;

        //descriptions of each subpass
        vk::SubpassDescription _subpassDesc;


        int _bufferingFrames = 1;
        int _bufferingIdx = 0;

        //will be always in position 0 of attachments
        vk::AttachmentDescription _colorAttachment;
        vk::AttachmentReference _colorAttachRef;

        //will be always in position 1 of attachments
        vk::AttachmentDescription _depthAttachment;
        vk::AttachmentReference _depthAttachRef;
        vk::AttachmentDescription _attachReferences[2];

        //the output height and width of the image..
        int _height, _width;
        bool _dirtyDimensions = false;

        BufferConfiguration _bufferConfigSlots;
        DescConfig _descConfig;
        vk::SampleCountFlagBits _antialiasing;

        void createScreenRenderType();
        shared_ptr<DeletorQueue> _deletorQueue;



    };
}


#endif //VULKAN_RENDERER_IRE