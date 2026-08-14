//
// Created by Enrique on 26/07/2021.
//


#include <Renderer/Passes/ShadowMapPass.h>
#include "Renderer.h"
#include <Def/SKY_BOX_POSITIONS.h>
#include <Def/SHADOW_CATCHER_POSITIONS.h>
#include <Def/BACKGROUND_POSITIONS.h>
#include <utility>
#include <Vertex/BackgroundVertex.h>

using namespace std::chrono;

namespace scraphat::render::vulkan {
    Renderer::Renderer(shared_ptr<Globals> globals) :
            IRenderer(globals) {
        _smPasses = make_shared<vector<shared_ptr<RenderPassDesc>>>();
        _smPasses->reserve(MAX_LIGHT_NUMBER);

        _renderPasses = make_shared<vector<shared_ptr<RenderPassDesc>>>();
        _renderPasses->reserve(100);

        _deletorQueue = make_shared<DeletorQueue>();
        _factory = make_shared<VKFactory>(_globals->getCore(), _deletorQueue, true);
    }

    void Renderer::beginFrame() {
        _vkRender->beginFrame();
    }

    void Renderer::endFrame() {
        _vkRender->endFrame();
    }

    void Renderer::initPipeline() {
        if (_vkRender == nullptr || _dirtyDimensions) {
            _dirtyDimensions = false;
            //create the samplers if does not exists..
            auto albedoSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eRepeat);
            auto nMapSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eClampToBorder);

            vk::Sampler albedoSampler, nMapSampler;
            auto sampMan = _globals->getResources()->getSamplerManager();
            if (sampMan->exist(albedoSampCI))
                albedoSampler = sampMan->get(albedoSampCI);
            else
                albedoSampler = sampMan->buildSampler(albedoSampCI);

            if (sampMan->exist(nMapSampCI))
                nMapSampler = sampMan->get(nMapSampCI);
            else
                nMapSampler = sampMan->buildSampler(nMapSampCI);

            //creating the render object...
            _vkRender = make_shared<VKRender>(_globals);
            _vkRender->setAlbedoSampler(albedoSampler);
            _vkRender->setNMapSampler(nMapSampler);
            _vkRender->setBackgroundColor(_backgroundColor);
            _vkRender->init(_width, _height);
            _bufferingCount = _vkRender->getFrameOverlap();
            _additiveOutput.resize(_bufferingCount);
        }

        //configure and populate the _shadowMaps attribute
        configureLightShadowMaps();
        configureAllAOPasses();

        if (_iblEnable)
            configureIBLPipeline();
        else
            configurePBRPipeline();

        configureFitmapPipeline();

        if (_skyBoxEnable)
            configureSkyBox();

        configureBackground();

        if (_shadowCatcherEnable)
            configureShadowCatcher(_smPasses);

        if (_rendererType == RENDERER_TYPE::RENDERER_PRB)
            _renderPasses = _pbrPasses;
        else
            _renderPasses = _fitmapPasses;
    }

    void Renderer::initGlobalBuffers()
    {
//Test: Update the lights once instead of in each pass
        int frames = _vkRender->getFrameOverlap();
        auto size = _lights->size();
        shared_ptr<Light> light;
        LightBufferType lightBuffer;
        for (int i = 0; i < size; i++)
        {
            SingleLightBufferType singleLight;
            light = _lights->at(i);

            auto pos = light->getPosition();
            auto specular = light->getSpecularColor();

            singleLight.LIGHT_COLOR = light->getColor();
            singleLight.LIGHT_VP = light->getProjectionMatrix() * light->getViewMatrix();
            singleLight.LIGHT_POSITION = glm::vec4(pos.x, pos.y, pos.z, 1.0f);
            singleLight.SPECULAR_COLOR = glm::vec4(specular.x, specular.y, specular.z, specular.w);

            singleLight.LIGHT_PARAMS.x = light->getBias();
            singleLight.LIGHT_PARAMS.y = light->generatesShadow() ? 1.0f : -1.0f;
            singleLight.LIGHT_PARAMS.z = light->getLightSize();

            lightBuffer.Light[i] = singleLight;
        }

        lightBuffer.LIGHT_SIZE = (float) size;
        lightBuffer.SPECULAR_POWER = 32;

        for (int frame=0; frame<frames; ++frame)
        {
            //global buffers will have only 1 descriptor
            auto globalBuffer = _vkRender->getFrameData(frame)->descManager->getGlobalBuffer(GLOBAL_BUFFER_BINDING,0);
            globalBuffer->setLightBuffer(lightBuffer);
            globalBuffer->setCamera(_camera->getPos(), 1.0);
        }
    }

    void Renderer::init() {
        _vkRender->setTextureLibrary(_texturesLib);
        _vkRender->initTextureLibrary();
        initGlobalBuffers();

        setupPassesParams();

        for (int i = 0; i < _aoPasses->size(); ++i)
        {
            _aoPasses->at(i)->pass->init();
            _aoPasses->at(i)->pass->setCamera(_camera);
        }

        for (int i = 0; i < _smPasses->size(); ++i)
        {
            _smPasses->at(i)->pass->init();
            _smPasses->at(i)->pass->setCamera(_camera);
        }


        for (int i = 0; i < _pbrPasses->size(); ++i) {
            _pbrPasses->at(i)->pass->setCamera(_camera);
            _pbrPasses->at(i)->pass->init();
        }

        for (int i = 0; i < _fitmapPasses->size(); ++i) {
            _fitmapPasses->at(i)->pass->setCamera(_camera);
            _fitmapPasses->at(i)->pass->init();
        }


    }

    //setup params for all passes
    void Renderer::setupPassesParams() {
        //TODO: if the outputsize is changed need to restart the full pipeline

        //updating the median poisson filter
        if (_medianPoissonPass != nullptr)
        {
            _medianPoissonPass->setFilterSize(_medianFilterSize);
            _medianPoissonPass->setRadius(_medianPoissonRadius);
        }

        //updating the median directional filter
        if (_medianDirPassVertical != nullptr)
            _medianDirPassVertical->setFilterSize(_medianFilterSize);

        if (_medianDirPassHorizontal != nullptr)
            _medianDirPassHorizontal->setFilterSize(_medianFilterSize);

        if (_highContrastPass != nullptr)
            _highContrastPass->setFactor(_hcFactor);

        if (_overlayBlendingPass != nullptr)
            _overlayBlendingPass->setFactor(_overlayFactor);

        if (_shadowCatcherPass != nullptr)
        {
//            _shadowCatcherPass->setLights(_lights);
//            _shadowCatcherPass->setOutputSize(_width, _height);
            _shadowCatcherPass->setCamera(_camera);
            _shadowCatcherPass->setSampling(_samplerType == "PCF" ? SM_SAMPLING_TYPE::PCF : SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        }

        //simpleBlur AO
        if (_simpleBlurAOPass != nullptr)
        {
            _simpleBlurAOPass->setFilterSize(_simpleBlurFilterSize);
            _simpleBlurAOPass->setCamera(_camera);
        }

        //AO Pass
        if (_aoPass != nullptr)
        {
            _aoPass->setRadius(_aoRadius);
            _aoPass->setupSSAO(_aoType, _aoKernelType, _aoKernelSize, _aoNormalNoiseSize);
        }

        //setting up diffuse pbr passes
        if (_diffusePBRPassCW != nullptr)
        {
            _diffusePBRPassCW->setDiffusePbrColor(_diffusePbrColor);
            _diffusePBRPassCW->setBackground(glm::vec4(1, 1, 1, 1));
            _diffusePBRPassCW->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        }

        //setting up diffuse pbr passes
        if (_diffusePBRPassCCW != nullptr)
        {
            _diffusePBRPassCCW->setDiffusePbrColor(_diffusePbrColor);
            _diffusePBRPassCCW->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        }

       //Update all params for pbr passes
        if (_pbrPassCW != nullptr)
        {
            if (_samplerType == "PCF")
                _pbrPassCW->setSampling(SM_SAMPLING_TYPE::PCF, _samplerSize);
            else
                _pbrPassCW->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);

            if (_samplerType == "PCF")
                _pbrPassCCW->setSampling(SM_SAMPLING_TYPE::PCF, _samplerSize);
            else
                _pbrPassCCW->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        }

        //setup the params for hybridPass
        if (_hybridFitmapPass != nullptr)
        {
            if (_samplerType == "PCF")
                _hybridFitmapPass->setSampling(SM_SAMPLING_TYPE::PCF, _samplerSize);
            else
                _hybridFitmapPass->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        }


        if (_hybridPBRPass != nullptr)
        {
            if (_samplerType == "PCF")
                _hybridPBRPass->setSampling(SM_SAMPLING_TYPE::PCF, _samplerSize);
            else
                _hybridPBRPass->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        }



        //shadow maps
        //TODO: if the light number changes then need to restart the pipeline
        /*for (int i = 0; i < _lights->size(); ++i)
        {
            auto sm = reinterpret_pointer_cast<ShadowMapPass>(_smPasses->at(i));
            sm->setProjections(_lights->at(i)->getViewMatrix(), _lights->at(i)->getProjectionMatrix());
        }*/

    }

    void Renderer::restartModels() {
        _restartModels = true;
        _pbrModels = make_shared<vector<shared_ptr<IModel>>>();
        _pbrModels->reserve(_models->size());
        _hybridModels = make_shared<vector<shared_ptr<IModel>>>();
        _hybridModels->reserve(_models->size());
        _interpolModels = make_shared<vector<shared_ptr<IModel>>>();
        _interpolModels->reserve(_models->size());

        for (int i = 0; i < _models->size(); i++) {
            if (_models->at(i)->getModelType() == RENDER_MODEL_TYPE::RENDER_PBR)
                _pbrModels->push_back(_models->at(i));
            else if (_models->at(i)->getModelType() == RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED)
                _hybridModels->push_back(_models->at(i));
            else if (_models->at(i)->getModelType() == RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX)
                _interpolModels->push_back(_models->at(i));
        }

        _backgroundModel = make_shared<VKModel>(_globals, false);
        _backgroundModel->buildVertexBuffer<BackgroundVertex>(backgroundVertices, backgroundVerticesAmount);
        _backgroundModel->setFacesQtty(backgroundVerticesAmount / 3);

        _skyBoxModel = make_shared<VKModel>(_globals, false);
        _skyBoxModel->buildVertexBuffer<glm::vec3>(skyBoxVertices, skyBoxVerticesAmount);
        _skyBoxModel->setFacesQtty(skyBoxVerticesAmount / 3);

        _shadowCatcherModel = make_shared<VKModel>(_globals, true);
        _shadowCatcherModel->buildVertexBuffer<glm::vec3>(shadowCatcherVertices, shadowCatcherVerticesAmount);
        _shadowCatcherModel->setFacesQtty(shadowCatcherVerticesAmount / 3);

    }

    shared_ptr<IRenderPass> Renderer::configureColorInterpolation() {
        auto ciPass = make_shared<InterpolatedColorPass>(_globals, _bufferingCount);

        for (int i = 0; i < _bufferingCount; i++)
            ciPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        //init color interpolation
        ciPass->setOutputSize(_vkRender->getSwapChain()->vkExtent.width, _vkRender->getSwapChain()->vkExtent.height);
        ciPass->setBufferingIndex(framePosition);
        ciPass->setCamera(_camera);
        ciPass->setClearScreen(true);
        ciPass->setBackground(glm::vec4(1, 1, 1, 1));
        ciPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        ciPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        ciPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            ciPass->setBufferingIndex(i);
            ciPass->initTextures(i);
        }

        return ciPass;
    }

    shared_ptr<IRenderPass> Renderer::configureDiffusePBR(const shared_ptr<IRenderPass> &prevPass,
                                                          const shared_ptr<vector<shared_ptr<RenderPassDesc>>> &shadowMaps,
                                                          const shared_ptr<IRenderPass> &ao,
                                                          bool clearScreen,
                                                          bool normalInverted,
                                                          bool useInputAsAttachment,
                                                          vk::FrontFace clockwise,
                                                          vk::PolygonMode fillMode,
                                                          vk::CullModeFlagBits cullMode) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        auto diffusePBRPass = make_shared<DiffusePBRPass>(_globals, _bufferingCount);

        for (int i = 0; i < _bufferingCount; i++)
            diffusePBRPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        //init diffuse pbr clockwise
        diffusePBRPass->setCamera(_camera);
        diffusePBRPass->setShadowMapResolution(_smWidth, _smHeight);
        diffusePBRPass->setBufferingIndex(framePosition);
        diffusePBRPass->setDiffusePbrColor(_diffusePbrColor);
        diffusePBRPass->setOutputSize(_width, _height);
        diffusePBRPass->setLights(_lights);
        diffusePBRPass->getRenderPass()->setRasterizer(clockwise, fillMode, cullMode);
        diffusePBRPass->setClearScreen(clearScreen);
        diffusePBRPass->setBackground(glm::vec4(1, 1, 1, 1));
        diffusePBRPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        diffusePBRPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        diffusePBRPass->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        diffusePBRPass->setNormalInverted(normalInverted);
        diffusePBRPass->useInputAsAttachment(useInputAsAttachment);

        if (useInputAsAttachment) {
            for (int i = 0; i < _bufferingCount; i++) {
                prevPass->setBufferingIndex(i);
                diffusePBRPass->setInput(i, prevPass->getRenderPass()->getOutput());
            }
        }

        diffusePBRPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            diffusePBRPass->setBufferingIndex(i);
            ao->setBufferingIndex(i);

            diffusePBRPass->setAO(ao->getRenderPass()->getOutput()->getColorImageView());

            //setting up the pipeline output with inputs..
            for (int j = 0; j < _lights->size(); ++j) {
                shadowMaps->at(j)->pass->setBufferingIndex(i);
                auto image = shadowMaps->at(j)->pass->getRenderPass()->getOutput()->getColorImageView();

                //init shadow map textures (none)
                shadowMaps->at(j)->pass->initTextures(i);

                //setting up the shadow map for PBR passes..
                diffusePBRPass->setShadowMap(j, image);
            }

            diffusePBRPass->initTextures(i);
        }
        return diffusePBRPass;
    }

    shared_ptr<IRenderPass> Renderer::configureHighContrast(const shared_ptr<IRenderPass> &input) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        auto highContrastPass = make_shared<HighContrastPass>(_globals, _bufferingCount, _hcFactor);
        for (int i = 0; i < _bufferingCount; i++)
            highContrastPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        //init diffuse pbr clockwise
        highContrastPass->setCamera(_camera);
        highContrastPass->setFactor(_hcFactor);
        highContrastPass->setOutputSize(_width, _height);
        highContrastPass->setBufferingIndex(framePosition);
        highContrastPass->setClearScreen(true);
        highContrastPass->setBackground(glm::vec4(1, 1, 1, 1));
        highContrastPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        highContrastPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        highContrastPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            input->setBufferingIndex(i);
            highContrastPass->setBufferingIndex(i);

            //setting up the passes pipeline
            highContrastPass->setInputTexture(input->getRenderPass()->getOutput()->getColorImageView(),
                                              input->getWidth(),
                                              input->getHeight());

            //init all textures in each pass
            highContrastPass->initTextures(i);
        }

        return highContrastPass;
    }

    //gaussian will use _ci as input..
    shared_ptr<IRenderPass>
    Renderer::configureGaussianBlur(const shared_ptr<IRenderPass> &input, GAUSS_DIRECTION direction) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        auto gaussPass = make_shared<GaussianBlurPass>(_globals, _bufferingCount, direction, _gaussKernel, _gaussRho);

        for (int i = 0; i < _bufferingCount; i++)
            gaussPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        //init gaussian horizontal
        gaussPass->setCamera(_camera);
        gaussPass->setOutputSize(input->getWidth(), input->getHeight());
        gaussPass->setBufferingIndex(framePosition);
        gaussPass->setClearScreen(true);
        gaussPass->setBackground(glm::vec4(1, 1, 1, 1));
        gaussPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        gaussPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        gaussPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            input->setBufferingIndex(i);
            gaussPass->setBufferingIndex(i);

            //setting up the passes pipeline
            gaussPass->setInputTexture(input->getRenderPass()->getOutput()->getColorImageView(),
                                       input->getWidth(),
                                       input->getHeight());

            //init all textures in each pass
            gaussPass->initTextures(i);
        }
        return gaussPass;

    }

    shared_ptr<IRenderPass> Renderer::configureDirectionalMedian(const shared_ptr<IRenderPass> &input,
                                                                 const shared_ptr<IRenderPass> &shadowMap,
                                                                 MEDIAN_FILTER_DIRECTION medianType) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        auto medianPass = make_shared<MedianDirectionPass>(_globals, _bufferingCount, medianType, _medianFilterSize);

        for (int i = 0; i < _bufferingCount; i++) {
            auto descMan = _vkRender->getFrameData(i)->descManager;
            medianPass->setDescriptorManager(i, descMan);
        }

        medianPass->setCamera(_camera);
        medianPass->setOutputSize(input->getWidth(), input->getHeight());
        medianPass->setBufferingIndex(framePosition);
        medianPass->setClearScreen(true);
        medianPass->setBackground(glm::vec4(1, 1, 1, 1));
        medianPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        medianPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        medianPass->init();

        //SQUARED MEDIAN
        for (int i = 0; i < _bufferingCount; ++i) {
            input->setBufferingIndex(i);
            shadowMap->setBufferingIndex(i);
            medianPass->setBufferingIndex(i);

            medianPass->setInputTexture(input->getRenderPass()->getOutput()->getColorImageView(),
                                        input->getWidth(),
                                        input->getHeight());

            medianPass->setShadowMapTexture(shadowMap->getRenderPass()->getOutput()->getColorImageView(),
                                            shadowMap->getWidth(),
                                            shadowMap->getHeight());

            //init all textures in each pass
            medianPass->initTextures(i);
        }

        return medianPass;
    }

    shared_ptr<IRenderPass> Renderer::configurePoissonMedian(const shared_ptr<IRenderPass> &input,
                                                             const shared_ptr<IRenderPass> &shadowMap) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};
        //POISSON
        auto medianPoisson = make_shared<MedianPoissonPass>(_globals, _bufferingCount, _medianFilterSize,
                                                            _medianPoissonRadius);

        for (int i = 0; i < _bufferingCount; i++)
            medianPoisson->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        medianPoisson->setCamera(_camera);
        medianPoisson->setOutputSize(input->getWidth(),
                                     input->getHeight());
        medianPoisson->setBufferingIndex(framePosition);
        medianPoisson->setClearScreen(true);
        medianPoisson->setBackground(glm::vec4(1, 1, 1, 1));
        medianPoisson->getRenderPass()->addPushConstant(pushConst.getPushRange());
        medianPoisson->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        medianPoisson->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            input->setBufferingIndex(i);
            shadowMap->setBufferingIndex(i);
            medianPoisson->setBufferingIndex(i);

            medianPoisson->setInputTexture(input->getRenderPass()->getOutput()->getColorImageView(),
                                           input->getWidth(),
                                           input->getHeight());

            medianPoisson->setShadowMapTexture(shadowMap->getRenderPass()->getOutput()->getColorImageView(),
                                               shadowMap->getWidth(),
                                               shadowMap->getHeight());

            //init all textures in each pass
            medianPoisson->initTextures(i);
        }
        return medianPoisson;

    }

    shared_ptr<IRenderPass> Renderer::configureMeshShadowMap() {
        ModelPushConstants pushConst{};

        _meshOnlySMPass = make_shared<ShadowMapPass>(_globals, _bufferingCount);
        for (int i = 0; i < _bufferingCount; i++)
            _meshOnlySMPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        _meshOnlySMPass->setCamera(_camera);
        _meshOnlySMPass->setBufferingIndex(_vkRender->getCurrentFramePosition());
        //TODO: setup correct width and height of shadow map (_smWidth, _smHeight)
        _meshOnlySMPass->setOutputSize(_width, _height);
        _meshOnlySMPass->setClearScreen(true);
        _meshOnlySMPass->setBackground(glm::vec4(1, 1, 1, 1));
        _meshOnlySMPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        _meshOnlySMPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        _meshOnlySMPass->init();
        return _meshOnlySMPass;
    }

    void Renderer::configureLightShadowMaps() {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        _smPasses->resize(_lights->size());
//#pragma omp parallel for
        for (int i = 0; i < _lights->size(); ++i) {
            auto pass = make_shared<ShadowMapPass>(_globals, _bufferingCount);
            pass->setOutputSize(_smWidth, _smHeight);

            for (int j = 0; j < _bufferingCount; j++)
                pass->setDescriptorManager(j, _vkRender->getFrameData(j)->descManager);

            //the passes will start from index 0
            pass->setBufferingIndex(framePosition);
            pass->setClearScreen(true);
            pass->setBackground(glm::vec4(1, 1, 1, 1));
            pass->getRenderPass()->addPushConstant(pushConst.getPushRange());
            pass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
            pass->init();

            _smPasses->at(i) = (make_shared<RenderPassDesc>(pass, RenderPassDesc::DRAW_MODEL::DRAW_ALL, "LightShadowMaps"));
        }
    }

    shared_ptr<IRenderPass> Renderer::configureAdditiveBlendFilter(const shared_ptr<IRenderPass> &A,
                                                                   const shared_ptr<IRenderPass> &inputAttachmentPass,
                                                                   bool clearScreen, bool useInputAsAttachment) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        auto additivePass = make_shared<AdditiveBlendingPass>(_globals, _bufferingCount);
        for (int i = 0; i < _bufferingCount; i++)
            additivePass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        additivePass->setOutputSize(A->getWidth(), A->getHeight());
        additivePass->setCamera(_camera);
        //setup rasterizer to None
        additivePass->getRenderPass()->setRasterizer(vk::FrontFace::eClockwise, vk::PolygonMode::eFill,
                                                     vk::CullModeFlagBits::eNone);
        additivePass->setBufferingIndex(framePosition);
        //TODO: need to be clearScreen in false to don't erase new garments
        additivePass->setClearScreen(clearScreen);
        if (useInputAsAttachment) {
            for (int i = 0; i < _bufferingCount; i++) {
                inputAttachmentPass->setBufferingIndex(i);
                additivePass->setInput(i, inputAttachmentPass->getRenderPass()->getOutput());
            }
        }
        additivePass->useInputAsAttachment(useInputAsAttachment);
        additivePass->setBackground(glm::vec4(1, 1, 1, 1));
        additivePass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        additivePass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        additivePass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            A->setBufferingIndex(i);
            additivePass->setBufferingIndex(i);

            additivePass->setInputTextureA(A->getRenderPass()->getOutput()->getColorImageView(), A->getWidth(),
                                           A->getHeight());

            //init all textures in each pass
            additivePass->initTextures(i);
        }

        return additivePass;
    }

    shared_ptr<IRenderPass> Renderer::configureOverlayBlendFilter(const shared_ptr<IRenderPass> &A,
                                                                  const shared_ptr<IRenderPass> &B) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        _overlayBlendingPass = make_shared<OverlayBlendingPass>(_globals, _bufferingCount);

        for (int i = 0; i < _bufferingCount; i++)
            _overlayBlendingPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

        _overlayBlendingPass->setFactor(_overlayFactor);
        _overlayBlendingPass->setCamera(_camera);
        _overlayBlendingPass->getRenderPass()->setScreenSize(A->getWidth(), A->getHeight());
        _overlayBlendingPass->setBufferingIndex(framePosition);
        _overlayBlendingPass->setClearScreen(true);
        _overlayBlendingPass->setBackground(glm::vec4(1, 1, 1, 1));
        _overlayBlendingPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        _overlayBlendingPass->getRenderPass()->setSwapChain(_vkRender->getSwapChain());
        _overlayBlendingPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        _overlayBlendingPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            A->setBufferingIndex(i);
            B->setBufferingIndex(i);
            _overlayBlendingPass->setBufferingIndex(i);

            _overlayBlendingPass->setInputTextureA(A->getRenderPass()->getOutput()->getColorImageView(),
                                                   A->getWidth(),
                                                   A->getHeight());

            _overlayBlendingPass->setInputTextureB(B->getRenderPass()->getOutput()->getColorImageView(),
                                                   B->getWidth(),
                                                   B->getHeight());

            //init all textures in each pass
            _overlayBlendingPass->initTextures(i);
        }

        return _overlayBlendingPass;
    }

    shared_ptr<IRenderPass> Renderer::configureAO(const shared_ptr<IRenderPass> &shadowMapPass) {
        if (_aoPass == nullptr) {
            int framePosition = _vkRender->getCurrentFramePosition();
            ModelPushConstants pushConst{};

            _aoPass = make_shared<SSAOPass>(_globals, _bufferingCount);
            _aoPass->setRadius(_aoRadius);
            _aoPass->setCamera(_camera);
            _aoPass->setupSSAO(_aoType, _aoKernelType, _aoKernelSize, _aoNormalNoiseSize);
            _aoPass->setBufferingIndex(framePosition);
            _aoPass->setOutputSize(_width, _height);
            _aoPass->setClearScreen(true);
            _aoPass->setBackground(glm::vec4(1, 1, 1, 1));
            _aoPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
            _aoPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());

            for (int i = 0; i < _bufferingCount; i++)
                _aoPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);

            _aoPass->init();

            for (int i = 0; i < _bufferingCount; i++) {
                shadowMapPass->setBufferingIndex(i);
                _aoPass->setBufferingIndex(i);

                //setting up the shadow map for AO pass
                _aoPass->setShadowMap(shadowMapPass->getRenderPass()->getOutput()->getColorImageView(), _smWidth,
                                      _smHeight);
                _aoPass->initTextures(i);
            }

        }

        return _aoPass;
    }

    shared_ptr<IRenderPass> Renderer::configureAllAOPasses() {
        _aoPasses = make_shared<vector<shared_ptr<RenderPassDesc>>>();
        _aoPasses->reserve(3);

        //configure the AO pass using the ao shadow map pass
        auto aoSMPass = configureAOShadowMap();
        _aoPasses->push_back(make_shared<RenderPassDesc>(aoSMPass, RenderPassDesc::DRAW_MODEL::DRAW_ALL, "AO SM Pass"));

        auto AO = configureAO(aoSMPass);
        _aoPasses->push_back(make_shared<RenderPassDesc>(AO, RenderPassDesc::DRAW_MODEL::DRAW_ALL, "AO Pass"));

        auto blurAO = configureSimpleBlur(AO, aoSMPass);

        _simpleBlurAOPass = reinterpret_pointer_cast<SimpleBlurPass>(blurAO);
        _aoPasses->push_back(
                make_shared<RenderPassDesc>(blurAO, RenderPassDesc::DRAW_MODEL::DRAW_ALL, "Blurring AO Pass"));
        return blurAO;
    }

    shared_ptr<IRenderPass> Renderer::configureSimpleBlur(const shared_ptr<IRenderPass> &passToBlur,
                                                          const shared_ptr<IRenderPass> &shadowMapPass,
                                                          int filterSize) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        auto simpleBlur = make_shared<SimpleBlurPass>(_globals, _bufferingCount);
        simpleBlur->setFilterSize(filterSize);
        simpleBlur->setOutputSize(passToBlur->getWidth(), passToBlur->getHeight());
        simpleBlur->setBufferingIndex(framePosition);
        simpleBlur->setClearScreen(true);
        simpleBlur->setBackground(glm::vec4(1, 1, 1, 1));
        simpleBlur->getRenderPass()->addPushConstant(pushConst.getPushRange());
        simpleBlur->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        simpleBlur->setCamera(_camera);

        for (int i = 0; i < _bufferingCount; i++)
            simpleBlur->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);
        simpleBlur->init();

        for (int i = 0; i < _bufferingCount; i++) {
            passToBlur->setBufferingIndex(i);
            shadowMapPass->setBufferingIndex(i);
            simpleBlur->setBufferingIndex(i);

            simpleBlur->setInputTexture(passToBlur->getRenderPass()->getOutput()->getColorImageView(),
                                        passToBlur->getWidth(), passToBlur->getHeight());

            simpleBlur->setShadowMap(shadowMapPass->getRenderPass()->getOutput()->getColorImageView(),
                                     _smWidth, _smHeight);
            simpleBlur->initTextures(i);
        }
        return simpleBlur;
    }

    shared_ptr<IRenderPass> Renderer::configureSimpleBlurDirWithSM(const shared_ptr<IRenderPass> &passToBlur,
                                                                   const shared_ptr<IRenderPass> &shadowMapPass,
                                                                   int filterSize,
                                                                   SIMPLE_BLUR_DIRECTION direction) {
        int framePosition = _vkRender->getCurrentFramePosition();
        ModelPushConstants pushConst{};

        auto simpleBlur = make_shared<SimpleBlurDirWithSMPass>(_globals, _bufferingCount, filterSize, direction);
        simpleBlur->setOutputSize(passToBlur->getWidth(), passToBlur->getHeight());
        simpleBlur->setBufferingIndex(framePosition);
        simpleBlur->setClearScreen(true);
        simpleBlur->setBackground(glm::vec4(1, 1, 1, 1));
        simpleBlur->getRenderPass()->addPushConstant(pushConst.getPushRange());
        simpleBlur->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        simpleBlur->setCamera(_camera);

        for (int i = 0; i < _bufferingCount; i++)
            simpleBlur->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);
        simpleBlur->init();

        for (int i = 0; i < _bufferingCount; i++) {
            passToBlur->setBufferingIndex(i);
            shadowMapPass->setBufferingIndex(i);
            simpleBlur->setBufferingIndex(i);

            simpleBlur->setInputTexture(passToBlur->getRenderPass()->getOutput()->getColorImageView(),
                                        passToBlur->getWidth(), passToBlur->getHeight());

            simpleBlur->setShadowMap(shadowMapPass->getRenderPass()->getOutput()->getColorImageView(),
                                     shadowMapPass->getWidth(), shadowMapPass->getHeight());
            simpleBlur->initTextures(i);
        }
        return simpleBlur;
    }

    shared_ptr<IRenderPass> Renderer::configureSkyBox() {
        string iblWP = _globals->getIBLWorkingPath();
        shared_ptr<vector<string>> paths = PathHelper::getIBLSkyBoxPath(iblWP);

        _skyBoxPass = make_shared<SkyBoxPass>(_globals,
                                              _bufferingCount,
                                              SCREEN_RENDER_TYPE::ONSCREEN);

        for (int i = 0; i < _bufferingCount; i++) {
            auto descMan = _vkRender->getFrameData(i)->descManager;
            _skyBoxPass->setBufferingIndex(i);
            _skyBoxPass->setDescriptorManager(i, descMan);
        }

        //first time will create the buffer config as default
        _skyBoxPass->setOutputSize(_width, _height);
        _skyBoxPass->setCamera(_camera);
        _skyBoxPass->setClearScreen(false);
        _skyBoxPass->setBackground(_backgroundColor);
        _skyBoxPass->getRenderPass()->setRasterizer(vk::FrontFace::eClockwise, vk::PolygonMode::eFill,
                                                    vk::CullModeFlagBits::eFront);
        _skyBoxPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());

        _skyBoxPass->getRenderPass()->setSwapChain(_vkRender->getSwapChain());
        _skyBoxPass->useInputAsAttachment(false);

        auto skyBoxPath = PathHelper::getIBLSkyBoxPath(iblWP);
        auto textMan = _globals->getResources()->getTextureManager();
        auto skyBoxId = StringUtils::getStringFromManyPath(skyBoxPath);
        vk::ImageView skyBoxIV;
        if (textMan->exist(skyBoxId))
            skyBoxIV = textMan->getImageView(skyBoxId);
        else
            skyBoxIV = textMan->buildCubeMapFromFiles(skyBoxPath, vk::Format::eR8G8B8A8Srgb);
        auto skyBoxImage = textMan->getImage(skyBoxId);

        auto sphericalSampCI = _factory->createSamplerCI(
                vk::Filter::eLinear,
                vk::SamplerAddressMode::eClampToEdge,
                vk::BorderColor::eFloatOpaqueWhite,
                0.0f,
                1.0f,
                0.0f,
                skyBoxImage.range.levelCount,
                vk::CompareOp::eNever);

        auto sampMan = _globals->getResources()->getSamplerManager();
        vk::Sampler sampler;
        if (sampMan->exist(sphericalSampCI))
            sampler = sampMan->get(sphericalSampCI);
        else
            sampler = sampMan->buildSampler(sphericalSampCI);
        _skyBoxPass->setSkyBoxTextures(skyBoxIV, sampler);
        _skyBoxPass->init();

        return _skyBoxPass;
    }

    void Renderer::setBackgroundRendering(shared_ptr<vector<string>> backgroundImages)
    {
        _backgroundImages = backgroundImages;
        if (backgroundImages != nullptr)
        {
            _backgroundLoaded = false;
            _backgroundEnable = true;
        }
    }

    void Renderer::restart()
    {
        _backgroundImages = nullptr;
        _shadowCatcherEnable = false;
        _hcEnabled = true;
        _iblEnable = false;
        _skyBoxEnable = false;

        //NEED TO BE EXCLUSIVE(or skybox or background)
        _backgroundEnable = false;
        _backgroundLoaded = false;
    }

    shared_ptr<IRenderPass> Renderer::configureBackground() {
        _backgroundPass = make_shared<BackgroundPass>(_globals,
                                                      _bufferingCount,
                                                      SCREEN_RENDER_TYPE::ONSCREEN);

        for (int i = 0; i < _bufferingCount; i++) {
            auto descMan = _vkRender->getFrameData(i)->descManager;
            _backgroundPass->setBufferingIndex(i);
            _backgroundPass->setDescriptorManager(i, descMan);
        }

        //first time will create the buffer config as default
        _backgroundPass->setOutputSize(_width, _height);
        _backgroundPass->setCamera(_camera);
        _backgroundPass->setClearScreen(false);
        _backgroundPass->setBackground(_backgroundColor);
        _backgroundPass->getRenderPass()->setRasterizer(vk::FrontFace::eClockwise, vk::PolygonMode::eFill,
                                                        vk::CullModeFlagBits::eFront);
        _backgroundPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());

        _backgroundPass->getRenderPass()->setSwapChain(_vkRender->getSwapChain());
        _backgroundPass->useInputAsAttachment(false);
        _backgroundPass->init();

        return _backgroundPass;
    }

    shared_ptr<IRenderPass>
    Renderer::configureShadowCatcher(const shared_ptr<vector<shared_ptr<RenderPassDesc>>> &shadowMaps) {
        ModelPushConstants pushConst{};

        _shadowCatcherPass = make_shared<ShadowCatcherPass>(_globals,
                                                            _bufferingCount,
                                                            SCREEN_RENDER_TYPE::ONSCREEN);

        for (int i = 0; i < _bufferingCount; i++) {
            auto descMan = _vkRender->getFrameData(i)->descManager;
            _shadowCatcherPass->setBufferingIndex(i);
            _shadowCatcherPass->setDescriptorManager(i, descMan);
        }

        //first time will create the buffer config as default
        _shadowCatcherPass->setOutputSize(_width, _height);
        _shadowCatcherPass->setCamera(_camera);
        _shadowCatcherPass->setClearScreen(false);
        _shadowCatcherPass->setBackground(_backgroundColor);
        _shadowCatcherPass->getRenderPass()->setRasterizer(vk::FrontFace::eClockwise, vk::PolygonMode::eFill,
                                                           vk::CullModeFlagBits::eFront);

        _shadowCatcherPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
        _shadowCatcherPass->setLights(_lights);
        _shadowCatcherPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        _shadowCatcherPass->setSampling(_samplerType == "PCF" ? SM_SAMPLING_TYPE::PCF : SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);
        _shadowCatcherPass->getRenderPass()->setSwapChain(_vkRender->getSwapChain());
        _shadowCatcherPass->useInputAsAttachment(false);
        _shadowCatcherPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            _shadowCatcherPass->setBufferingIndex(i);

            //setting up de AO for PBR passes
            _shadowCatcherPass->setShadowMapResolution(_smWidth, _smHeight);

            //setting up the pipeline output with inputs..
            for (int j = 0; j < _lights->size(); ++j) {
                shadowMaps->at(j)->pass->setBufferingIndex(i);
                auto image = shadowMaps->at(j)->pass->getRenderPass()->getOutput()->getColorImageView();

                //setting up the shadow map for PBR passes..
                _shadowCatcherPass->setShadowMap(j, image);

                //init shadow map textures (none)
                shadowMaps->at(j)->pass->initTextures(i);
            }

            _shadowCatcherPass->initTextures(i);
        }

        return _shadowCatcherPass;
    }

    shared_ptr<RenderPassDesc> Renderer::configurePBRIBL(const shared_ptr<IRenderPass> &prevPass,
                                                         const shared_ptr<vector<shared_ptr<RenderPassDesc>>> &shadowMaps,
                                                         const shared_ptr<IRenderPass> &ao,
                                                         bool clearScreen,
                                                         bool normalInverted,
                                                         vk::FrontFace clockwise,
                                                         vk::PolygonMode fillMode,
                                                         vk::CullModeFlagBits cullMode) {
        ModelPushConstants pushConst{};

        //getting managers for texture and samplers
        auto textMan = _globals->getResources()->getTextureManager();
        auto sampMan = _globals->getResources()->getSamplerManager();

        //build or get the spherical texture view
        vk::ImageView sphericalIV, irradianceIV, reflectionIV, brdfIV;
        AllocatedImage sphericalImage, irradianceImage, reflectionImage, brdfImage;
        vk::Sampler sphericalSampler, irradianceSampler, reflectionSampler, brdfSampler;

        auto wp = _globals->getIBLWorkingPath();
        auto mipPaths = PathHelper::getIBLMonteCarloPath(wp);
        auto irradiancePaths = PathHelper::getIBLIrradiancePath(wp);
        auto cubeBoxPaths = PathHelper::getIBLSkyBoxPath(wp);
        auto brdfTextPath = PathHelper::getIBLBDRFPath(wp);

        string spherical = StringUtils::getStringFromManyPath(cubeBoxPaths);
        if (textMan->exist(spherical))
            sphericalIV = textMan->getImageView(spherical);
        else
            sphericalIV = textMan->buildCubeMapFromFiles(cubeBoxPaths, vk::Format::eR8G8B8A8Srgb);

        sphericalImage = textMan->getImage(spherical);

        /***************** IRRADIANCE MAP *************************/
        //build or get the CubeMap texture view
        string irradiance = StringUtils::getStringFromManyPath(irradiancePaths);
        if (textMan->exist(irradiance))
            irradianceIV = textMan->getImageView(irradiance);
        else
            irradianceIV = textMan->buildCubeMapFromFiles(irradiancePaths, vk::Format::eR8G8B8A8Srgb);

        irradianceImage = textMan->getImage(irradiance);

        //build or get the CubeMap texture view
        string reflection = StringUtils::getStringFromManyPath(mipPaths->at(1024));
        if (textMan->exist(reflection))
            reflectionIV = textMan->getImageView(reflection);
        else
            reflectionIV = textMan->buildCubeBoxWithMipsFromFile(mipPaths, vk::Format::eR8G8B8A8Srgb);
        reflectionImage = textMan->getImage(reflection);

        if (textMan->exist(brdfTextPath))
            brdfIV = textMan->getImageView(brdfTextPath);
        else
            brdfIV = textMan->buildTextureFromFile(brdfTextPath, vk::Format::eR8G8B8A8Srgb);
        brdfImage = textMan->getImage(brdfTextPath);

        auto sphericalSampCI = _factory->createSamplerCI(
                vk::Filter::eLinear,
                vk::SamplerAddressMode::eClampToEdge,
                vk::BorderColor::eFloatOpaqueWhite,
                0.0f,
                1.0f,
                0.0f,
                sphericalImage.range.levelCount,
                vk::CompareOp::eNever);

        auto irradianceSampCI = _factory->createSamplerCI(
                vk::Filter::eLinear,
                vk::SamplerAddressMode::eClampToEdge,
                vk::BorderColor::eFloatOpaqueWhite,
                0.0f,
                1.0f,
                0.0f,
                irradianceImage.range.levelCount,
                vk::CompareOp::eNever);

        auto reflectionSampCI = _factory->createSamplerCI(
                vk::Filter::eLinear,
                vk::SamplerAddressMode::eClampToEdge,
                vk::BorderColor::eFloatOpaqueWhite,
                0.0f,
                1.0f,
                0.0f,
                reflectionImage.range.levelCount,
                vk::CompareOp::eNever);

        auto brdfSamplerCI = _factory->createSamplerCI(
                vk::Filter::eLinear,
                vk::SamplerAddressMode::eClampToEdge,
                vk::BorderColor::eFloatOpaqueWhite,
                0.0f,
                1.0f,
                0.0f,
                brdfImage.range.levelCount,
                vk::CompareOp::eNever);


        if (sampMan->exist(sphericalSampCI))
            sphericalSampler = sampMan->get(sphericalSampCI);
        else
            sphericalSampler = sampMan->buildSampler(sphericalSampCI);

        if (sampMan->exist(irradianceSampCI))
            irradianceSampler = sampMan->get(irradianceSampCI);
        else
            irradianceSampler = sampMan->buildSampler(irradianceSampCI);

        if (sampMan->exist(reflectionSampCI))
            reflectionSampler = sampMan->get(reflectionSampCI);
        else
            reflectionSampler = sampMan->buildSampler(reflectionSampCI);

        if (sampMan->exist(brdfSamplerCI))
            brdfSampler = sampMan->get(brdfSamplerCI);
        else
            brdfSampler = sampMan->buildSampler(brdfSamplerCI);

        auto iblPass = make_shared<PBRIBLPass>(_globals, _bufferingCount, _screenRenderType);

        for (int i = 0; i < _bufferingCount; i++) {
            auto descMan = _vkRender->getFrameData(i)->descManager;
            iblPass->setBufferingIndex(i);
            iblPass->setDescriptorManager(i, descMan);
        }

        iblPass->setSphericalTextures(sphericalIV, sphericalSampler);
        iblPass->setIrradianceTextures(irradianceIV, irradianceSampler);
        iblPass->setReflectionTextures(reflectionIV, reflectionSampler);
        iblPass->setBRDFTexture(brdfIV, brdfSampler);

        //first time will create the buffer config as default
        iblPass->setOutputSize(_vkRender->getSwapChain()->vkExtent.width,
                               _vkRender->getSwapChain()->vkExtent.height);

        iblPass->setLights(_lights);
        iblPass->setCamera(_camera);
        iblPass->setClearScreen(clearScreen);
        iblPass->setBackground(_backgroundColor);

        auto pbrRenderPass = iblPass->getRenderPass();
        pbrRenderPass->setRasterizer(clockwise, fillMode, cullMode);
        pbrRenderPass->addPushConstant(pushConst.getPushRange());
        pbrRenderPass->setSwapChain(_vkRender->getSwapChain());
        pbrRenderPass->setDescSetLayout(_vkRender->getDescSetsLayout());
        if (_samplerType == "PCF")
            iblPass->setSampling(SM_SAMPLING_TYPE::PCF, _samplerSize);
        else
            iblPass->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);

        iblPass->setNormalInverted(normalInverted);

        if (_screenRenderType == SCREEN_RENDER_TYPE::OFFSCREEN_MAIN) {
            //TODO:FIX IT!!!
            for (int i = 0; i < _bufferingCount; i++) {
                iblPass->setBufferingIndex(i);
                iblPass->setInput(i, prevPass->getRenderPass()->getOutput());
            }
            iblPass->useInputAsAttachment(true);
        } else {
            iblPass->getRenderPass()->setSwapChain(_vkRender->getSwapChain());
            iblPass->useInputAsAttachment(false);
        }

        iblPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            iblPass->setBufferingIndex(i);
            ao->setBufferingIndex(i);

            //setting up de AO for PBR passes
            iblPass->setAO(ao->getRenderPass()->getOutput()->getColorImageView());
            iblPass->setShadowMapResolution(_smWidth, _smHeight);

            //setting up the pipeline output with inputs..
            for (int j = 0; j < _lights->size(); ++j) {
                shadowMaps->at(j)->pass->setBufferingIndex(i);
                auto image = shadowMaps->at(j)->pass->getRenderPass()->getOutput()->getColorImageView();

                //setting up the shadow map for PBR passes..
                iblPass->setShadowMap(j, image);

                //init shadow map textures (none)
                shadowMaps->at(j)->pass->initTextures(i);
            }

            iblPass->initTextures(i);
        }

        return make_shared<RenderPassDesc>(iblPass, RenderPassDesc::DRAW_MODEL::DRAW_PBR, "PBR PASS");
    }

    shared_ptr<IRenderPass> Renderer::configureAOShadowMap() {
        if (_aoSMPass == nullptr) {
            int framePosition = _vkRender->getCurrentFramePosition();
            ModelPushConstants pushConst{};

            _aoSMPass = make_shared<ShadowMapPass>(_globals, _bufferingCount);
            _aoSMPass->setOutputSize(_width, _height);
            _aoSMPass->setBufferingIndex(framePosition);
            _aoSMPass->setClearScreen(true);
            _aoSMPass->setBackground(glm::vec4(1, 1, 1, 1));
            _aoSMPass->getRenderPass()->addPushConstant(pushConst.getPushRange());
            _aoSMPass->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());

            for (int i = 0; i < _bufferingCount; i++)
                _aoSMPass->setDescriptorManager(i, _vkRender->getFrameData(i)->descManager);
            _aoSMPass->init();
        }
        return _aoSMPass;
    }

    void Renderer::configureFitmapPipeline() {
        _fitmapPasses = make_shared<vector<shared_ptr<RenderPassDesc>>>();
        _fitmapPasses->reserve(10);
        /***************************** START PIPELINE A *******************************/
        /*auto aoSMPass = configureAOShadowMap();
        _fitmapPasses->push_back(make_shared<RenderPassDesc>(aoSMPass, RenderPassDesc::DRAW_MODEL::DRAW_ALL, "AO SM Pass"));

        //configure the AO pass using the ao shadow map pass
        auto AO = configureAO(aoSMPass);
        _fitmapPasses->push_back(make_shared<RenderPassDesc>(AO, RenderPassDesc::DRAW_MODEL::DRAW_ALL, "AO Pass"));

        auto blurAO = configureSimpleBlur(AO , aoSMPass);
        _fitmapPasses->push_back(make_shared<RenderPassDesc>(blurAO, RenderPassDesc::DRAW_MODEL::DRAW_ALL, "Blurring AO Pass"));
*/
        auto blurAO = _aoPasses->at(_aoPasses->size() - 1)->pass;
        auto meshOnlyShadowMap = configureMeshShadowMap();
        _fitmapPasses->push_back(
                make_shared<RenderPassDesc>(meshOnlyShadowMap, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                            "Mesh Only SM"));
        _startInterpolIdx = _fitmapPasses->size() - 1;

        //****************************************** BEGIN A PIPELINE *******************************************/
        shared_ptr<IRenderPass> passA = configureColorInterpolation();
        _fitmapPasses->push_back(make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                             "Color Interpolation Pass"));

        if (_gaussEnabled) {
//            passA = configureSimpleBlur(passA, aoSMPass, _gaussKernel);
//            _fitmapPasses->push_back(make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION, "Gaussian Blur Pass"));

            passA = configureSimpleBlurDirWithSM(passA, meshOnlyShadowMap, _gaussKernel, SB_DIR_HORIZONTAL);
            _fitmapPasses->push_back(make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                                 "Simple Blur HORIZONTAL"));

            passA = configureSimpleBlurDirWithSM(passA, meshOnlyShadowMap, _gaussKernel, SB_DIR_VERTICAL);
            _fitmapPasses->push_back(make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                                 "Simple Blur HORIZONTAL"));


            /*passA = configureGaussianBlur(passA, GAUSS_DIRECTION::HORIZONTAL);
            _renderPasses->push_back(make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION, "Gaussian Horizontal Pass"));

            passA = configureGaussianBlur(passA, GAUSS_DIRECTION::VERTICAL);
            _renderPasses->push_back(make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION, "Gaussian Vertical Pass"));*/
        }

        if (_medianEnabled) {

            if (_aoMedianFilterType == MEDIAN_FILTER_TYPE_DEFS::MEDIAN_MULTIPASS_SQUARED) {
                passA = configureDirectionalMedian(passA, meshOnlyShadowMap, MEDIAN_HORIZONTAL);

                //saving the pointer to the directional median
                _medianDirPassHorizontal = reinterpret_pointer_cast<MedianDirectionPass>(passA);
                _fitmapPasses->push_back(
                        make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                    "Median Horizontal Pass"));

                passA = configureDirectionalMedian(passA, meshOnlyShadowMap, MEDIAN_VERTICAL);

                //saving the pointer to the directional median
                _medianDirPassVertical = reinterpret_pointer_cast<MedianDirectionPass>(passA);

                _fitmapPasses->push_back(
                        make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                    "Median Vertical Pass"));
            } else {
                passA = configurePoissonMedian(passA, meshOnlyShadowMap);

                //saving the pointer to the poisson median
                _medianPoissonPass = reinterpret_pointer_cast<MedianPoissonPass>(passA);
                _fitmapPasses->push_back(
                        make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                    "Median Poisson"));
            }
        }
        auto beforeAdditive = passA;
        passA = configureAdditiveBlendFilter(passA, meshOnlyShadowMap);
        _fitmapPasses->push_back(
                make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION, "AdditiveClear"));
        _additiveClearIdx = _fitmapPasses->size() - 1;

        passA = configureAdditiveBlendFilter(beforeAdditive, passA, false, true);
        _fitmapPasses->push_back(
                make_shared<RenderPassDesc>(passA, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION, "AdditiveNotClear"));
        _additiveNotClearIdx = _fitmapPasses->size() - 1;
        /***************************** END PIPELINE A *******************************/

        /***************************** START PIPELINE B *******************************/

        //B operand
        shared_ptr<IRenderPass> passB = configureDiffusePBR(nullptr, _smPasses, blurAO);

        //saving the pointer to the diffusePBR
        _diffusePBRPassCW = reinterpret_pointer_cast<DiffusePBRPass>(passB);

        _fitmapPasses->push_back(
                make_shared<RenderPassDesc>(passB, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                            "DiffusePBRClockWise"));
        _diffusePassIdx = _fitmapPasses->size() - 1;

        passB = configureDiffusePBR(passB, _smPasses, blurAO, false, true, true,
                                    vk::FrontFace::eCounterClockwise, vk::PolygonMode::eFill,
                                    vk::CullModeFlagBits::eFront);

        //saving the pointer to the diffusePBR
        _diffusePBRPassCCW = reinterpret_pointer_cast<DiffusePBRPass>(passB);

        _fitmapPasses->push_back(
                make_shared<RenderPassDesc>(passB, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                            "Diffuse PBR Counter ClockWise"));

        if (_hcEnabled) {
            passB = configureHighContrast(passB);

            //saving the pointer to the High Contrast
            _highContrastPass = reinterpret_pointer_cast<HighContrastPass>(passB);
            _fitmapPasses->push_back(make_shared<RenderPassDesc>(passB, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                                 "High Contrast Pass"));
        }

        auto pass = configureOverlayBlendFilter(passB, passA);

        //saving the pointer to the Overlay Blending Pass
        _overlayBlendingPass = reinterpret_pointer_cast<OverlayBlendingPass>(passB);

        _fitmapPasses->push_back(make_shared<RenderPassDesc>(pass, RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION,
                                                             "Overlay Blending Pass"));
        _endInterpolIdx = _fitmapPasses->size() - 1;

        auto hybrid = configureHybridPass(pass, _smPasses, blurAO);

        //saving the pointer to the Hybrid Pass
        _hybridFitmapPass = reinterpret_pointer_cast<HybridPBRPass>(hybrid);
        _fitmapPasses->push_back(
                make_shared<RenderPassDesc>(hybrid, RenderPassDesc::DRAW_MODEL::DRAW_HYBRID, "Hybrid PBR Pass"));
        /***************************** END PIPELINE B *******************************/
    }

    shared_ptr<IRenderPass> Renderer::configureHybridPass(const shared_ptr<IRenderPass> &prevPass,
                                                          const shared_ptr<vector<shared_ptr<RenderPassDesc>>> &shadowMaps,
                                                          const shared_ptr<IRenderPass> &ao) {
        ModelPushConstants pushConst{};

        shared_ptr<HybridPBRPass> hybridPBR = make_shared<HybridPBRPass>(_globals,
                                                                         _bufferingCount,
                                                                         SCREEN_RENDER_TYPE::ONSCREEN);
        for (int i = 0; i < _bufferingCount; i++) {
            auto descMan = _vkRender->getFrameData(i)->descManager;
            hybridPBR->setBufferingIndex(i);
            hybridPBR->setDescriptorManager(i, descMan);
        }

        //first time will create the buffer config as default
        hybridPBR->setOutputSize(_width, _height);
        hybridPBR->setLights(_lights);
        hybridPBR->setCamera(_camera);
        hybridPBR->setShadowMapResolution(_smWidth, _smHeight);
        hybridPBR->setClearScreen(false);
        hybridPBR->setBackground(_backgroundColor);
        hybridPBR->getRenderPass()->setRasterizer(vk::FrontFace::eClockwise, vk::PolygonMode::eFill,
                                                  vk::CullModeFlagBits::eFront);
        hybridPBR->getRenderPass()->addPushConstant(pushConst.getPushRange());
        hybridPBR->getRenderPass()->setDescSetLayout(_vkRender->getDescSetsLayout());
        if (_samplerType == "PCF")
            hybridPBR->setSampling(SM_SAMPLING_TYPE::PCF, _samplerSize);
        else
            hybridPBR->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);

        hybridPBR->setNormalInverted(false);

        if (_screenRenderType == SCREEN_RENDER_TYPE::OFFSCREEN_MAIN) {
            for (int i = 0; i < _bufferingCount; i++)
            {
                hybridPBR->setBufferingIndex(i);
                hybridPBR->setInput(i, prevPass->getRenderPass()->getOutput());
            }
            hybridPBR->useInputAsAttachment(true);
        }
        else
        {
            hybridPBR->getRenderPass()->setSwapChain(_vkRender->getSwapChain());
            hybridPBR->useInputAsAttachment(false);
        }

        hybridPBR->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            hybridPBR->setBufferingIndex(i);
            ao->setBufferingIndex(i);

            //setting up de AO for PBR passes
            hybridPBR->setAO(ao->getRenderPass()->getOutput()->getColorImageView());

            hybridPBR->setShadowMapResolution(_smWidth, _smHeight);

            //setting up the pipeline output with inputs..
            for (int j = 0; j < _lights->size(); ++j) {
                shadowMaps->at(j)->pass->setBufferingIndex(i);
                auto image = shadowMaps->at(j)->pass->getRenderPass()->getOutput()->getColorImageView();

                //setting up the shadow map for PBR passes..
                hybridPBR->setShadowMap(j, image);
            }

            hybridPBR->initTextures(i);
        }

        return hybridPBR;
    }

    shared_ptr<RenderPassDesc> Renderer::configurePBRPass(const shared_ptr<IRenderPass> &prevPass,
                                                          const shared_ptr<vector<shared_ptr<RenderPassDesc>>> &shadowMaps,
                                                          const shared_ptr<IRenderPass> &ao,
                                                          bool clearScreen,
                                                          bool normalInverted,
                                                          vk::FrontFace clockwise,
                                                          vk::PolygonMode fillMode,
                                                          vk::CullModeFlagBits cullMode) {
        ModelPushConstants pushConst{};

        auto pbrPass = make_shared<PBRPass>(_globals, _bufferingCount, _screenRenderType);

        for (int i = 0; i < _bufferingCount; i++) {
            auto descMan = _vkRender->getFrameData(i)->descManager;
            pbrPass->setBufferingIndex(i);
            pbrPass->setDescriptorManager(i, descMan);
        }

        //first time will create the buffer config as default
        pbrPass->setOutputSize(_vkRender->getSwapChain()->vkExtent.width,
                               _vkRender->getSwapChain()->vkExtent.height);
        pbrPass->setLights(_lights);
        pbrPass->setCamera(_camera);
        pbrPass->setClearScreen(clearScreen);
        pbrPass->setBackground(_backgroundColor);

        auto pbrRenderPass = pbrPass->getRenderPass();
        pbrRenderPass->setRasterizer(clockwise, fillMode, cullMode);
        pbrRenderPass->addPushConstant(pushConst.getPushRange());
        pbrRenderPass->setSwapChain(_vkRender->getSwapChain());
        pbrRenderPass->setDescSetLayout(_vkRender->getDescSetsLayout());
        if (_samplerType == "PCF")
            pbrPass->setSampling(SM_SAMPLING_TYPE::PCF, _samplerSize);
        else
            pbrPass->setSampling(SM_SAMPLING_TYPE::POISSON_DISK, _samplerSize);

        pbrPass->setNormalInverted(normalInverted);

        if (_screenRenderType == SCREEN_RENDER_TYPE::OFFSCREEN_MAIN)
        {
            for (int i = 0; i < _bufferingCount; i++)
            {
                pbrPass->setBufferingIndex(i);
                pbrPass->setInput(i, prevPass->getRenderPass()->getOutput());
            }

            pbrPass->useInputAsAttachment(true);
        }
        else
        {
            pbrPass->getRenderPass()->setSwapChain(_vkRender->getSwapChain());
            pbrPass->useInputAsAttachment(false);
        }

        pbrPass->init();

        for (int i = 0; i < _bufferingCount; ++i) {
            pbrPass->setBufferingIndex(i);
            ao->setBufferingIndex(i);

            //setting up de AO for PBR passes
            pbrPass->setAO(ao->getRenderPass()->getOutput()->getColorImageView());
            pbrPass->setShadowMapResolution(_smWidth, _smHeight);

            //setting up the pipeline output with inputs..
            for (int j = 0; j < _lights->size(); ++j) {
                shadowMaps->at(j)->pass->setBufferingIndex(i);
                auto image = shadowMaps->at(j)->pass->getRenderPass()->getOutput()->getDepthImageView();

                //setting up the shadow map for PBR passes..
                pbrPass->setShadowMap(j, image);

                //init shadow map textures (none)
                shadowMaps->at(j)->pass->initTextures(i);
            }

            pbrPass->initTextures(i);
        }

        return make_shared<RenderPassDesc>(pbrPass, RenderPassDesc::DRAW_MODEL::DRAW_PBR, "PBR PASS");

    }

    void Renderer::updatePasses(const shared_ptr<FrameData> &frameData) {
        auto bufferingIdx = _vkRender->getCurrentFramePosition();
        int size = _renderPasses->size();

        //global buffer will be only 1 for now..
        auto global = frameData->descManager->getGlobalBuffer(GLOBAL_BUFFER_BINDING, 0);
        global->setRenderParamsBuffer(_renderParams);

        if (_skyBoxEnable) {
            _skyBoxPass->setBufferingIndex(bufferingIdx);
            if (_skyBoxPass->getScreenRenderType() == SCREEN_RENDER_TYPE::ONSCREEN) {
                _skyBoxPass->getRenderPass()->setSwapChainIndex(_vkRender->getCurrentSwapchainIndex());
                _skyBoxPass->getRenderPass()->setSwapChainFrameBuffer(_vkRender->getCurrentSwapchainFB());
            }
            _skyBoxPass->setWorld(_worldMatrixDefault);
            _skyBoxPass->update();
        }

        if (_backgroundEnable) {
            _backgroundPass->setBufferingIndex(bufferingIdx);
            if (_backgroundPass->getScreenRenderType() == SCREEN_RENDER_TYPE::ONSCREEN) {
                _backgroundPass->getRenderPass()->setSwapChainIndex(_vkRender->getCurrentSwapchainIndex());
                _backgroundPass->getRenderPass()->setSwapChainFrameBuffer(_vkRender->getCurrentSwapchainFB());
            }

            if (!_backgroundLoaded) {
                _backgroundLoaded = true;
                //getting the path of the first background image
                auto backgroundPath = PathHelper::getAbsolute(_backgroundImages->at(0));
                auto textMan = _globals->getResources()->getTextureManager();

                int size = _backgroundImages->size();

                shared_ptr<vector<vk::ImageView>> backgroundIV = make_shared<vector<vk::ImageView>>();
                backgroundIV->reserve(size);
                //build the background images
                for (int i = 0; i < size; ++i) {
                    vk::ImageView backgIV;
                    auto backgroundId = _backgroundImages->at(i);
                    if (textMan->exist(backgroundId))
                        backgIV = textMan->getImageView(backgroundId);
                    else
                        backgIV = textMan->buildTextureFromFile(backgroundId, vk::Format::eR8G8B8A8Srgb);

                    backgroundIV->push_back(backgIV);
                    //don't know if needed
                    //auto backImage = textMan->getImage(backgroundId);
                }

                //sampler for albedo
                auto albedoSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eRepeat);
                vk::Sampler albedoSampler;
                auto sampMan = _globals->getResources()->getSamplerManager();
                if (sampMan->exist(albedoSampCI))
                    albedoSampler = sampMan->get(albedoSampCI);
                else
                    albedoSampler = sampMan->buildSampler(albedoSampCI);

                _backgroundPass->setTextures(backgroundIV, albedoSampler);
            }

            _backgroundPass->update();
            _backgroundPass->changeBackground();
        }

        for (int i = 0; i < size; ++i)
            _renderPasses->at(i)->pass->setBufferingIndex(bufferingIdx);

        /**/
        /*for (int i=0; i< size; i++)
            _renderPasses->at(i)->pass->setCamera(_camera);*/

//        setupPassesParams();
        /**/

        //Pass for AO shadow map

        _aoSMPass->setProjections(_camera->getView(), _camera->getProjection());
        for (auto &aoPass: *_aoPasses)
        {
            auto pass = aoPass->pass;
            pass->setBufferingIndex(bufferingIdx);
            pass->update();
        }

        /*passes for shadow maps*/
        for (int i = 0; i < _lights->size(); ++i)
        {
            shared_ptr<ShadowMapPass> pass = reinterpret_pointer_cast<ShadowMapPass>(_smPasses->at(i)->pass);
            pass->setBufferingIndex(bufferingIdx);
            pass->setProjections(_lights->at(i)->getViewMatrix(), _lights->at(i)->getProjectionMatrix());
            pass->update();
        }

		_meshOnlySMPass->setBufferingIndex(bufferingIdx);
        _meshOnlySMPass->setProjections(_camera->getView(), _camera->getProjection());
        _meshOnlySMPass->update();

        shared_ptr<IRenderPass> pass;
        for (int i = 0; i < size; ++i)
        {
            pass = _renderPasses->at(i)->pass;
            if (pass->getScreenRenderType() == SCREEN_RENDER_TYPE::ONSCREEN)
            {
                pass->getRenderPass()->setSwapChainIndex(_vkRender->getCurrentSwapchainIndex());
                pass->getRenderPass()->setSwapChainFrameBuffer(_vkRender->getCurrentSwapchainFB());
            }
            pass->update();
        }

        if (_shadowCatcherEnable) {
            _shadowCatcherPass->setBufferingIndex(bufferingIdx);
            if (_shadowCatcherPass->getScreenRenderType() == SCREEN_RENDER_TYPE::ONSCREEN) {
                _shadowCatcherPass->getRenderPass()->setSwapChainIndex(_vkRender->getCurrentSwapchainIndex());
                _shadowCatcherPass->getRenderPass()->setSwapChainFrameBuffer(_vkRender->getCurrentSwapchainFB());
            }
            _shadowCatcherModel->updateViewWorld(_worldMatrixDefault);
            _shadowCatcherPass->setWorld(_worldMatrixDefault);
            _shadowCatcherPass->update();
        }


        //update all descriptor sets
        frameData->descManager->update();
    }

    void Renderer::drawPass(const shared_ptr<RenderPassDesc> &renderPass) {
        if (existModels(renderPass->modelToDraw)) {
            _vkRender->registerPass(renderPass->pass);
            _vkRender->beginPass();
            switch (renderPass->modelToDraw) {
                case RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION:
                    drawInterpolModels();
                    break;

                case RenderPassDesc::DRAW_MODEL::DRAW_ALL:
                    drawAllModels();
                    break;

                case RenderPassDesc::DRAW_MODEL::DRAW_HYBRID:
                    drawHybridModels();
                    break;

                case RenderPassDesc::DRAW_MODEL::DRAW_PBR:
                    drawPBRModels();
                    break;
            }
            _vkRender->endPass();
        }
    }

    vk::Image Renderer::renderAll(const shared_ptr<FrameData> &frameData) {
        updatePasses(frameData);

        int size = _renderPasses->size();

        //draw shadow map passes
        for (auto &i: *_smPasses)
            drawPass(i);

        for (auto &i: *_aoPasses)
            drawPass(i);

        if (_rendererType == RENDERER_TYPE::RENDERER_PRB) {
            for (int i = 0; i < size; ++i)
                drawPass(_renderPasses->at(i));
        } else
            //customized way to render the color interpolation
        if (_rendererType == RENDERER_TYPE::RENDERER_COLOR_INTERPOLATION) {
            int idx;
            //draw all previous passes
            for (idx = 0; idx < _startInterpolIdx; ++idx)
                drawPass(_renderPasses->at(idx));

            for (int i = 0; i < _cumulativeElementSum->size() - 1; ++i) {
                for (int j = idx; j < _diffusePassIdx; ++j) {
                    if (i == 0) {
                        if (j == _additiveNotClearIdx)
                            continue;
                    } else {
                        if (j == _additiveClearIdx)
                            continue;
                    }

                    _vkRender->registerPass(_renderPasses->at(j)->pass);
                    _vkRender->beginPass();
                    drawInterpolModels(i);
                    _vkRender->endPass();
                }
            }
            for (int i = _diffusePassIdx; i < size; ++i)
                drawPass(_renderPasses->at(i));

        }

        if (_backgroundEnable) {
            _vkRender->registerPass(_backgroundPass);
            _vkRender->beginPass();
            drawBackground();
            _vkRender->endPass();
        }

        auto renderPass = _renderPasses->at(_renderPasses->size() - 1)->pass;

        if (_skyBoxEnable) {
            _vkRender->registerPass(_skyBoxPass);
            _vkRender->beginPass();
            drawSkyBox();
            _vkRender->endPass();
        }

        if (_shadowCatcherEnable) {
            _vkRender->registerPass(_shadowCatcherPass);
            _vkRender->beginPass();
            drawShadowCatcherModels();
            _vkRender->endPass();
        }

        /** TEST HDR BACKGROUND **/
//        _vkRender->registerPass(_skyBoxHDRPass);
//        _vkRender->beginPass();
//        drawSkyBox();
//        _vkRender->endPass();

        return renderPass->getRenderPass()->getOutput()->getColorImage();
    }

    void Renderer::configurePBRPipeline() {
        _pbrPasses = make_shared<vector<shared_ptr<RenderPassDesc>>>();
        _pbrPasses->reserve(10);

        ModelPushConstants pushConst{};

        auto blurAO = _aoPasses->at(_aoPasses->size() - 1)->pass;

        auto pbrClockWise = configurePBRPass(nullptr, _smPasses, blurAO, true, false);
        auto pbrCClockWise = configurePBRPass(nullptr, _smPasses, blurAO, false, true,
                                              vk::FrontFace::eCounterClockwise,
                                              vk::PolygonMode::eFill,
                                              vk::CullModeFlagBits::eFront);
        _pbrPasses->push_back(pbrClockWise);
        _pbrPasses->push_back(pbrCClockWise);

        //saving the pbr passes
        _pbrPassCW = reinterpret_pointer_cast<PBRPass>(pbrClockWise->pass);
        _pbrPassCCW = reinterpret_pointer_cast<PBRPass>(pbrCClockWise->pass);

        auto hybrid = configureHybridPass(pbrCClockWise->pass, _smPasses, blurAO);

        //hybrid pass used for avatar...
        _hybridPBRPass = reinterpret_pointer_cast<HybridPBRPass>(hybrid);
        _pbrPasses->push_back(
                make_shared<RenderPassDesc>(hybrid, RenderPassDesc::DRAW_MODEL::DRAW_HYBRID, "Hybrid PBR Pass"));
    }

    void Renderer::configureIBLPipeline() {
        _pbrPasses = make_shared<vector<shared_ptr<RenderPassDesc>>>();
        _pbrPasses->reserve(5);

        ModelPushConstants pushConst{};

        auto blurAO = _aoPasses->at(_aoPasses->size() - 1)->pass;
        auto pbrClockWise = configurePBRIBL(nullptr, _smPasses, blurAO, true, false);
        auto pbrCClockWise = configurePBRIBL(nullptr, _smPasses, blurAO, false, true,
                                             vk::FrontFace::eCounterClockwise,
                                             vk::PolygonMode::eFill,
                                             vk::CullModeFlagBits::eFront);
        _pbrPasses->push_back(pbrClockWise);
        _pbrPasses->push_back(pbrCClockWise);

        auto hybrid = configureHybridPass(pbrCClockWise->pass, _smPasses, blurAO);
        _pbrPasses->push_back(
                make_shared<RenderPassDesc>(hybrid, RenderPassDesc::DRAW_MODEL::DRAW_HYBRID, "Hybrid PBR Pass"));
    }

    void Renderer::setRendererType(RENDERER_TYPE rendererType) {
        _rendererType = rendererType;
        _changedRendererType = true;

        if (_changedRendererType)
            restartModels();

        if (_rendererType == RENDERER_TYPE::RENDERER_PRB)
            _renderPasses = _pbrPasses;
        else
            _renderPasses = _fitmapPasses;

    }

    void Renderer::setIBLRendering(bool iblEnable) {
        _iblEnable = iblEnable;
    }

    void Renderer::setSkyBoxRendering(bool skyBoxEnable) {
        _skyBoxEnable = skyBoxEnable;
    }

    void Renderer::setShadowCatcherRendering(bool shadowCatcherEnable) {
        _shadowCatcherEnable = shadowCatcherEnable;
    }

    void Renderer::setMedianFilter(bool enabled, MEDIAN_FILTER_TYPE_DEFS type, int filterSize, float poissonRadius) {
        _medianFilterSize = filterSize;
        _medianEnabled = enabled;
        _aoMedianFilterType = type;
        _medianPoissonRadius = poissonRadius;
    }

    void Renderer::setShadowMapSize(int width, int height) {
        _smHeight = height;
        _smWidth = width;
    }

    void Renderer::setDiffusePBRColor(glm::vec4 albedoColor) {
        _diffusePbrColor = albedoColor;
    }

    void Renderer::setHighContrastFactor(bool enabled, float factor) {
        _hcFactor = factor;
        _hcEnabled = enabled;
    }

    void Renderer::setOverlayFactor(float factor) {
        _overlayFactor = factor;
    }

    void Renderer::setGaussianBlurKernel(bool enabled, int kernelSize, float rho) {
        _gaussEnabled = enabled;
        _gaussKernel = kernelSize;
        _gaussRho = rho;
    }

    void Renderer::setAmountMeshes(shared_ptr<vector<int>> cumulativeElementSum) {
        _cumulativeElementSum = cumulativeElementSum;
    }

    void Renderer::setAOParams(const string &type, int kernelSize, float radius) {
        int t = -1;
        if (type == "HEMISPHERE_SSAO")
            t = SSAO_TYPE::HEMISPHERE_SSAO;
        else if (type == "SPHERE_SSAO")
            t = SSAO_TYPE::SPHERE_SSAO;

        if (t == -1)
            throw runtime_error("Error: no SSAO type match");

        _aoRadius = radius;
        _aoKernelSize = kernelSize;
        _aoType = (SSAO_TYPE) t;
    }

    void Renderer::drawPBRModels() {
        int size = _pbrModels->size();
        for (int i = 0; i < size; ++i)
            _vkRender->draw(_pbrModels->at(i)->getModel());
    }

    void Renderer::drawHybridModels() {
        int size = _hybridModels->size();
        for (int i = 0; i < size; ++i)
            _vkRender->draw(_hybridModels->at(i)->getModel());
    }

    void Renderer::drawInterpolModels(int meshIdx) {
        int start = _cumulativeElementSum->at(meshIdx);
        int end = _cumulativeElementSum->at(meshIdx + 1);
        for (int i = start; i < end; ++i)
            if (_models->at(i)->getModelType() == RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX)
                _vkRender->draw(_models->at(i)->getModel());
    }

    void Renderer::drawInterpolModels() {
        int size = _interpolModels->size();
        for (int i = 0; i < size; ++i)
            _vkRender->draw(_interpolModels->at(i)->getModel());
    }

    void Renderer::drawAllModels() {
        drawInterpolModels();
        drawHybridModels();
        drawPBRModels();
    }

    void Renderer::drawSkyBox() {
        _vkRender->draw(_skyBoxModel);
    }

    void Renderer::drawShadowCatcherModels()
    {
        if (_shadowCatcherEnable)
            _vkRender->draw(_shadowCatcherModel);
    }

    void Renderer::drawBackground() {
        _vkRender->draw(_backgroundModel);
    }

    void Renderer::render() {
        auto frameData = _vkRender->getCurrentFrame();

        //global buffer will be only 1 for now..
        auto global = frameData->descManager->getGlobalBuffer(GLOBAL_BUFFER_BINDING, 0);
        global->setRenderParamsBuffer(_renderParams);

        vk::ImageLayout startLayout = vk::ImageLayout::ePresentSrcKHR;

        if (_rendererType == RENDERER_PRB)
            _renderPasses = _pbrPasses;
        else
            _renderPasses = _fitmapPasses;
        vk::Image imageToCopy = renderAll(frameData);

        if (_recordImages) {
            if (_screenRenderType == SCREEN_RENDER_TYPE::OFFSCREEN_MAIN)
                startLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
            else
                imageToCopy = _vkRender->getCurrentSwapchainImage();

            copySwapChainResultImage(frameData, imageToCopy, _width, _height, startLayout);
        }
    }

    void Renderer::copySwapChainResultImage(const shared_ptr<FrameData> &frameData,
                                            vk::Image srcImage,
                                            int width,
                                            int height,
                                            vk::ImageLayout startLayout) {
        vk::ImageCreateInfo dstImageCI;
        dstImageCI.imageType = vk::ImageType::e2D;
        dstImageCI.format = vk::Format::eR8G8B8A8Unorm;
        dstImageCI.extent.width = width;
        dstImageCI.extent.height = height;
        dstImageCI.extent.depth = 1;
        dstImageCI.arrayLayers = 1;
        dstImageCI.mipLevels = 1;
        dstImageCI.initialLayout = vk::ImageLayout::eUndefined;
        dstImageCI.samples = vk::SampleCountFlagBits::e1;
        dstImageCI.samples = vk::SampleCountFlagBits::e1;
        dstImageCI.tiling = vk::ImageTiling::eLinear;
        dstImageCI.usage = vk::ImageUsageFlagBits::eTransferDst;

        //will allocate the memory but the memory will not be queued for release
        //instead will be release after convert to MemoryExport type..
        shared_ptr<AllocatedImage> dstImage = _factory->allocateImagePtr(dstImageCI, VMA_MEMORY_USAGE_GPU_TO_CPU,
                                                                         false);

        vk::ImageMemoryBarrier dstImageBarrier = {};
        dstImageBarrier.image = dstImage->vkImage;
        dstImageBarrier.oldLayout = vk::ImageLayout::eUndefined;
        dstImageBarrier.newLayout = vk::ImageLayout::eTransferDstOptimal;
        dstImageBarrier.dstAccessMask = vk::AccessFlagBits::eTransferWrite;
        dstImageBarrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};

        //creating a barrier to transfer the dst image to a state ready to copy in
        _vkRender->bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                    vk::PipelineStageFlagBits::eTransfer,
                                    vk::DependencyFlagBits::eByRegion,
                                    dstImageBarrier);

        vk::ImageMemoryBarrier srcImageBarrier = {};
        srcImageBarrier.image = srcImage;
        srcImageBarrier.oldLayout = startLayout;
        srcImageBarrier.newLayout = vk::ImageLayout::eTransferSrcOptimal;
        srcImageBarrier.srcAccessMask = vk::AccessFlagBits::eMemoryRead;
        srcImageBarrier.dstAccessMask = vk::AccessFlagBits::eTransferRead;
        srcImageBarrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};

        // Transition swapchain image from present to transfer source layout
        _vkRender->bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                    vk::PipelineStageFlagBits::eTransfer,
                                    vk::DependencyFlagBits::eByRegion,
                                    srcImageBarrier);

        bool supportsBlit = true;

        // Check blit support for source and destination
        vk::FormatProperties formatProps;

        // Check if the device supports blitting from optimal images (the swapchain images are in optimal format)
        _globals->getCore()->vkPhysicalDevice.getFormatProperties(_vkRender->getSwapChain()->vkSwapchainImageFormat,
                                                                  &formatProps);
        if (!(formatProps.optimalTilingFeatures == vk::FormatFeatureFlagBits::eBlitSrc)) {
            //std::cerr << "Device does not support blitting from optimal tiled images, using copy instead of blit!" << std::endl;
            supportsBlit = false;
        }

        // Check if the device supports blitting to linear images
        _globals->getCore()->vkPhysicalDevice.getFormatProperties(_vkRender->getSwapChain()->vkSwapchainImageFormat,
                                                                  &formatProps);
        if (!(formatProps.linearTilingFeatures == vk::FormatFeatureFlagBits::eBlitDst)) {
            //std::cerr << "Device does not support blitting to linear tiled images, using copy instead of blit!" << std::endl;
            supportsBlit = false;
        }

        // If source and destination support blit we'll blit as this also does automatic format conversion (e.g. from BGR to RGB)
        if (supportsBlit) {
            // Define the region to blit (we will blit the whole swapchain image)
            vk::Offset3D blitSize;
            blitSize.x = width;
            blitSize.y = height;
            blitSize.z = 1;

            vk::ImageBlit imageBlitRegion{};
            imageBlitRegion.srcSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
            imageBlitRegion.srcSubresource.layerCount = 1;
            imageBlitRegion.srcOffsets[1] = blitSize;
            imageBlitRegion.dstSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
            imageBlitRegion.dstSubresource.layerCount = 1;
            imageBlitRegion.dstOffsets[1] = blitSize;

            // Issue the blit command
            frameData->commandBuffer.blitImage(srcImage, vk::ImageLayout::eTransferSrcOptimal,
                                               dstImage->vkImage, vk::ImageLayout::eTransferDstOptimal,
                                               1, &imageBlitRegion, vk::Filter::eNearest);

        } else {
            // Otherwise use image copy (requires us to manually flip components)
            vk::ImageCopy imageCopyRegion{};
            imageCopyRegion.srcSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
            imageCopyRegion.srcSubresource.layerCount = 1;
            imageCopyRegion.dstSubresource.aspectMask = vk::ImageAspectFlagBits::eColor;
            imageCopyRegion.dstSubresource.layerCount = 1;
            imageCopyRegion.extent.width = width;
            imageCopyRegion.extent.height = height;
            imageCopyRegion.extent.depth = 1;

            frameData->commandBuffer.copyImage(
                    srcImage, vk::ImageLayout::eTransferSrcOptimal,
                    dstImage->vkImage, vk::ImageLayout::eTransferDstOptimal,
                    1,
                    &imageCopyRegion);
        }

        // Transition destination image to general layout, which is the required layout for mapping the image memory later on
        dstImageBarrier.image = dstImage->vkImage;
        dstImageBarrier.oldLayout = vk::ImageLayout::eTransferDstOptimal;
        dstImageBarrier.newLayout = vk::ImageLayout::eGeneral;
        dstImageBarrier.srcAccessMask = vk::AccessFlagBits::eTransferWrite;
        dstImageBarrier.dstAccessMask = vk::AccessFlagBits::eMemoryRead;
        dstImageBarrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};

        //creating a barrier to transfer the dst image to a state ready to copy in
        _vkRender->bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                    vk::PipelineStageFlagBits::eTransfer,
                                    vk::DependencyFlagBits::eByRegion,
                                    dstImageBarrier);


        // Transition back the swap chain image after the blit is done
        srcImageBarrier.image = srcImage;
        srcImageBarrier.oldLayout = vk::ImageLayout::eTransferSrcOptimal;
        srcImageBarrier.newLayout = startLayout;
        srcImageBarrier.srcAccessMask = vk::AccessFlagBits::eTransferRead;
        srcImageBarrier.dstAccessMask = vk::AccessFlagBits::eMemoryRead;
        srcImageBarrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};

        _vkRender->bindImageBarrier(vk::PipelineStageFlagBits::eTransfer,
                                    vk::PipelineStageFlagBits::eTransfer,
                                    vk::DependencyFlagBits::eByRegion,
                                    srcImageBarrier);


        shared_ptr<RecordedImageExport> recorded = make_shared<RecordedImageExport>(dstImage,
                                                                                    _vkRender->getSwapChain()->vkSwapchainImageFormat,
                                                                                    supportsBlit);
        _imagesToExport->push_back(recorded);

    }

    bool Renderer::existModels(RenderPassDesc::DRAW_MODEL drawModel) {
        switch (drawModel) {
            case RenderPassDesc::DRAW_MODEL::DRAW_HYBRID:
                return !_hybridModels->empty();

            case RenderPassDesc::DRAW_MODEL::DRAW_ALL:
                return !_models->empty();
            case RenderPassDesc::DRAW_MODEL::DRAW_INTERPOLATION:
                return !_interpolModels->empty();
            case RenderPassDesc::DRAW_MODEL::DRAW_PBR:
                return !_pbrModels->empty();
//            case RenderPassDesc::DRAW_MODEL::DRAW_FLAT:
//                return _flatModels->size() > 0;
        }
        return true;
    }

    Renderer::~Renderer() {
        _deletorQueue->flush();
    }
}