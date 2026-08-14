//
// Created by Enrique on 19/11/2021.
//

#ifndef VULKAN_RENDERER_GAUSSIANBLURPASS_H
#define VULKAN_RENDERER_GAUSSIANBLURPASS_H
#include "IRenderPass.h"
#include <Def/GAUSSIAN_DIRECTION.h>

/*
 * Gaussian Blur: Render a Gaussian Blur
 * Input:
 * - Texture to Blur
 * Shaders:
 * - PS: GaussianBlur_PS.frag.spv
 * - VS: CameraPosition_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class GaussianBlurPass: public IRenderPass
    {
    public:
        GaussianBlurPass(shared_ptr<Globals> globals,
                         int bufferingFrames,
                         GAUSS_DIRECTION direction,
                         int filterSize = 16,
                         float rho = 3.0f);

        void setInputTexture(vk::ImageView inputTexture, int width, int height);

        void init();
        void initTextures(int bufferingIdx);
        void update();

    protected:
        /******************* START OWN ATTRIBUTES ****************************/
        float _rho;
        int _filterSize;
        GAUSS_DIRECTION _direction;

        //the result of each gaussian distribution for each position
        float _weight[MAX_GAUSSIAN_SIZE];

        //the position of the gaussian distribution..
        glm::vec2 _offsets[MAX_GAUSSIAN_SIZE];
        vk::Image _input;
        vector<vk::ImageView> _inputImageView;
        vector<vk::Extent2D> _inputResolution;

        vector<vk::ImageView> _inputSMImageView;
        vector<vk::Extent2D> _inputSMResolution;
        ResolutionBufferType _resolutionBuffer = {};
        /******************* START OWN ATTRIBUTES ****************************/


        static float getGaussianDistribution(float x, float y, float rho);
        void generateGaussian();

        /******************* START BUFFERS ****************************/
        GaussianBufferType _gaussBuf = {};
        ShaderBufferType _shaderBuffer = {};
        /******************* END BUFFERS ******************************/

        bool _dirtyProjections = false;

    };
}


#endif //VULKAN_RENDERER_GAUSSIANBLURPASS_H
