//
// Created by Enrique on 24/10/2021.
//

#ifndef VULKAN_RENDERER_PBRPASS_H
#define VULKAN_RENDERER_PBRPASS_H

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

    class PBRPass: public IRenderPass
    {
    public:
        PBRPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType);

        void setLights(shared_ptr<vector<shared_ptr<Light>>> lights);

        void setNormalInverted(bool normalInverted);

        void setShadowMap(int position, vk::ImageView imageView);

        void setShadowMapResolution(int smWidth, int smHeight);

        void setSampling(SM_SAMPLING_TYPE type, int size);

        void setAO(vk::ImageView aoImageView);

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
        /******************* END OWN ATTRIBUTES ***********************/

        /******************* START RENDER ATTS ************************/

        vector<shared_ptr<vector<vk::ImageView>>> _shadowMaps;
        vector<vk::ImageView> _aoImageView;
        /******************* END RENDER ATTS **************************/
    };
}


#endif //VULKAN_RENDERER_PBRPASS_H
