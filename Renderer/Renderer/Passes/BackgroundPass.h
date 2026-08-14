//
// Created by Enrique on 08/05/2024.
//

#ifndef VULKAN_RENDERER_BACKGROUNDPASS_H
#define VULKAN_RENDERER_BACKGROUNDPASS_H


#include <Renderer/Passes/OnScreenRenderPass.h>
#include <Renderer/Light.h>
#include <Renderer/Core/SwapChain.h>
#include <Def/BufferType.h>
#include <Utils/VKBufferPaddingHelper.h>
#include <Def/SM_SAMPLING_TYPE.h>
#include <Vertex/BackgroundVertex.h>

/*
 * SkyBoxPass: SkyBox rendering
 * Input:
 * - World matrix -> Unused right now
 * - SkyBox textures
 * Shaders:
 * - PS: SkyBox_PS.frag.spv
 * - VS: SkyBox_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class BackgroundPass : public IRenderPass
    {
    public:
        BackgroundPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType);

        void setTextures(shared_ptr<vector<vk::ImageView>> backgroundTextures, vk::Sampler backgroundSampler);

        void update();

        void init();

        void initTextures(int bufferingIdx);

        void changeBackground();

    protected:

        int _samplingSize;
        /******************* START OWN ATTRIBUTES *********************/
        AllocatedImage _backgroundAllocatedImage;
        vk::Sampler _sampler;

        shared_ptr<vector<vk::ImageView>> _textures;
        int _imageSize = 0;
        int _imageIdx = 0;
        /******************* END OWN ATTRIBUTES ***********************/


    };
}


#endif //VULKAN_RENDERER_BACKGROUNDPASS_H
