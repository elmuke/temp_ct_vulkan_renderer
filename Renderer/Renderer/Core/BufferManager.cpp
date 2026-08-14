//
// Created by Enrique on 30/10/2021.
//

#include "BufferManager.h"

namespace scraphat::render::vulkan
{
    BufferManager::BufferManager(shared_ptr<Globals> globals, uint32_t  maxInstances, uint32_t bufferSizeOf)
    {
        _maxInstances = maxInstances;
        _totalBufferSize =  maxInstances * bufferSizeOf;
        _bufferSizeOf = bufferSizeOf;
        _globals = globals;
        _paddedSize = VKBufferPaddingHelper::padUniformBufferSize(_globals->getCore()->vkPhysicalDevice.getProperties(),
                                                                  bufferSizeOf);
    }

    int BufferManager::next()
    {
        _currentUpdatedSize += _paddedSize;
        ++_idx;
        return _idx;
    }

    void BufferManager::setIdx(int idx)
    {
        _idx = idx;
        _currentUpdatedSize = _paddedSize * idx;
    }

    //calculates the offset of the current index
    uint32_t BufferManager::calcCurrentOffset()
    {
        return _currentUpdatedSize;
    }

    int BufferManager::getIdx()
    {
        return _idx;
    }


    int BufferManager::getFirstIdx()
    {
        return 0;
    }

    int BufferManager::getLastIdx()
    {
        return _maxInstances-1;
    }

    int BufferManager::getTotalInstances()
    {
        return _maxInstances;
    }

    uint32_t BufferManager::getTotalBufferSize()
    {
        return _totalBufferSize;
    }

    uint32_t BufferManager::getBufferSizeOf()
    {
        return _bufferSizeOf;
    }

    uint32_t BufferManager::getUpdatedSize()
    {
        return _currentUpdatedSize;
    }

    uint32_t BufferManager::getPaddedBufferSize()
    {
        return _paddedSize;
    }

    void BufferManager::restart()
    {
        _idx = 0;
        _currentUpdatedSize = 0;
    }

//return if the buffer was completely updated
    bool BufferManager::end()
    {
        return _currentUpdatedSize == _totalBufferSize;
    }
}