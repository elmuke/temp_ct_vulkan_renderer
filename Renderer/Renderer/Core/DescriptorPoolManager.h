//
// Created by Enrique on 24/11/2021.
//

#ifndef VULKAN_RENDERER_DESCRIPTORPOOLMANAGER_H
#define VULKAN_RENDERER_DESCRIPTORPOOLMANAGER_H
#include <Def/DESCRIPTOR_SETTINGS.h>
#include <vulkan/vulkan.hpp>
#include <Core/Globals.h>
#include <memory>

using namespace std;
namespace scraphat::render::vulkan
{
    class DescriptorPoolManager
    {
    public:
        DescriptorPoolManager(vk::Device device);

        void init();

        void addDescSize(vk::DescriptorPoolSize size);

        vk::DescriptorPool getDescPool();

        ~DescriptorPoolManager();

    protected:
        vk::DescriptorPool _descriptorPool;
        vk::Device _device;
        std::vector<vk::DescriptorPoolSize> _descPoolSizes;
    };
}


#endif //VULKAN_RENDERER_DESCRIPTORPOOLMANAGER_H
