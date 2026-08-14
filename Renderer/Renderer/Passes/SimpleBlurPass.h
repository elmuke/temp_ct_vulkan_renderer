//
// Created by Enrique on 04/01/2022.
//

#ifndef VULKAN_RENDERER_SIMPLEBLURPASS_H
#define VULKAN_RENDERER_SIMPLEBLURPASS_H
#include "IRenderPass.h"
#include <Def/SIMPLE_BLUR_DIRECTION.h>

/*
 * SimpleBlurPass: Executes a simple blur using shadow map
 * Input:
 * - Input Texture
 * - Shadow Map
 * Shaders:
 * - PS: SimpleDirBlur_PS.frag.spv
 * - VS: CameraPosition_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class SimpleBlurPass : public IRenderPass
    {
    public:
        SimpleBlurPass(shared_ptr<Globals> globals, int bufferingFrames);

        void setInputTexture(vk::ImageView inputTexture, int width, int height);
        void setShadowMap(vk::ImageView shadowMap, int width, int height);
        void setFilterSize(int filterSize = 4);
        void init();
        void initTextures(int bufferingIdx);

        void update();

    private:
        int _filterSize = 4;
        vector<vk::ImageView> _inputImageView;
        vector<vk::Extent2D> _inputResolution;

        vector<vk::ImageView> _inputSMImageView;
        vector<vk::Extent2D> _inputSMResolution;

        ResolutionBufferType _resolutionBuffer = {};
        ShaderBufferType _shaderBuffer = {};

    };
}


#endif //VULKAN_RENDERER_SIMPLEBLURPASS_H
