//
// Created by Enrique on 29/11/2021.
//

#include "VKDescriptorTracker.h"
namespace scraphat::render::vulkan
{
    VKDescriptorTracker::VKDescriptorTracker()
    {
        //each pass need to request buffers for itself
        for (int i=0; i<DESCRIPTOR_SETS_SIZE; i++)
            _descConfig.slots[i] = 0;
    }

    int VKDescriptorTracker::getNewSlot(int descIdx)
    {
        return ++_descConfig.slots[descIdx];
    }

    void VKDescriptorTracker::copyCurrentState(DescConfig &descConfig)
    {
        descConfig = _descConfig;
    }

    void VKDescriptorTracker::reset()
    {
        //each pass need to request buffers for itself
        for (int i=0; i<DESCRIPTOR_SETS_SIZE; i++)
            _descConfig.slots[i] = 0;
    }
}