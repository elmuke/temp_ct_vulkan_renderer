//
// Created by Enrique on 7/8/2021.
//

#ifndef VULKAN_RENDERER_VKRENDERBUILDER_H
#define VULKAN_RENDERER_VKRENDERBUILDER_H
#include <MainWindow/Window.h>
#include <vulkan/vulkan.hpp>
#include <vk_mem_alloc.h>
#include <VK-bootstrap/VkBootstrap.h>
#include <Core/Globals.h>
#include <Factory/VKFactory.h>
#include <Core/VKBufferTracker.h>

using namespace std;

namespace scraphat::render::vulkan
{
    class VKRenderBuilder
    {
    public:
        VKRenderBuilder(string appName,
                      shared_ptr<Window> window,
                      bool useValidationLayers,
                      string deviceName,
                      bool debugMessenger = true,
                      int vkApiMajor = 1,
                      int vkApiMinor = 1,
                      int vkApiPatch = 0);

        vk::SampleCountFlagBits getMaxUsableSampleCount(vk::PhysicalDevice physicalDevice);

        void setCore(shared_ptr<VKCore> vkObjectCore);

	    shared_ptr<VKCore> getVulkanCore();

	    shared_ptr<Window> getWindow();

        void build();
    private:
        //to build the instance
        string _appName;
        bool _useValidationLayers;
        bool _useDefaultDebugMessenger = true;
        int _vkApiMajor = 1;
        int _vkApiMinor = 1;
        int _vkApiPatch = 0;
        string _deviceName;

        shared_ptr<VKCore> _vkObjectCore = nullptr;
        shared_ptr<Window> _window;
    };
}


#endif //VULKAN_RENDERER_VKRENDERBUILDER_H
