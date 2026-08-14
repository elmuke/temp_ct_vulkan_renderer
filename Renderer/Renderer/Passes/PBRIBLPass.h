//
// Created by Enrique on 15/04/2022.
//

#ifndef VULKAN_RENDERER_PBRIBLPASS_H
#define VULKAN_RENDERER_PBRIBLPASS_H

#include <Renderer/Passes/OnScreenRenderPass.h>
#include <Renderer/Light.h>
#include <Renderer/Core/SwapChain.h>
#include <Def/BufferType.h>
#include <Utils/VKBufferPaddingHelper.h>
#include <Def/SM_SAMPLING_TYPE.h>
#include <Vertex/InterpolatedColorVertex.h>

/*
 * PBRIBLPass: execute a PBR IBL Pass
 * Input:
 * - Color
 * - Lights
 * - Ambient occlussion
 * - Shadow Maps
 * - IBL Textures(Reflection, Irradiance, Spherical, BRDF)
 * Shaders:
 * - PS: PBR_IBL_MultiSM_PCSS_POISSON_PS.frag.spv
 * - VS: PBR_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class PBRIBLPass: public IRenderPass
    {
    public:
        PBRIBLPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType);

        void setLights(shared_ptr<vector<shared_ptr<Light>>> lights);

        void setNormalInverted(bool normalInverted);

        void setShadowMap(int position, vk::ImageView imageView);

        void setWorld(glm::mat4x4 world);

        void setSphericalTextures(vk::ImageView cubeBoxSpherical, vk::Sampler sphericalSampler);

        void setIrradianceTextures(vk::ImageView cubeBoxIrradiance, vk::Sampler irradianceSampler);

        void setReflectionTextures(vk::ImageView cubeBoxReflection, vk::Sampler reflectionSampler);

        void setBRDFTexture(vk::ImageView brdfIV, vk::Sampler brdfSampler);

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

        /******************* START CUBEMAP ATTS ***********************/
        glm::mat4x4 _world;
        AllocatedImage _cubeBox, _irradiance, _reflection;
        vk::ImageView _cubeBoxIV, _irradianceIV, _reflectionIV, _brdfIV;
        vk::Sampler _cubeSampler, _irradianceSampler, _reflectionSampler, _brdfSampler;
        /******************* END CUBEMAP ATTS *************************/
    };
}


#endif //VULKAN_RENDERER_PBRIBLPASS_H
