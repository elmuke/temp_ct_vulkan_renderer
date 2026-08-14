//
// Created by Enrique on 08/11/2021.
//

#ifndef VULKAN_RENDERER_SSAOPASS_H
#define VULKAN_RENDERER_SSAOPASS_H
#include <Renderer/Light.h>
#include <Core/Globals.h>
#include <memory>
#include <Def/SSAO_TYPE.h>
#include <Math/PoissonGenerator.h>
#include <algorithm>
#include <random>
#include <cmath>
#include <Renderer/Passes/IRenderPass.h>

/*
 * SSAOPass: Screen Space Ambient Occlussion pass
 * Input:
 * - Shadow Map-> Unused right now
 * - SSAO parameters
 * - radius for SSAO
 * Shaders:
 * - PS: SkyBox_PS.frag.spv
 * - VS: SkyBox_VS.vert.spv
 * */
using namespace std;
namespace scraphat::render::vulkan
{
    class SSAOPass: public IRenderPass
    {
    public:
        SSAOPass(shared_ptr<Globals> globals, int bufferingFrames);
        void setShadowMap(vk::ImageView shadowMap, int smWidth, int smHeight);

        void setupSSAO(SSAO_TYPE type, SSAO_KERNEL_TYPE kernelType, int kernelSize, int normalNoiseSize);
        void setMaxAOColor(glm::vec4 color);
        void setRadius(float r);

        void init();
        void initTextures(int bufferingIdx);
        void update();
    protected:
        /******************* START OWN ATTRIBUTES *********************/
        int _kernelSize = -1;
        int _smWidth, _smHeight;
        bool _dirtyKernel = false;
        bool _initKernel = false;
        bool _createdRandomNormalMap = false;

        vector<vk::ImageView> _shadowMap;

        float lerp(float a, float b, float f);
        void createPoissonKernel(SSAO_TYPE type, int size);
        void createRandomKernel(SSAO_TYPE type, int size);
        void createRandomNormalMap(int width, int height);

        vector<vk::Image> _normalNoiseMapImage;
        vector<vk::ImageView> _normalNoiseMapImageView;


        PoissonBufferType _ssaoPoissonBuffer;
        ShaderBufferType _shaderBuffer = {};
        ResolutionBufferType _resolutionBuffer = {};

        //.A -> the color to interpolate the AO from (1,1,1,1) to color
        ModelBufferType _modelBuffer = {};

        SSAO_TYPE _ssaoType;
        SSAO_KERNEL_TYPE _kernelType = SSAO_KERNEL_TYPE::POISSON_KERNEL;
        int _normalNoiseSize = 3;
        /******************* END OWN ATTRIBUTES ***********************/


        /******************* START BUFFERS ****************************/
        shared_ptr<AllocatedBuffer> _cameraBuffer;
        /******************* END BUFFERS ******************************/

        vk::DescriptorSet _smAODescSet;

        //each need to create the subpass desc:
    };
}

#endif //VULKAN_RENDERER_SSAOPASS_H
