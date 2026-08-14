//
// Created by Enrique on 18/07/2021.
//

#include "VKSamplerManager.h"
namespace scraphat::render::vulkan
{
    VKSamplerManager::VKSamplerManager(shared_ptr<VKCore> core)
    {
        _deletorQueue = make_shared<DeletorQueue>();
        _factory = make_shared<VKFactory>(core, _deletorQueue, true);
    }

    string VKSamplerManager::toString(vk::SamplerCreateInfo desc)
    {
        return to_string(desc.magFilter)
               + to_string(desc.addressModeU)
               + ","
               + to_string(desc.addressModeV)
               + ","
               + to_string(desc.addressModeW)
               + ","
               + to_string(desc.minLod)
               + ","
               + to_string(desc.maxLod)
               + ","
               + to_string(desc.mipLodBias)
               + ","
               + to_string(desc.maxAnisotropy);
    }

    vk::Sampler VKSamplerManager::buildSampler(vk::SamplerCreateInfo desc)
    {
        vk::Sampler sampler;
        if (!exist(desc))
        {
            sampler = _factory->buildSampler(desc);
            _sampler[toString(desc)] = sampler;
        }
        else
            sampler = _sampler[toString(desc)];

        return sampler;
    }

    vk::Sampler VKSamplerManager::get(vk::SamplerCreateInfo desc)
    {
        string d = toString(desc);
        //does not exists
        if (!exist(desc))
        {
            //build it..
            auto sampler = _factory->buildSampler(desc);
            _sampler[d] = sampler;
        }

        return _sampler[d];
    }

    bool VKSamplerManager::exist(vk::SamplerCreateInfo desc)
    {
        auto toFind = toString(desc);
        auto f = _sampler.find(toFind);
        auto end = _sampler.end();
        return (f != end);
    }

    int VKSamplerManager::count()
    {
        return _sampler.size();
    }

    VKSamplerManager::~VKSamplerManager()
    {
        _deletorQueue->flush();
    }
}