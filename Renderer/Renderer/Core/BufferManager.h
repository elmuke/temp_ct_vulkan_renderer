//
// Created by Enrique on 30/10/2021.
//

#ifndef VULKAN_RENDERER_BUFFERMANAGER_H
#define VULKAN_RENDERER_BUFFERMANAGER_H


#include <cstdint>
#include <Core/Globals.h>
#include <Utils/VKBufferPaddingHelper.h>

namespace scraphat::render::vulkan
{
    /*
     * To manage the buffer size
     * Will do all pointer arithmetic to use consistent buffer for each descriptor
     * */
    class BufferManager
    {
    public:
        BufferManager(shared_ptr<Globals> globals, uint32_t maxInstances, uint32_t bufferSizeOf);

        //next into the buffer and return current index
        int next();

        //calculates the offset of the current index
        uint32_t calcCurrentOffset();

        void setIdx(int idx);

        int getIdx();

        int getFirstIdx();

        int getLastIdx();

        int getTotalInstances();

        uint32_t getTotalBufferSize();

        uint32_t getBufferSizeOf();

        uint32_t getUpdatedSize();

        uint32_t getPaddedBufferSize();

        void restart();

        //return if the buffer was completely updated
        bool end();

    protected:
        int _idx = 0;
        uint32_t _maxInstances = 0;
        uint32_t _totalBufferSize = 0;
        uint32_t _bufferSizeOf = 0;
        uint32_t _currentUpdatedSize = 0;
        uint32_t _paddedSize = 0;

        shared_ptr<Globals> _globals;
    };
}


#endif //VULKAN_RENDERER_BUFFERMANAGER_H
