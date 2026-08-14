//
// Created by Enrique on 26/07/2021.
//

#ifndef VULKAN_RENDERER_RENDERERPBR_H
#define VULKAN_RENDERER_RENDERERPBR_H
#include <Renderer/Core/VKRender.h>
#include <Vertex/InterpolatedColorVertex.h>
#include <Model/TextureModelBase.h>
#include <Renderer/IRenderer.h>
#include <Def/MEDIAN_FILTER_TYPE_DEFS.h>
#include <Renderer/Passes/PBRPass.h>
#include <Renderer/Passes/ShadowMapPass.h>
#include <Renderer/Passes/SSAOPass.h>
#include <Renderer/Passes/InterpolatedColorPass.h>
#include <Renderer/Passes/GaussianBlurPass.h>
#include <Renderer/Passes/MedianDirectionPass.h>
#include <Renderer/Passes/MedianPoissonPass.h>
#include <Renderer/Passes/AdditiveBlendingPass.h>
#include <Renderer/Passes/PBRIBLPass.h>
#include <Renderer/Passes/DiffusePBRPass.h>
#include <Renderer/Passes/HighContrastPass.h>
#include <Renderer/Passes/OverlayBlendingPass.h>
#include <Renderer/Passes/SimpleBlurPass.h>
#include <Renderer/Passes/SimpleBlurDirWithSMPass.h>
#include <Renderer/Passes/SkyBoxPass.h>
#include <Renderer/Passes/HybridPBRPass.h>
#include <Renderer/Passes/ShadowCatcherPass.h>
#include <Renderer/Passes/BackgroundPass.h>
#include <Def/RENDERER_TYPE.h>
#include "RenderPassDesc.h"

/**
 * A layer over Render Class to prepare all stuff for rendering like:
 * - Configuring Passes
 * - Preparing Passes
 * - Update Passes
 * - Draw triangles..
 *
 * Uses VKRender as render base class
 * */

namespace scraphat::render::vulkan
{
	class Renderer: public IRenderer
	{
	public:
		Renderer(shared_ptr<Globals> globals);

        void beginFrame();

        void endFrame();

		void init();

        void initPipeline();

        void setHighContrastFactor(bool enabled, float factor);

        void setOverlayFactor(float factor);

        void setGaussianBlurKernel(bool enabled, int kernelSize, float rho);

        void setAmountMeshes(shared_ptr<vector<int>> cumulativeElementSum);

        void setDiffusePBRColor(glm::vec4 albedoColor);

        void setAOParams(const string& type, int kernelSize, float radius);

        void setMedianFilter(bool enabled, MEDIAN_FILTER_TYPE_DEFS type, int filterSize, float poissonRadius);

        void setShadowMapSize(int width, int height);

        void setRendererType(RENDERER_TYPE rendererType);

        void setIBLRendering(bool iblEnable);
        void setSkyBoxRendering(bool skyBoxEnable);
        void setShadowCatcherRendering(bool shadowCatcherEnable);
        void setBackgroundRendering(shared_ptr<vector<string>> backgroundImages);
        void restart();

        void render();

        ~Renderer();

	protected:
        shared_ptr<MedianDirectionPass> _medianDirPassHorizontal = nullptr;
        shared_ptr<MedianDirectionPass> _medianDirPassVertical = nullptr;
        shared_ptr<MedianPoissonPass> _medianPoissonPass = nullptr;
        shared_ptr<DiffusePBRPass> _diffusePBRPassCW = nullptr;
        shared_ptr<DiffusePBRPass> _diffusePBRPassCCW = nullptr;
        shared_ptr<HighContrastPass> _highContrastPass = nullptr;
        shared_ptr<OverlayBlendingPass> _overlayBlendPass = nullptr;
        shared_ptr<HybridPBRPass> _hybridFitmapPass = nullptr;

        //default Value
        int _simpleBlurFilterSize = 3;
        shared_ptr<SimpleBlurPass> _simpleBlurAOPass = nullptr;

        //passes for PBR
        shared_ptr<PBRPass> _pbrPassCW;
        shared_ptr<PBRPass> _pbrPassCCW;
        shared_ptr<HybridPBRPass> _hybridPBRPass = nullptr;


		shared_ptr<ShadowMapPass> _aoSMPass = nullptr;
        shared_ptr<SSAOPass> _aoPass = nullptr;
        shared_ptr<ShadowMapPass> _meshOnlySMPass = nullptr;
        shared_ptr<OverlayBlendingPass> _overlayBlendingPass = nullptr;

        shared_ptr<SkyBoxPass> _skyBoxPass = nullptr;
        shared_ptr<VKModel> _skyBoxModel = nullptr;

        shared_ptr<VKModel> _backgroundModel = nullptr;
        shared_ptr<BackgroundPass> _backgroundPass = nullptr;

        shared_ptr<ShadowCatcherPass> _shadowCatcherPass = nullptr;
        shared_ptr<VKModel> _shadowCatcherModel = nullptr;

        //shadow map passes will be the same object for PBR and Fitmap..
        shared_ptr<vector<shared_ptr<RenderPassDesc>>> _smPasses;

        IModel::SVectorPtr _pbrModels, _hybridModels, _interpolModels;
        RENDERER_TYPE _rendererType = RENDERER_TYPE::RENDERER_PRB;
        bool _changedRendererType = true;
        int _bufferingCount = 0;

        void copySwapChainResultImage(const shared_ptr<FrameData>& frameData,
                                      vk::Image srcImage,
                                      int width,
                                      int height,
                                      vk::ImageLayout startLayout);

        void setupPassesParams() override;

        void drawPBRModels();
		void drawHybridModels();
		void drawInterpolModels();
        void drawInterpolModels(int meshIdx);
		void drawAllModels();
		void drawSkyBox();
        void drawShadowCatcherModels();
        void drawBackground();

		void updatePasses(const shared_ptr<FrameData>& frameData);
        vk::Image renderAll(const shared_ptr<FrameData>& frameData);
		//init the PBR passes pipeline
		void configurePBRPipeline();
        void configureIBLPipeline();

		void restartModels() override;
        void initGlobalBuffers();

        glm::vec4 _diffusePbrColor = {};

        //to get the start and end index of a mesh into _meshes
        shared_ptr<vector<int>> _cumulativeElementSum;

        /****************************START High Contrast*****************/
        float _hcFactor = 1;
        bool _hcEnabled = true;
        /****************************END High Contrast*******************/

        float _overlayFactor = 1;

        /****************************START shadow mapping*****************/
        //shadow map dimensions
        int _smWidth = 1024, _smHeight = 1024;
        Light::SVectorPtr _smLights;
        string _samplerType = "PCF";
        int _samplerSize = 2;
        /****************************END shadow mapping*******************/

        /****************************START AO*****************************/
        float _aoRadius = 0.02f;
        int _aoKernelSize = 32;
        SSAO_TYPE _aoType = SSAO_TYPE::HEMISPHERE_SSAO;
        SSAO_KERNEL_TYPE _aoKernelType = SSAO_KERNEL_TYPE::POISSON_KERNEL;
        int _aoNormalNoiseSize = 3;
        int _medianFilterSize = 3;
        bool _medianEnabled = true;
        float _medianPoissonRadius = 1.0f;
        MEDIAN_FILTER_TYPE_DEFS _aoMedianFilterType;
        bool _enableInterpolation = true;
        /****************************END AO*************************/

        int _gaussKernel = 32;
        float _gaussRho = 3;
        bool _gaussEnabled = true;
        /****************************End Gaussian*******************/

        /****************************START IBL**********************/
        bool _iblEnable = false;
        /****************************END IBL************************/

        /****************************START SKYBOX*******************/
        bool _skyBoxEnable = false;
        /****************************END SKYBOX*********************/

        /*********************START CUSTOM BACKGROUND***************/
        //NEED TO BE EXCLUSIVE(or skybox or background)
        bool _backgroundEnable = false;
        shared_ptr<vector<string>> _backgroundImages;
        bool _backgroundLoaded = false;
        /*********************END CUSTOM BACKGROUND*****************/

        /****************************START SHADOWCATCHER************/
        bool _shadowCatcherEnable = false;
        /****************************END SHADOWCATCHER**************/


        shared_ptr<IRenderPass> configureColorInterpolation();

        //operand B
        shared_ptr<IRenderPass> configurePoissonMedian(const shared_ptr<IRenderPass>& input, const shared_ptr<IRenderPass>& shadowMap);
        shared_ptr<IRenderPass> configureDirectionalMedian(const shared_ptr<IRenderPass>& input, const shared_ptr<IRenderPass>& shadowMap, MEDIAN_FILTER_DIRECTION medianType);

        //operand A
        shared_ptr<IRenderPass> configureDiffusePBR(const shared_ptr<IRenderPass>& prevPass,
                                                    const shared_ptr<vector<shared_ptr<RenderPassDesc>>>& shadowMaps,
                                                    const shared_ptr<IRenderPass>& ao,
                                                    bool clearScreen = true,
                                                    bool normalInverted = false,
                                                    bool useInputAsAttachment = false,
                                                    vk::FrontFace clockwise = vk::FrontFace::eClockwise,
                                                    vk::PolygonMode fillMode = vk::PolygonMode::eFill,
                                                    vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eFront);

        shared_ptr<IRenderPass> configureHighContrast(const shared_ptr<IRenderPass>& input);

        shared_ptr<IRenderPass> configureOverlayBlendFilter(const shared_ptr<IRenderPass>& A, const shared_ptr<IRenderPass>& B);

        shared_ptr<IRenderPass> configureAdditiveBlendFilter(const shared_ptr<IRenderPass>& A,
                                                             const shared_ptr<IRenderPass>& inputAttachmentPass = nullptr,
                                                             bool clearScreen=true, bool useInputAsAttachment=false);

        shared_ptr<IRenderPass> configureAOShadowMap();

        shared_ptr<IRenderPass> configureAO(const shared_ptr<IRenderPass>& shadowMapPass);

        shared_ptr<IRenderPass> configureAllAOPasses();

        shared_ptr<IRenderPass> configureSimpleBlur(const shared_ptr<IRenderPass>& passToBlur,
                                                    const shared_ptr<IRenderPass>& shadowMapPass,
                                                    int filterSize = 3);

        shared_ptr<IRenderPass> configureSimpleBlurDirWithSM(const shared_ptr<IRenderPass>& passToBlur,
                                                              const shared_ptr<IRenderPass>& shadowMapPass,
                                                              int filterSize, SIMPLE_BLUR_DIRECTION direction);


        shared_ptr<RenderPassDesc> configurePBRIBL(const shared_ptr<IRenderPass>& prevPass,
                                                const shared_ptr<vector<shared_ptr<RenderPassDesc>>>& shadowMaps,
                                                const shared_ptr<IRenderPass>& ao,
                                                bool clearScreen = true,
                                                bool normalInverted = false,
                                                vk::FrontFace clockwise = vk::FrontFace::eClockwise,
                                                vk::PolygonMode fillMode = vk::PolygonMode::eFill,
                                                vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eFront);

        bool existModels(RenderPassDesc::DRAW_MODEL drawModel);

        void configureFitmapPipeline();

        void drawPass(const shared_ptr<RenderPassDesc>& renderPass);

        shared_ptr<IRenderPass> configureMeshShadowMap();
        void configureLightShadowMaps();


        /*******************END PREPROCESSING(Per Frame)**************/
        shared_ptr<IRenderPass> configureGaussianBlur(const shared_ptr<IRenderPass>& input, GAUSS_DIRECTION direction);
        //shared_ptr<RenderPassDesc> configureGaussianBlur(shared_ptr<IRenderPass> input);

        shared_ptr<IRenderPass> configureHybridPass(const shared_ptr<IRenderPass>& prevPass,
                            const shared_ptr<vector<shared_ptr<RenderPassDesc>>>& shadowMaps,
                                                    const shared_ptr<IRenderPass>& ao);

        shared_ptr<RenderPassDesc> configurePBRPass(const shared_ptr<IRenderPass>& prevPass,
                                                    const shared_ptr<vector<shared_ptr<RenderPassDesc>>>& shadowMaps,
                                                    const shared_ptr<IRenderPass>& ao,
                                                 bool clearScreen = true,
                                                 bool normalInverted = false,
                                                 vk::FrontFace clockwise = vk::FrontFace::eClockwise,
                                                 vk::PolygonMode fillMode = vk::PolygonMode::eFill,
                                                 vk::CullModeFlagBits cullMode = vk::CullModeFlagBits::eFront);

        shared_ptr<IRenderPass> configureSkyBox();

        shared_ptr<IRenderPass> configureBackground();

        //the shadow maps used to get the shadow
        shared_ptr<IRenderPass> configureShadowCatcher(const shared_ptr<vector<shared_ptr<RenderPassDesc>>> &shadowMaps);

        //for each frame overlapp
        vector<vk::ImageView> _additiveOutput;

        shared_ptr<vector<shared_ptr<RenderPassDesc>>> _fitmapPasses = nullptr;
        shared_ptr<vector<shared_ptr<RenderPassDesc>>> _pbrPasses = nullptr;
        shared_ptr<vector<shared_ptr<RenderPassDesc>>> _aoPasses = nullptr;
        shared_ptr<vector<shared_ptr<RenderPassDesc>>> _renderPasses;

        shared_ptr <VKRender> _vkRender = nullptr;

        bool _restartModels = true;
        int _diffusePassIdx = 0;
        int _additiveClearIdx = 0;
        int _additiveNotClearIdx = 0;
        int _startInterpolIdx = 0;
        int _endInterpolIdx = 0;

        shared_ptr<DeletorQueue> _deletorQueue;
	};
}

#endif //VULKAN_RENDERER_RENDERERPBR_H
