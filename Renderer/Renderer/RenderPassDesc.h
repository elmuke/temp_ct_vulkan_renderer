//
// Created by Enrique on 15/12/2021.
//

#ifndef VULKAN_RENDERER_RENDERPASSDESC_H
#define VULKAN_RENDERER_RENDERPASSDESC_H

#include <Renderer/Passes/IRenderPass.h>
#include <string>
/*
 * Auxiliar Class to store the RenderPass description
 * Stores:
 * DRAW_MODEL: DRAW_FLAT, DRAW_HIBRID, DRAW_PBR, DRAW_INTERPOLATION, DRAW_ALL
 * IRenderPass: Pass to use..
 * string name: Name to debug the pass
 * */

using namespace std;
namespace scraphat::render::vulkan
{
    class RenderPassDesc
    {
    public:
        enum DRAW_MODEL
        {
            DRAW_FLAT, DRAW_HYBRID, DRAW_PBR, DRAW_INTERPOLATION, DRAW_ALL
        };

        RenderPassDesc(shared_ptr<IRenderPass> currentPass, DRAW_MODEL modelDrawType, string name)
        {
            pass = currentPass;
            modelToDraw = modelDrawType;
            passName = name;
        }

        shared_ptr<IRenderPass> pass;
        DRAW_MODEL modelToDraw;
        string passName;
    };
}
#endif //VULKAN_RENDERER_RENDERPASSDESC_H
