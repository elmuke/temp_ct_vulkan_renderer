//
// Created by Enrique on 19/11/2021.
//

#ifndef VULKAN_RENDERER_INTERPOLATEDCOLORPASS_H
#define VULKAN_RENDERER_INTERPOLATEDCOLORPASS_H
#include "IRenderPass.h"

/*
 * InterpolatedColorPass: Pass to render interpolated model, only render a color, without any processing at all
 * Shaders:
 * - PS: InterpolatedColor_PS.frag.spv
 * - VS: InterpolatedColor_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class InterpolatedColorPass: public IRenderPass
    {
    public:
        InterpolatedColorPass(shared_ptr<Globals> globals, int bufferingFrames);

        void init();

        void initTextures(int bufferingIdx);

        void update();
    };
}

#endif //VULKAN_RENDERER_INTERPOLATEDCOLORPASS_H
