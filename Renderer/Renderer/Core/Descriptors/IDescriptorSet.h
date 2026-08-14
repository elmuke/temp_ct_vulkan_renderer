//
// Created by Enrique on 28/11/2021.
//

#ifndef VULKAN_RENDERER_IDESCRIPTORSET_H
#define VULKAN_RENDERER_IDESCRIPTORSET_H
#include <vulkan/vulkan.hpp>
#include <memory>
#include <Core/Globals.h>
using namespace std;
namespace scraphat::render::vulkan
{
    class IDescriptorSet
    {
    public:
        IDescriptorSet(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout)
        {
            _globals = globals;
            _factory = globals->getResources()->getFactory();
            _descriptorSet = descSet;
            _descriptorSetLayout = descSetLayout;
        }

        void setBinding(int binding)
        {
            _binding = binding;
        }

        int getBinding()
        {
            return _binding;
        }

        vk::DescriptorSet getDescSet()
        {
            return _descriptorSet;
        }

        bool needUpdate()
        {
            return _needUpdate;
        }

        virtual void update() = 0;
    protected:
        shared_ptr<Globals> _globals;
        shared_ptr<IResourceFactory> _factory;

        vk::DescriptorSet _descriptorSet;
        vk::DescriptorSetLayout _descriptorSetLayout;

        int _binding;

        //inherit classes need to put this flag true whenever the descriptor set needs to be updated
        bool _needUpdate = false;
    };
}
#endif //VULKAN_RENDERER_IDESCRIPTORSET_H
