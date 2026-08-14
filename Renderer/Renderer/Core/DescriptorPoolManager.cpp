//
// Created by Enrique on 24/11/2021.
//

#include "DescriptorPoolManager.h"

namespace scraphat::render::vulkan
{
    DescriptorPoolManager::DescriptorPoolManager(vk::Device device)
    {
        _device = device;
        _descPoolSizes.reserve(100);
    }

    void DescriptorPoolManager::init()
    {
        vk::DescriptorPoolCreateInfo poolCI = {};
        poolCI.poolSizeCount = (uint32_t) _descPoolSizes.size();
        poolCI.maxSets = MAX_DESC_SETS;
        poolCI.pPoolSizes = _descPoolSizes.data();

        _descriptorPool = _device.createDescriptorPool(poolCI);
    }

    void DescriptorPoolManager::addDescSize(vk::DescriptorPoolSize size)
    {
        _descPoolSizes.push_back(size);
    }

    vk::DescriptorPool DescriptorPoolManager::getDescPool()
    {
        return _descriptorPool;
    }

    DescriptorPoolManager::~DescriptorPoolManager()
    {
        _device.destroy(_descriptorPool);
    }


}