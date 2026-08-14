//
// Created by Enrique on 31/10/2021.
//

#ifndef VULKAN_RENDERER_VKBUFFERTRACKER_H
#define VULKAN_RENDERER_VKBUFFERTRACKER_H
#include <Def/BufferConfiguration.h>

namespace scraphat::render::vulkan
{
    /*
     * Class to Track the dynamic buffer configuration
     * By default the main pass will have offsets of index 0..
     * Next of the main pass, each pass will have to request new positions for each buffer...
     * */
    class VKBufferTracker
    {
    public:
        VKBufferTracker();
        int getNewFBSlot(int bufferIdx);
        int getNewGlobalSlot(int bufferIdx);

        //copy the current BufferConfiguration to the "destBuffer"
        void copyCurrentState(BufferConfiguration &destBuffer);

        BufferConfiguration getCurrentState();
        void reset();

    private:
        BufferConfiguration _bufferConfig;
    };
}


#endif //VULKAN_RENDERER_VKBUFFERTRACKER_H
