//
// Created by Enrique on 28/02/2022.
//

#ifndef VULKAN_RENDERER_VKRENDERCORE_H
#define VULKAN_RENDERER_VKRENDERCORE_H

#include <Renderer/Core/VKRender.h>
#include <Renderer/Renderer.h>

namespace scraphat::render::vulkan
{
    class VKRenderCore
    {

    public:
        shared_ptr<VKRender> vkRender;
        shared_ptr<Renderer> vkRenderer;

    };

}
#endif //VULKAN_RENDERER_VKRENDERCORE_H
