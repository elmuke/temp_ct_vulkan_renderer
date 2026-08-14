//
// Created by Enrique on 08/05/2024.
//

#ifndef VULKAN_RENDERER_SHADOWCATCHERPASS_H
#define VULKAN_RENDERER_SHADOWCATCHERPASS_H


#include <Renderer/Passes/OnScreenRenderPass.h>
#include <Renderer/Light.h>
#include <Renderer/Core/SwapChain.h>
#include <Def/BufferType.h>
#include <Utils/VKBufferPaddingHelper.h>
#include <Def/SM_SAMPLING_TYPE.h>
#include <Vertex/InterpolatedColorVertex.h>

/*
 * PBRPass: execute a PBR Pass
 * Input:
 * - Color
 * - Lights
 * - Ambient occlussion
 * - Shadow Maps
 * Shaders:
 * - PS: PBR_MultiSM_POISSON64.frag.spv
 * - VS: PBR_VS.vert.spv
 *
 * */


namespace scraphat::render::vulkan
{

    class ShadowCatcherPass: public IRenderPass
    {
    public:
        ShadowCatcherPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType);

        void setLights(shared_ptr<vector<shared_ptr<Light>>> lights);

        void setNormalInverted(bool normalInverted);

        void setShadowMap(int position, vk::ImageView imageView);

        void setShadowMapResolution(int smWidth, int smHeight);

        void setWorld(glm::mat4x4 world);

        void setSampling(SM_SAMPLING_TYPE type, int size);

        void update();

        void init();

        void initTextures(int bufferingIdx);

    protected:
        /******************* START OWN ATTRIBUTES *********************/
        shared_ptr<vector<shared_ptr<Light>>> _lights;
        bool _normalInverted = false;
        SM_SAMPLING_TYPE _samplingType;
        int _samplingSize;
        ShaderBufferType _shaderBufferType;
        ResolutionBufferType _resolutionBuffer;
        glm::mat4x4 _world;
        /******************* END OWN ATTRIBUTES ***********************/

        /******************* START RENDER ATTS ************************/

        vector<shared_ptr<vector<vk::ImageView>>> _shadowMaps;
        vector<vk::ImageView> _aoImageView;
        /******************* END RENDER ATTS **************************/
    };
}


#endif //VULKAN_RENDERER_SHADOWCATCHERPASS_H
