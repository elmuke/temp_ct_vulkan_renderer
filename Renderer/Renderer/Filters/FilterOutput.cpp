//
// Created by Enrique on 05/10/2021.
//

#include "FilterOutput.h"
namespace scraphat::render::vulkan
{

    FilterOutput::FilterOutput()
    {}

    FilterOutput::FilterOutput(vk::Image externalImage, vk::ImageView externalImageView)
    {
        _imageSet = true;
        _image = externalImage;
        _imageViewSet = true;
        _imageView = externalImageView;
    }

    FilterOutput::FilterOutput(const FilterOutput &copy)
    {
        _image = copy._image;
        _imageView = copy._imageView;
        _imageViewSet = copy._imageViewSet;
        _depthImageView = copy._depthImageView;
        _depthImage = copy._depthImage;
        _frameBuffer = copy._frameBuffer;
        _framebufferCI = copy._framebufferCI;
    }

    void FilterOutput::copy(shared_ptr<FilterOutput> copy)
    {
        _image = copy->_image;
        _imageView = copy->_imageView;
        _imageViewSet = copy->_imageViewSet;
        _depthImageView = copy->_depthImageView;
        _depthImage = copy->_depthImage;
        _frameBuffer = copy->_frameBuffer;
        _framebufferCI = copy->_framebufferCI;
    }

    bool FilterOutput::isImageSet() { return _imageSet; }
    bool FilterOutput::isImageViewSet() { return _imageViewSet; }

    vk::Image FilterOutput::getColorImage() { return _image; }

    void FilterOutput::setColorImage(vk::Image image)
    {
        _image = image;
        _imageSet = true;
    }

    vk::ImageView FilterOutput::getColorImageView() { return _imageView; }

    void FilterOutput::setColorImageView(vk::ImageView imageView)
    {
        _imageView = imageView;
        _imageViewSet = true;
    }

    vk::Image FilterOutput::getDepthImage() { return _depthImage; }
    void FilterOutput::setDepthImage(vk::Image image) { _depthImage = image; }
    vk::ImageView FilterOutput::getDepthImageView() { return _depthImageView; }
    void FilterOutput::setDepthImageView(vk::ImageView imageView) { _depthImageView = imageView; }

    vk::Framebuffer FilterOutput::getFrameBuffer() { return _frameBuffer; }
    void FilterOutput::setFramebuffer(vk::Framebuffer fb) { _frameBuffer = fb;}

    vk::FramebufferCreateInfo FilterOutput::getFramebufferCI() { return _framebufferCI; }
    void FilterOutput::setFramebufferCreateInfo(vk::FramebufferCreateInfo fbCI) { _framebufferCI = fbCI; }

}