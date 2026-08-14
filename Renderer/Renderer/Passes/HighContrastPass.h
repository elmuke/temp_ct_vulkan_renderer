//
// Created by Enrique on 04/12/2021.
//

#ifndef VULKAN_RENDERER_HIGHCONTRASTPASS_H
#define VULKAN_RENDERER_HIGHCONTRASTPASS_H

#include "IRenderPass.h"
#include <Vertex/InterpolatedColorVertex.h>

/*
 * HighContrastPass: Pass to use a formula over a texture: factor * rgb - ( ( factor-1 ) / 2);
 * Input:
 * - Texture
 * - Factor
 * Shaders:
 * - PS: HighContrast_PS.frag.spv
 * - VS: CameraPosition_VS.vert.spv
 *
 * */
namespace scraphat::render::vulkan
{
    class HighContrastPass: public IRenderPass
    {
    public:
        HighContrastPass(shared_ptr<Globals> globals,
                            int bufferingFrames,
                            float factor);

        void setInputTexture(vk::ImageView inputTexture, int width, int height);
        void setFactor(float factor);

        void init();
        void initTextures(int bufferingIdx);
        void update();

    protected:
        /******************* START OWN ATTRIBUTES ****************************/
        vk::Image _input;
        vector<vk::ImageView> _inputImageView;
        /******************* START OWN ATTRIBUTES ****************************/

        /******************* START BUFFERS ****************************/
        ShaderBufferType _shaderBuffer = {};
        /******************* END BUFFERS ******************************/

    };
}



#endif //VULKAN_RENDERER_HIGHCONTRASTPASS_H
