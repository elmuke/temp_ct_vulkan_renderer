//
// Created by Enrique on 7/8/2021.
//

#include "VKRenderBuilder.h"

namespace scraphat::render::vulkan
{
    VKRenderBuilder::VKRenderBuilder(string appName,
                                 shared_ptr<Window> window,
                                 bool useValidationLayers,
                                 string deviceName,
                                 bool debugMessenger,
                                 int vkApiMajor,
                                 int vkApiMinor,
                                 int vkApiPatch)
    {
        _deviceName = deviceName;
        _window = window;
        _appName = appName;
        _useValidationLayers = useValidationLayers;
        _useDefaultDebugMessenger = debugMessenger;
        _vkApiMajor = vkApiMajor;
        _vkApiMinor = _vkApiMinor;
        _vkApiPatch = _vkApiPatch;
    }

    void VKRenderBuilder::setCore(shared_ptr<VKCore> vkObjectCore)
    {
        _vkObjectCore = vkObjectCore;
    }

    shared_ptr<VKCore> VKRenderBuilder::getVulkanCore()
    {
		return _vkObjectCore;
    }

    shared_ptr<Window> VKRenderBuilder::getWindow()
    {
        return _window;
    }

    vk::SampleCountFlagBits VKRenderBuilder::getMaxUsableSampleCount(vk::PhysicalDevice physicalDevice)
    {
//        VkPhysicalDeviceFeatures2 * features;
//        vkGetPhysicalDeviceFeatures2(physicalDevice, features);
        auto physicalDeviceProperties = physicalDevice.getProperties();

        auto counts = physicalDeviceProperties.limits.framebufferColorSampleCounts & physicalDeviceProperties.limits.framebufferDepthSampleCounts;
        if (counts & vk::SampleCountFlagBits::e64) { return vk::SampleCountFlagBits::e64; }
        if (counts & vk::SampleCountFlagBits::e32) { return vk::SampleCountFlagBits::e32; }
        if (counts & vk::SampleCountFlagBits::e16) { return vk::SampleCountFlagBits::e16; }
        if (counts & vk::SampleCountFlagBits::e8) { return vk::SampleCountFlagBits::e8; }
        if (counts & vk::SampleCountFlagBits::e4) { return vk::SampleCountFlagBits::e4; }
        if (counts & vk::SampleCountFlagBits::e2) { return vk::SampleCountFlagBits::e2; }

        return vk::SampleCountFlagBits::e1;
    }

    void VKRenderBuilder::build()
    {
    	if (_vkObjectCore == nullptr)
		    _vkObjectCore = make_shared<VKCore>();

        vkb::InstanceBuilder builder;

        //make the vulkan instance, with basic debug features
        auto inst_ret = builder.set_app_name(_appName.data())
                .request_validation_layers(_useValidationLayers)
                .require_api_version(_vkApiMajor, _vkApiMinor, _vkApiPatch);

        if (_useDefaultDebugMessenger)
            inst_ret.use_default_debug_messenger();

        auto built = inst_ret.build();

        vkb::Instance vkb_inst = built.value();
        _vkObjectCore->vkInstance = vkb_inst;
        _window->createSurface(_vkObjectCore->vkInstance.instance);

        //use vkbootstrap to select a gpu.
        //We want a gpu that can write to the SDL surface and supports vulkan 1.2
        vkb::PhysicalDeviceSelector selector{vkb_inst};

//        auto maybe_device = selector.select();
        selector.set_minimum_version(_vkApiMajor, _vkApiMinor)
                .set_surface(_window->getSurface());

        // TODO: use dynamic query
        auto selectedDevice = selector.set_name(_deviceName).select();
        if (!selectedDevice && selectedDevice.error() == vkb::PhysicalDeviceError::no_suitable_device) {
            std::cerr << "No suitable device found for Vulkan" << std::endl;
            exit(-1);
        }

        vkb::PhysicalDevice physicalDevice = selectedDevice.value();

        //create the final vulkan device
        vkb::DeviceBuilder deviceBuilder{physicalDevice};

        vkb::Device vkbDevice = deviceBuilder.build().value();

        // Get the VkDevice handle used in the rest of a vulkan application
        _vkObjectCore->vkDevice = vkbDevice.device;

        _vkObjectCore->vkPhysicalDevice = physicalDevice.physical_device;
        _vkObjectCore->window = _window;

        // use vkbootstrap to get a Graphics queue
        _vkObjectCore->vkGraphicsQueue = vkbDevice.get_queue(vkb::QueueType::graphics).value();
        _vkObjectCore->vkPresentQueue = vkbDevice.get_queue(vkb::QueueType::present).value();

        _vkObjectCore->vkGraphicsQueueFamily = vkbDevice.get_queue_index(vkb::QueueType::graphics).value();

        //won't enqueue destroy of vma allocator because the owner of this object will be VKCore
        VKFactory factory(_vkObjectCore, false);
        _vkObjectCore->vmaAllocator = factory.createVmaAllocator();
        _vkObjectCore->vkAntiAliasing = getMaxUsableSampleCount(_vkObjectCore->vkPhysicalDevice);
    }
}