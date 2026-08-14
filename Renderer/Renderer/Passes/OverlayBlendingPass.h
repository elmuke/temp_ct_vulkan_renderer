//
// Created by Enrique on 04/12/2021.
//

#ifndef VULKAN_RENDERER_OVERLAYBLENDINGPASS_H
#define VULKAN_RENDERER_OVERLAYBLENDINGPASS_H


#include "IRenderPass.h"
#include <Vertex/InterpolatedColorVertex.h>

/*
 * OverlayBlendingPass: Draw an overlay blending using this formula:
    if (color < 0.5f)
        COLOR = 2 * TextureA * TextureB;
    else
        COLOR = 1 - 2*(1 - TextureA)*(1 - TextureB);

    COLOR = COLOR * factor + TextureB * (1 - factor);
 *
 * Input:
 * - Texture A
 * - Texture B
 * - Factor value
 *
 * Shaders:
 * - PS: OverlayBlending_PS.frag.spv
 * - VS: CameraPosition_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class OverlayBlendingPass: public IRenderPass
    {
    public:
        OverlayBlendingPass(shared_ptr<Globals> globals,
                         int bufferingFrames);

        void setInputTextureA(vk::ImageView inputTexture, int width, int height);
        void setInputTextureB(vk::ImageView inputTexture, int width, int height);
        void setFactor(float factor);

        void init();
        void initTextures(int bufferingIdx);
        void update();

    protected:
        /******************* START OWN ATTRIBUTES ****************************/
        vector<vk::ImageView> _inputAImageView;
        vector<vk::ImageView> _inputBImageView;
        /******************* START OWN ATTRIBUTES ****************************/

        /******************* START BUFFERS ****************************/
        ShaderBufferType _shaderBuffer = {};
        /******************* END BUFFERS ******************************/

        bool _dirtyProjections = false;
    };
}


#endif //VULKAN_RENDERER_OVERLAYBLENDINGPASS_H
