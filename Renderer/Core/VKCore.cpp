//
// Created by Enrique on 7/8/2021.
//

#include "VKCore.h"
namespace scraphat::render::vulkan
{
    VKCore::VKCore()
    {
        vkDeletionQueue = make_shared<DeletorQueue>();
        bufferTracker = make_shared<VKBufferTracker>();
        descriptorTracker = make_shared<VKDescriptorTracker>();
    }

    VKCore::~VKCore()
    {
        vkDeletionQueue->flush();
        if (window != nullptr)
            window->destroy();
        if (vmaAllocator != NULL)
            vmaDestroyAllocator(vmaAllocator);
        if (vkDevice)
            vkDevice.destroy();
        if (vkInstance)
            vkb::destroy_instance(vkInstance);
    }
}