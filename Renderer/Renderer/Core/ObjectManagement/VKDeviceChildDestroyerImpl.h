//
// Created by Enrique on 15/02/2022.
//

#include "VKDeviceChildDestroyer.h"
namespace scraphat::render::vulkan
{

    template<typename T>
    VKDeviceChildDestroyer<T>::VKDeviceChildDestroyer(vk::Device device, T object):
            VKObjectDestroyerBase(device)
    {
        _object = object;
    }

    template<typename T>
    void VKDeviceChildDestroyer<T>::destroy()
    {
        _device.destroy(_object);
    }

    /********************** No need to call this DXModelFunction() function,*************************/
    /********************** it's just to avoid link error on instantiate templates. *****************/
    /*
    void VKDeletorFunction()
    {
        vk::Device d;
        vk::ImageView i;
        vk::Framebuffer fb;
        vk::PipelineLayout pl;
        vk::Pipeline p;
        vk::RenderPass r;
        vk::Sampler s;
        vk::CommandPool c;
        vk::Fence f;
        vk::Semaphore sf;
        vk::DescriptorSetLayout dsl;
        vk::DescriptorPool dp;
        vk::SwapchainKHR sw;
        vk::CommandBuffer cb;
        vk::ShaderModule sm;
        vk::Image image;
        vk::DescriptorSetLayout dscl;
        VKDeviceChildDestroyer<vk::DescriptorSetLayout>(d, dscl);
        VKDeviceChildDestroyer<vk::Image>(d, image);
        VKDeviceChildDestroyer<vk::ImageView>(d, i);
        VKDeviceChildDestroyer<vk::Framebuffer>(d, fb);
        VKDeviceChildDestroyer<vk::PipelineLayout>(d, pl);
        VKDeviceChildDestroyer<vk::Pipeline>(d, p);
        VKDeviceChildDestroyer<vk::RenderPass>(d, r);
        VKDeviceChildDestroyer<vk::Sampler>(d, s);
        VKDeviceChildDestroyer<vk::CommandPool>(d, c);
        VKDeviceChildDestroyer<vk::Fence>(d, f);
        VKDeviceChildDestroyer<vk::Semaphore>(d, sf);
        VKDeviceChildDestroyer<vk::DescriptorSetLayout>(d, dsl);
        VKDeviceChildDestroyer<vk::DescriptorPool>(d, dp);
        VKDeviceChildDestroyer<vk::SwapchainKHR>(d, sw);
        VKDeviceChildDestroyer<vk::ShaderModule>(d, sm);
    }
    */
}