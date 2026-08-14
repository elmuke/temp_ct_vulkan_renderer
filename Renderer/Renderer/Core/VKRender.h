//
// Created by Enrique on 26/06/2021.
//

#ifndef VULKAN_RENDERER_VKRENDER_H
#define VULKAN_RENDERER_VKRENDER_H
#include <vulkan/vulkan.hpp>
#include <Core/Globals.h>
#include <Def/AXES_HAND.h>
#include <Model/VKModel.h>
#include "SwapChain.h"
#include "FrameData.h"
#include <Def/BufferType.h>
#include <Def/UploadContext.h>
#include <Factory/VKFactory.h>
#include <vector>
#include <memory>
#include <Renderer/Filters/Pipeline.h>
#include <Renderer/Passes/IRenderPass.h>
#include <Renderer/Core/DescriptorPoolManager.h>
#include <Def/DESCRIPTOR_SETTINGS.h>

using namespace std;
namespace scraphat::render::vulkan
{

    class VKRender
    {
    public:
        VKRender(const shared_ptr<Globals>& globals);

        void initTextureLibrary();

        //put render color
        void setBackgroundColor(float r, float g, float b, float a);
        void setBackgroundColor(glm::vec4 color);

        //get render color
        glm::vec4 getBackgroundColor();

        // Initializes the VK Device and rendering structures
        // UINT width: Width of the rendering surface
        // UINT height: Height of the rendering surface
        void init(unsigned int width, unsigned int height);

        unsigned int getHeight() const;

        unsigned int getWidth() const;

        shared_ptr<SwapChain> getSwapChain();

        vk::Framebuffer getCurrentSwapchainFB();
        int getCurrentSwapchainIndex();
        vk::Image getCurrentSwapchainImage();
        vk::ImageView getCurrentSwapchainImageView();


        //return the current frame to use data of it frame..
        int getCurrentFramePosition() const;

        //return the current frame to use data of it frame..
        shared_ptr<FrameData> getCurrentFrame();

        shared_ptr<FrameData> getFrameData(int idx);

        /*
         * Will:
         * - Clear the render target..
         * - Prepare the command buffer to start recording commands
        */
        void beginFrame();

        /*
         * Will:
         * - Close the command buffer to stop command recording
         * - Submit the command buffer to start executing
         * - Present the render to the window (this step will not be required in case of no window show)
         * */
        void endFrame();

	    /*
		-(*OPTIONAL) will update the active filter (if needed)
		-(*OPTIONAL) will update the pixel and vertex shader (depending of filter configuration)
		-(*OPTIONAL) will update samplers and texturesIdx (depending of filter configuration)
		- will update the layout
		- will init vertex and index buffers
		*/
	    void draw(const shared_ptr<VKModel>& model);

        void setTextureLibrary(shared_ptr<vector<vk::ImageView>> textures);

        shared_ptr<vector<vk::DescriptorSetLayout>> getDescSetsLayout();

        //set the albedo sampler
        void setAlbedoSampler(vk::Sampler albedo);

        //set the normal map sampler
	    void setNMapSampler(vk::Sampler nMap);

	    //register the pass to setup all descriptor sources and anything needed from kernel
	    void registerPass(shared_ptr<IRenderPass> renderPass);

	    //begin the previous registered pass
	    void beginPass();

	    //end the pass
	    void endPass();

	    static int getFrameOverlap();

	    void bindImageBarrier(vk::PipelineStageFlags sourceFlag,
                              vk::PipelineStageFlags dstFlag,
                              vk::DependencyFlagBits dependencyFlags,
                              vk::ImageMemoryBarrier imageBarrier);

        vk::RenderPassCreateInfo getRenderPassCreateInfo();

        ~VKRender();
    private:

        /**************************REFERENCES********************************/

        shared_ptr<Globals> _globals;
        vk::Device _device;
		shared_ptr<vector<vk::ImageView>> _textureLibrary;
        shared_ptr<SwapChain> _swapChain;
        vk::RenderPass _renderPass;
        shared_ptr<IResourceFactory> _factory;
        shared_ptr<DeletorQueue> _vkDeletionQueue;

        //the sets layout to add to each filter's layout
        shared_ptr<vector<vk::DescriptorSetLayout>> _descSetsLayout;

        //the current running Pipeline
		vk::PipelineLayout _runningLayout = {};

		//the pipeline will be used to render the new objects
		shared_ptr<FrameData> _currentFrameData = nullptr;

		//transition layout attribs
        vector<vk::ImageSubresourceRange> _colorImageRange, _depthImageRange;
        vector<vk::ImageMemoryBarrier> _colorSampledBarrierBefore, _depthBarrierBefore;
        vector<vk::ImageMemoryBarrier> _colorSampledBarrierAfter, _depthBarrierAfter;

        void initTransitionLayoutStructs();

        /***************************OWN VARS*********************************/
        shared_ptr<FrameData> _frameData[FRAME_OVERLAP];
        shared_ptr<IRenderPass> _currentPass;

        DescriptorPoolManager _descPoolManager;

        //the texture _image info to create the array of texturesIdx..
		vector<vk::DescriptorImageInfo> _descImageInfo;
		vk::Sampler _albedoSampler;
		vk::Sampler _nMapSampler;

        vk::RenderPassCreateInfo _renderPassCI;

        //buffers
        //vk::DescriptorPool _descriptorPool;
        vk::PhysicalDeviceProperties _gpuProperties;

        //background clear and depth clear
		vk::ClearValue _clearValues[2];
        glm::vec4 _backgroundColor = {1,1,1,1};
		uint32_t _swapChainImageIndex{};

        //width and height of the viewport (now only 1 viewport)
        unsigned int _width = 0, _height = 0;

        int _frameNumber{};

        void createDefaultRenderPass();
        void initFrameBuffers();
        void createCommandBuffers();
        void initSyncStructs();

        void createDescriptors();

        bool _runningCommandBuffer = false;

    };
}

#endif //VULKAN_RENDERER_VKRENDER_H
