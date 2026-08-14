//
// Created by Enrique on 06/12/2021.
//

#ifndef VULKAN_RENDERER_DIFFUSEPBR_H
#define VULKAN_RENDERER_DIFFUSEPBR_H
#include <Renderer/Passes/IRenderPass.h>
#include <Renderer/Light.h>
#include <Renderer/Core/SwapChain.h>
#include <Def/BufferType.h>
#include <Utils/VKBufferPaddingHelper.h>
#include <Def/SM_SAMPLING_TYPE.h>
#include <Vertex/InterpolatedColorVertex.h>
#include "OffScreenAuxRenderPass.h"

/*
 * Diffuse PBR: Render a Diffuse PBR by using an override color as ALBEDO
 * Input:
 * - Color
 * - Lights
 * - Ambient occlussion
 * - Shadow Maps
 * Shaders:
 * - PS: PBR_DIFFUSE_POISSON_PS.frag.spv
 * - VS: PBR_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{

    class DiffusePBRPass : public IRenderPass
    {
    public:
        DiffusePBRPass(shared_ptr<Globals> globals, int bufferingFrames);

        void setLights(shared_ptr<vector<shared_ptr<Light>>> lights);

        void setNormalInverted(bool normalInverted);

        void setShadowMap(int position, vk::ImageView imageView);

        void setDiffusePbrColor(glm::vec4 color);

        void setSampling(SM_SAMPLING_TYPE type, int size);

        void setShadowMapResolution(int smWidth, int smHeight);

        void setAO(vk::ImageView aoImageView);

        void update();

        void init();

        void initTextures(int bufferingIdx);

    protected:
        /******************* START OWN ATTRIBUTES *********************/
        glm::vec4 _albedoColor;
        shared_ptr<vector<shared_ptr<Light>>> _lights;
        bool _normalInverted = false;
        SM_SAMPLING_TYPE _samplingType;
        int _samplingSize;
        ShaderBufferType _shaderBufferType;
        ResolutionBufferType _resolutionBuffer;

        vk::ImageView _albedoImageView;

        vector<vk::ImageView> _inputImageView;
        vector<vk::Extent2D> _inputResolution;
        /******************* END OWN ATTRIBUTES ***********************/


        /******************* START RENDER ATTS ************************/
        //the texture _image info to create the array of texturesIdx..
        vector<vk::DescriptorImageInfo> _descImageInfo;
        vk::Sampler _albedoSampler;
        vk::Sampler _nMapSampler;

        vector<shared_ptr<vector<vk::ImageView>>> _shadowMaps;
        vector<vk::ImageView> _aoImageView;
        /******************* END RENDER ATTS **************************/

    };
}

#endif //VULKAN_RENDERER_DIFFUSEPBR_H
