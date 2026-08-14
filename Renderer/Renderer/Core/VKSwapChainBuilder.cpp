//
// Created by Enrique on 7/9/2021.
//

#include "VKSwapChainBuilder.h"

#include <utility>
namespace scraphat::render::vulkan
{
VKSwapChainBuilder::VKSwapChainBuilder(shared_ptr<VKCore> vkCore,
                                       shared_ptr<IResourceFactory> factory,
                                       shared_ptr<DeletorQueue> deletor)
    {
        _objectsCore = vkCore;
	    _factory = factory;
        _deletor = deletor;
    }

    void VKSwapChainBuilder::build()
    {
        _swapChain = make_shared<SwapChain>();
        vkb::SwapchainBuilder swapchainBuilder{_objectsCore->vkPhysicalDevice,
                                               _objectsCore->vkDevice,
                                               _objectsCore->window->getSurface()};

/*        VkSurfaceFormatKHR khr;
        khr.format = VkFormat::VK_FORMAT_B8G8R8A8_SRGB;
        khr.colorSpace = VkColorSpaceKHR::VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;*/
        //building the swap chain
        auto windowExtent = _objectsCore->window->getExtent();
        vkb::Swapchain vkbSwapchain = swapchainBuilder
                .use_default_format_selection()
//                .set_desired_format(khr)
                //use vsync present mode
                .set_desired_present_mode(VK_PRESENT_MODE_IMMEDIATE_KHR)
                .set_desired_extent(windowExtent.width, windowExtent.height)
                .add_image_usage_flags(VkImageUsageFlagBits::VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VkImageUsageFlagBits::VK_IMAGE_USAGE_TRANSFER_DST_BIT )
                .build()
                .value();

        //getting the real reserved extent to use it
        _swapChain->vkExtent = vkbSwapchain.extent;

        //store the swapChain
        _swapChain->vkSwapChain = vkbSwapchain.swapchain;

        //store the swapChain _image and _inputA
        auto schImages = vkbSwapchain.get_images().value();
        auto schImageView = vkbSwapchain.get_image_views().value();

        //store the swapChain imageFormat
        _swapChain->vkSwapchainImageFormat = static_cast<vk::Format>(vkbSwapchain.image_format);

        for (int i=0; i< schImages.size(); i++)
        {
            _swapChain->vkSwapchainImageViews.emplace_back(schImageView.at(i));
            _swapChain->vkSwapchainImages.emplace_back(schImages.at(i));
        }

        //delete the swapChain
        _deletor->push(
                make_shared<VKDeviceChildDestroyer<vk::SwapchainKHR>>(_objectsCore->vkDevice,_swapChain->vkSwapChain));

        createDepthTextures();
    }

    void VKSwapChainBuilder::createDepthTextures()
    {
        auto size = _swapChain->vkSwapchainImages.size();
        _swapChain->vkDepthImage.resize(size);
        _swapChain->vkDepthImageView.resize(size);
        //auto windowExtent = _objectsCore->window->getExtent();

        //depth _image size will match the window
        vk::Extent3D depthImageExtent = {
                _swapChain->vkExtent.width,
                _swapChain->vkExtent.height,
                1
        };

        //hardcoding the depth format to 32 bit float
        _swapChain->vkDepthFormat = vk::Format::eD32Sfloat;

        //the depth _image will be a _image with the format we selected and Depth Attachment usage flag
        vk::ImageCreateInfo imageCI = _factory->createImageCI(vk::ImageType::e2D,
                                                              _swapChain->vkDepthFormat,
                                                            vk::ImageUsageFlagBits::eDepthStencilAttachment | vk::ImageUsageFlagBits::eTransferDst,
                                                            depthImageExtent.width, depthImageExtent.height, 1,
                                                            1, 1, _objectsCore->vkAntiAliasing);

        //for the depth _image, we want to allocate it from gpu local memory
        VmaAllocationCreateInfo depthImageAllocationInfo = {};
        depthImageAllocationInfo.usage = VMA_MEMORY_USAGE_GPU_ONLY;
        depthImageAllocationInfo.requiredFlags = VkMemoryPropertyFlags(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        for (int i=0; i<size; ++i)
        {
            VkImageCreateInfo info = imageCI.operator VkImageCreateInfo &();
            VkImage image;
            //allocate and create the _image
            vmaCreateImage(_objectsCore->vmaAllocator,
                           &info,
                           &depthImageAllocationInfo,
                           &image,
                           &_swapChain->vkDepthImage[i].memoryAllocation,
                           nullptr);
            _swapChain->vkDepthImage[i].vkImage = image;

            //add to deletion queues
            _deletor->push(
                    make_shared<VmaImageDestroyer>(_objectsCore->vmaAllocator,
                                                   _swapChain->vkDepthImage[i].vkImage,
                                                   _swapChain->vkDepthImage[i].memoryAllocation));

            //build a _image-view for the depth _image to use for rendering
            _swapChain->vkDepthImageViewCI = _factory->createImageViewCI(_swapChain->vkDepthImage[i].vkImage,
                                                                         _swapChain->vkDepthFormat,
                                                                         vk::ImageAspectFlagBits::eDepth);

            _swapChain->vkDepthImageView[i] = _factory->buildImageView(_swapChain->vkDepthImageViewCI);
        }

    }


    shared_ptr<SwapChain> VKSwapChainBuilder::get()
    {
        return _swapChain;
    }
}