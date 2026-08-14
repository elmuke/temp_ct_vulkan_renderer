//
// Created by Enrique on 03/12/2021.
//

#ifndef VULKAN_RENDERER_MEDIANPOISSONPASS_H
#define VULKAN_RENDERER_MEDIANPOISSONPASS_H

#include "IRenderPass.h"
#include <Def/MEDIAN_FILTER_TYPE_DEFS.h>
#include <Math/PoissonGenerator.h>
#include <Vertex/InterpolatedColorVertex.h>

/*
 * MedianPoissonPass: execute a Median Poisson Filter
 * Input:
 * - Texture to execute a Median
 * - Shadow Map of this texture
 * Shaders:
 * - PS: MediaPoisson_PS.frag.spv
 * - VS: CameraPosition_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class MedianPoissonPass: public IRenderPass
    {
    public:
        MedianPoissonPass(shared_ptr<Globals> globals,
                            int bufferingFrames,
                            int filterSize,
                            float radius);

        void setInputTexture(vk::ImageView inputTexture, int width, int height);
        void setShadowMapTexture(vk::ImageView inputTexture, int width, int height);
        void setFilterSize(int filterSize);
        void setRadius(float radius);

        void init();
        void initTextures(int bufferingIdx);
        void update();

    protected:
        /******************* START OWN ATTRIBUTES ****************************/
        int _filterSize, _radius;
        vector<vk::ImageView> _inputImageView;
        vector<vk::ImageView> _inputSMImageView;
        vector<vk::Extent2D> _inputResolution;
        vector<vk::Extent2D> _inputSMResolution;
        bool _dirtyKernel = false;

        /******************* START OWN ATTRIBUTES ****************************/

        /******************* START BUFFERS ****************************/
        ResolutionBufferType _resolutionBuffer = {};
        ShaderBufferType _shaderBuffer = {};
        PoissonBufferType _poissonBuffer = {};
        /******************* END BUFFERS ******************************/

        bool _dirtyProjections = false;

        void createPoissonKernel(int size);
    };
}

#endif //VULKAN_RENDERER_MEDIANPOISSONPASS_H
