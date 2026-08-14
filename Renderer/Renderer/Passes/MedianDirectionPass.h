//
// Created by Enrique on 02/12/2021.
//

#ifndef VULKAN_RENDERER_MEDIANDIRECTIONPASS_H
#define VULKAN_RENDERER_MEDIANDIRECTIONPASS_H
#include "IRenderPass.h"
#include <Def/MEDIAN_FILTER_TYPE_DEFS.h>

/*
 * MedianDirectionPass: Draw a Directional Median using Horizontal or Vertical Direction,
 *  can be enchained one vertical after an horizontal
 * Input:
 * - Texture to execute a Median
 * - Shadow Map of this texture
 * Shaders:
 * - PS: MedianDirection_PS.frag.spv
 * - VS: CameraPosition_VS.vert.spv
 * */

namespace scraphat::render::vulkan
{
    class MedianDirectionPass: public IRenderPass
    {
    public:
        MedianDirectionPass(shared_ptr<Globals> globals,
                            int bufferingFrames,
                            MEDIAN_FILTER_DIRECTION direction,
                            int filterSize);

        void setInputTexture(vk::ImageView inputTexture, int width, int height);
        void setShadowMapTexture(vk::ImageView inputTexture, int width, int height);
        void setFilterSize(int filterSize);
        void init();
        void initTextures(int bufferingIdx);
        void update();

    protected:
        /******************* START OWN ATTRIBUTES ****************************/
        int _filterSize;
        MEDIAN_FILTER_DIRECTION _direction;
        vk::Image _input;
        vector<vk::ImageView> _inputImageView;
        vector<vk::ImageView> _inputSMImageView;
        vector<vk::Extent2D> _inputResolution;
        vector<vk::Extent2D> _inputSMResolution;

        /******************* START OWN ATTRIBUTES ****************************/

        /******************* START BUFFERS ****************************/
        ResolutionBufferType _resolutionBuffer = {};
        ShaderBufferType _shaderBuffer = {};
        /******************* END BUFFERS ******************************/

        bool _dirtyProjections = false;

        //build the pipeline to use..
        void createPipeline();
    };
}


#endif //VULKAN_RENDERER_MEDIANDIRECTIONPASS_H
