//
// Created by Enrique on 08/04/2022.
//

#ifndef VULKAN_RENDERER_SKYBOXPASS_H
#define VULKAN_RENDERER_SKYBOXPASS_H

#include <Renderer/Passes/OnScreenRenderPass.h>
#include <Renderer/Light.h>
#include <Renderer/Core/SwapChain.h>
#include <Def/BufferType.h>
#include <Utils/VKBufferPaddingHelper.h>
#include <Def/SM_SAMPLING_TYPE.h>
#include <Vertex/InterpolatedColorVertex.h>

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
    class SkyBoxPass : public IRenderPass
    {
    public:
        SkyBoxPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType);

        void setWorld(glm::mat4x4 world);

        void setSkyBoxTextures(vk::ImageView skyBox, vk::Sampler skyBoxSampler);

        void update();

        void init();

        void initTextures(int bufferingIdx);

    protected:
        int _samplingSize;
        ResolutionBufferType _resolutionBuffer;
        /******************* START OWN ATTRIBUTES *********************/
        AllocatedImage _cubeBox;
        vk::ImageView _cubeBoxIV;
        vk::Sampler _sampler;
        glm::mat4x4 _world;
        /******************* END OWN ATTRIBUTES ***********************/
    };
}

#endif //VULKAN_RENDERER_SKYBOXPASS_H
