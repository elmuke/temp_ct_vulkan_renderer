//
// Created by Enrique on 29/11/2021.
//

#ifndef VULKAN_RENDERER_VKDESCRIPTORTRACKER_H
#define VULKAN_RENDERER_VKDESCRIPTORTRACKER_H


#include <Def/DescriptorsConfiguration.h>

namespace scraphat::render::vulkan
{
    /*
     * Class to Track the dynamic buffer configuration
     * By default the main pass will have offsets of index 0..
     * Next of the main pass, each pass will have to request new positions for each buffer...
     * */
    class VKDescriptorTracker
    {
        public:
            VKDescriptorTracker();
            int getNewSlot(int descIdx);
            void copyCurrentState(DescConfig &destBuffer);
            void reset();

        private:
            DescConfig _descConfig;
    };
};



#endif //VULKAN_RENDERER_VKDESCRIPTORTRACKER_H
