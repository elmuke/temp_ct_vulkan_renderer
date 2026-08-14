//
// Created by Enrique on 7/9/2021.
//

#ifndef VULKAN_RENDERER_SWAPCHAIN_H
#define VULKAN_RENDERER_SWAPCHAIN_H
#include <Def/AllocatedStructs.h>
namespace scraphat::render::vulkan
{
    class SwapChain
    {
    public:
        vk::Extent2D vkExtent;
        vk::SwapchainKHR vkSwapChain;
        std::vector<vk::Image> vkSwapchainImages;
        std::vector<vk::ImageView> vkSwapchainImageViews;
        vk::Format vkSwapchainImageFormat;

        //depth
        vk::Format vkDepthFormat;
        vk::ImageViewCreateInfo vkDepthImageViewCI;
        vector<vk::ImageView> vkDepthImageView;


        vector<vk::Image> schSampleImages;
        vector<vk::ImageView> schSampleImageView;

        //the _image with memory allocated
        vector<AllocatedImage> vkDepthImage;

        bool frameBufferCreated = false;
        vector<vk::Framebuffer> vkFrameBuffer;
    };
}


#endif //VULKAN_RENDERER_SWAPCHAIN_H
