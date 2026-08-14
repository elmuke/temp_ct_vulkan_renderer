//
// Created by Enrique on 11/10/2021.
//

#ifndef VULKAN_RENDERER_SHADOWMAPPASS_H
#define VULKAN_RENDERER_SHADOWMAPPASS_H

#include <Renderer/Passes/IRenderPass.h>
#include <Renderer/Light.h>
#include <Renderer/Passes/OffScreenAuxRenderPass.h>

/*
 * ShadowMapPass: Execute a Shadow Map pass and return only the depth pass
 * Input:
 * - Bias value
 * Shaders:
 * - PS: ShadowMap_PS.frag.spv
 * - VS: ShadowMap_VS.vert.spv
 *
 * */

namespace scraphat::render::vulkan
{
    class ShadowMapPass: public IRenderPass
    {
    public:
        ShadowMapPass(shared_ptr<Globals> globals, int bufferingFrames);

        //to setup the lights to generate the shadow mapping
        void setProjections(glm::mat4 view, glm::mat4 projection);

        void init();
        void initTextures(int bufferingIdx);

        void update();

    protected:
        /******************* START OWN ATTRIBUTES *********************/
        float _depthBias = 0.005, _depthBiasSlope = 0.005;
        /******************* END OWN ATTRIBUTES ***********************/


        /******************* START BUFFERS ****************************/
        ProjectionsBufferType _projectionsBuffer;
        /******************* END BUFFERS ******************************/
    };
}


#endif //VULKAN_RENDERER_SHADOWMAPPASS_H
