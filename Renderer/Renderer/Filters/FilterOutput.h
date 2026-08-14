//
// Created by Enrique on 05/10/2021.
//

#ifndef VULKAN_RENDERER_FILTEROUTPUT_H
#define VULKAN_RENDERER_FILTEROUTPUT_H
#include <vulkan/vulkan.hpp>
#include <memory>

using namespace std;
namespace scraphat::render::vulkan
{

    class FilterOutput
    {
    public:
        FilterOutput();
        FilterOutput(vk::Image externalImage, vk::ImageView externalImageView);
        FilterOutput(const FilterOutput &copy);

        void copy(shared_ptr<FilterOutput> output);

        bool isImageSet();

        bool isImageViewSet();

        vk::Image getColorImage();
        void setColorImage(vk::Image image);
        vk::ImageView getColorImageView();
        void setColorImageView(vk::ImageView imageView);

        vk::Image getDepthImage();
        void setDepthImage(vk::Image image);
        vk::ImageView getDepthImageView();
        void setDepthImageView(vk::ImageView imageView);

        vk::Framebuffer getFrameBuffer();

        void setFramebuffer(vk::Framebuffer fb);

        vk::FramebufferCreateInfo getFramebufferCI();

        void setFramebufferCreateInfo(vk::FramebufferCreateInfo fbCI);

    private:
        bool _imageSet = false;
        vk::Image _image = {};
        vk::Image _depthImage = {};

        bool _imageViewSet = false;
        vk::ImageView _imageView = {};
        vk::ImageView _depthImageView = {};
        vk::Framebuffer _frameBuffer = {};
        vk::FramebufferCreateInfo _framebufferCI = {};

    };
}


#endif //VULKAN_RENDERER_FILTEROUTPUT_H
