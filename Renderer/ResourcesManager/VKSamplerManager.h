//
// Created by Enrique on 18/07/2021.
//

#ifndef VULKAN_RENDERER_VKSAMPLERMANAGER_H
#define VULKAN_RENDERER_VKSAMPLERMANAGER_H
#include <Factory/VKFactory.h>
#include <memory>
#include <string>
#include <vulkan/vulkan.hpp>
/**
 * VKSamplerManager: Sampler Manager for Vulkan passes
 * */
using namespace std;
namespace scraphat::render::vulkan
{
    class VKSamplerManager
    {
    public:
        VKSamplerManager(shared_ptr<VKCore> core);

        vk::Sampler buildSampler(vk::SamplerCreateInfo desc);

        vk::Sampler get(vk::SamplerCreateInfo desc);

        bool exist(vk::SamplerCreateInfo desc);

        int count();

        ~VKSamplerManager();

    private:
        unordered_map<string, vk::Sampler> _sampler;
        string toString(vk::SamplerCreateInfo desc);
        shared_ptr<IResourceFactory> _factory;
        shared_ptr<DeletorQueue> _deletorQueue;
    };
}


#endif //VULKAN_RENDERER_VKSAMPLERMANAGER_H
