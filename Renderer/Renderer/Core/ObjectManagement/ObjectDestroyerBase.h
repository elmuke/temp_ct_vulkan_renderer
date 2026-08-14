//
// Created by Enrique on 15/02/2022.
//

#ifndef VULKAN_RENDERER_OBJECTDESTROYERBASE_H
#define VULKAN_RENDERER_OBJECTDESTROYERBASE_H

namespace scraphat::render::vulkan
{
    class ObjectDestroyerBase
    {
    public:
        virtual void destroy() = 0;
    };

}
#endif //VULKAN_RENDERER_OBJECTDESTROYERBASE_H
