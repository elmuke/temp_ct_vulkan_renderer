//
// Created by Enrique on 27/11/2021.
//

#include "IBufferDescriptorSet.h"
namespace scraphat::render::vulkan
{
    IBufferDescriptorSet::IBufferDescriptorSet(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout):
            IDescriptorSet(globals, descSet, descSetLayout)
    {
        _allocator = globals->getCore()->vmaAllocator;
        _factory = globals->getResources()->getFactory();
    }

    bool IBufferDescriptorSet::isBufferDynamic(int idx)
    {
        return _isBufferDynamic[idx];
    }

    int IBufferDescriptorSet::getFrameDynamicBuffers()
    {
        return _amountDynamicBuffers;
    }

    void IBufferDescriptorSet::setBuffer(int binding, AllocatedBuffer buffer)
    {
        _buffer[binding] = buffer;
        _needUpdate = true;
    }
}