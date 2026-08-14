//
// Created by Enrique on 10/02/2022.
//

#ifndef VULKAN_RENDERER_SIMPLEBLURDIRWITHSMPASS_H
#define VULKAN_RENDERER_SIMPLEBLURDIRWITHSMPASS_H

#include "IRenderPass.h"
#include <Def/SIMPLE_BLUR_DIRECTION.h>

/*
 * SimpleBlurDirWithSMPass: Executes a simple blur using directions with Shadow Map for performance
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
    class SimpleBlurDirWithSMPass : public IRenderPass
    {
    public:
        SimpleBlurDirWithSMPass(shared_ptr<Globals> globals, int bufferingFrames,
                       int filterSize = 4, SIMPLE_BLUR_DIRECTION direction = SIMPLE_BLUR_DIRECTION::SB_DIR_HORIZONTAL);

        void setInputTexture(vk::ImageView inputTexture, int width, int height);
        void setShadowMap(vk::ImageView shadowMap, int width, int height);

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

        SIMPLE_BLUR_DIRECTION _direction;

    };
}
#endif //VULKAN_RENDERER_SIMPLEBLURDIRWITHSMPASS_H
