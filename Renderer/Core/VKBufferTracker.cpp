//
// Created by Enrique on 31/10/2021.
//

#include "VKBufferTracker.h"
namespace scraphat::render::vulkan
{
    VKBufferTracker::VKBufferTracker()
    {
        //each pass need to request buffers for itself
        for (int i=0; i<FB_BUFFER_SIZE; i++)
            _bufferConfig.frameBufferConfig[i] = 0;

        for (int i=0; i<GLOBAL_BUFFER_SIZE; i++)
            _bufferConfig.globalBufferConfig[i] = 0;
    }

    void VKBufferTracker::reset()
    {
        //each pass need to request buffers for itself
        for (int i=0; i<FB_BUFFER_SIZE; i++)
            _bufferConfig.frameBufferConfig[i] = 0;

        for (int i=0; i<GLOBAL_BUFFER_SIZE; i++)
            _bufferConfig.globalBufferConfig[i] = 0;
    }

    int VKBufferTracker::getNewFBSlot(int bufferIdx)
    {
        return _bufferConfig.frameBufferConfig[bufferIdx]++;
    }

    int VKBufferTracker::getNewGlobalSlot(int bufferIdx)
    {
        return _bufferConfig.globalBufferConfig[bufferIdx]++;
    }

    void VKBufferTracker::copyCurrentState(BufferConfiguration &destBuffer)
    {
        destBuffer = _bufferConfig;
    }

    BufferConfiguration VKBufferTracker::getCurrentState()
    {
        return _bufferConfig;
    }
}