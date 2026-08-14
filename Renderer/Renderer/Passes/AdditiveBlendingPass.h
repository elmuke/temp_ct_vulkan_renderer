//
// Created by Enrique on 04/12/2021.
//

#ifndef VULKAN_RENDERER_ADDITIVEBLENDINGPASS_H
#define VULKAN_RENDERER_ADDITIVEBLENDINGPASS_H


#include "IRenderPass.h"
#include <Vertex/InterpolatedColorVertex.h>

/*
 * Additive Blending Pass: Draw Texture over FB
 * Input:
 * - Shadow Maps
 * - Texture used as FB
 *
 * Shaders:
 * - PS: AdditiveBlending_PS.frag.spv
 * - VS: CameraPosition_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class AdditiveBlendingPass : public IRenderPass
    {
    public:
        AdditiveBlendingPass(shared_ptr<Globals> globals,
                             int bufferingFrames);

        void setInputTextureA(vk::ImageView inputTexture, int width, int height);
        /*void setInputTextureB(vk::ImageView inputTexture, int width, int height);
        void setShadowMapTextureA(vk::ImageView inputTexture, int width, int height);
        void setShadowMapTextureB(vk::ImageView inputTexture, int width, int height);*/

        void init();

        void initTextures(int bufferingIdx);

        void update();

    protected:
        /******************* START OWN ATTRIBUTES ****************************/
        int _filterSize;
        vector<vk::ImageView> _inputA;
        vector<vk::ImageView> _inputB;
        vector<vk::ImageView> _inputSMImageViewA;
        vector<vk::ImageView> _inputSMImageViewB;
        vector<vk::Extent2D> _inputResolution;
        vector<vk::Extent2D> _inputSMResolution;

        /******************* START OWN ATTRIBUTES ****************************/

        /******************* START BUFFERS ****************************/
        ResolutionBufferType _resolutionBuffer = {};
        ShaderBufferType _shaderBuffer = {};
        /******************* END BUFFERS ******************************/

        bool _dirtyProjections = false;
    };
}

#endif //VULKAN_RENDERER_ADDITIVEBLENDINGPASS_H
