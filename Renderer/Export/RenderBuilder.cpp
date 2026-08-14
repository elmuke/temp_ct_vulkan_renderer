//
// Created by Enrique on 29/07/2021.
//

#include <Interface/RenderInterface.h>
#include "RenderBuilder.h"
namespace scraphat::render::vulkan
{
    RenderBuilder::RenderBuilder()
    {

    }

	void RenderBuilder::setRotationDegree(int degrees)
	{
		_rotationDegree = degrees;
	}

	// working directory (where the ini file and the shaders are)
	void RenderBuilder::setWorkingPath(std::string workingPath)
	{
        string wp = std::move(workingPath);
        if (wp.at(wp.size() - 1) != '/' && wp.at(wp.size() - 1) != '\\')
            wp.push_back('/');
        _workingPath = wp;
	}

	void RenderBuilder::setIniFile(std::string fileName)
	{
		_iniFile = fileName;
	}

    // List of texture CONFIG files to be loaded in render resources
    void RenderBuilder::setTextures(std::shared_ptr <std::vector<string>> texturePaths)
    {
        _texturesConfFilePath = texturePaths;
    }

    void RenderBuilder::setLogger(std::shared_ptr <spdlog::logger> logger)
    {
        _logger = logger;
    }

    void RenderBuilder::overrideIBLWorkingPath(string iblPath)
    {
        _iblOverridePath = iblPath;
        _iblOverride = true;
    }

	std::shared_ptr<IRender> RenderBuilder::buildRender()
	{
		readIniFile();
        _window = make_shared<Window>();
		_window->setWindowParams(_settings->getSettings()->windowWidth,
                                _settings->getSettings()->windowHeight,
                                "Vulkan Renderer");
		_window->initWindow();

#ifdef _DEBUG
        _builder = make_shared<VKRenderBuilder>("Vulkan Renderer", _window, true, _settings->getSettings()->hardwaredevice);
#else
        _builder = make_shared<VKRenderBuilder>("Vulkan Renderer", _window, false, _settings->getSettings()->hardwaredevice);
#endif

        _builder->build();
        _core = _builder->getVulkanCore();
        _resources = make_shared<VKResources>(_core);

        _globals = make_shared<Globals>();
        _globals->setCore(_core);
        _globals->setResources(_resources);
        _globals->setWorkingPath(_workingPath);
        if (_iblOverride)
            _globals->setIBLWorkingPath(_iblOverridePath);

        buildResources();
#ifdef VERBOSE_LOG
			_logger->info("VKDevice Created");
#endif // VERBOSE_LOG

		try
		{
            auto camSettings = _settings->getCameraSettings();

            _camera = make_shared<Camera>();
            _camera->setViewportWidth(_settings->getSettings()->windowWidth);
            _camera->setViewportHeight(_settings->getSettings()->windowHeight);
            _camera->setFarPlane(camSettings->farPlane);
            _camera->setFov(camSettings->fov);
            _camera->setPos(camSettings->positionX, camSettings->positionY, camSettings->positionZ);
            _camera->setNearPlane(camSettings->nearPlane);
            _camera->setTarget(camSettings->targetX, camSettings->targetY, camSettings->targetZ);
            _lights = _settings->getLightSettings()->getLights();
            for (int i = 0; i < _lights->size(); i++)
            {
                if (_lights->at(i)->getTarget().x == -1000.0f)
                    _lights->at(i)->setTarget(_camera->getTarget());
            }

            buildRenderer();

            _render = make_shared<RenderInterface>(_globals);
            _render->setRenderer(_renderer);
            _render->setCamera(_camera);
            _render->setLights(_lights);
            _render->setResources(_resources);
            _render->setSettings(_settings);
            _render->setIniFile(_iniFile);
            _render->setWorkingPath(_workingPath);
            _render->setRotationDegree(_rotationDegree);
            _render->setExportToMemory(true);
            _render->setShowWindow(false);
            _render->setVulkanCore(_builder->getVulkanCore());
            _render->setWindow(_window);
            _render->setLogger(_logger);

#ifdef VERBOSE_LOG
			_logger->info("Render created");
#endif // VERBOSE_LOG

		}
		catch (exception e)
		{
			_logger->error("ERROR creating RenderInterface " + *e.what());
		}

		return _render;
	}

	void RenderBuilder::readIniFile()
	{
        auto iniFullPath = PathHelper::getAbsolute(_workingPath + "//" + _iniFile);
        INIReader iniReader(iniFullPath);

        if (iniReader.ParseError() < 0)
        {
            _logger->error("RenderBuilder:: Cannot Parse ini file or not found: " + iniFullPath);
            return;
        }
        _settings = make_shared<SystemSettings>();
        _settings->readAll(iniReader);
	}

    shared_ptr<vector<ResourcesLoader::ShaderDesc>> RenderBuilder::getShaders()
    {
        shared_ptr<vector<ResourcesLoader::ShaderDesc>> _shadersPath = make_shared<vector<ResourcesLoader::ShaderDesc>>();

        string wp = _workingPath;
        if (wp.at(wp.size() - 1) != '/' && wp.at(wp.size() - 1) != '\\')
            wp.push_back('\\');

        /******************************************START SHADERS NEEDED BY THE RENDER IN RELEASE MODE(COPY&PASTE)********************************************************/
        /**********************************************SPV FILES************************************************/
        /*************!!!!!!!!!!!!!!!!!!!!!!!!THIS DOES NOT WORK FOR WINDOWS: std::filesystem::path::preferred_separator!!!!!!!!!!!!!!!!!!*************/
#ifdef WINDOWS
        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/AdditiveBlending_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/CameraPosition_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/GaussianBlur_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/HighContrast_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));


        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/InterpolatedColor_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/InterpolatedColor_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/MedianDirection_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/MediaPoisson_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/OverlayBlending_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/PBR_DIFFUSE_POISSON_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/SkyBox_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/SkyBox_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));


        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/PBR_MultiSM_PCSS_POISSON_Hybrid_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/PBR_MultiSM_POISSON64.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/PBR_IBL_MultiSM_PCSS_POISSON_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/PBR_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/PBR_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/ShadowMap_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/ShadowMap_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/SimpleBlur_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/SSAO_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/SSAO_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/ShadowCatcher_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/ShadowCatcher_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/Background_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "/Shaders/Background_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));


#else
        //FOR LINUX!!!
        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "AdditiveBlending_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "CameraPosition_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "GaussianBlur_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "HighContrast_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));


        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "InterpolatedColor_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        //setting up shaders
        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "InterpolatedColor_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "MedianDirection_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "MediaPoisson_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "OverlayBlending_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "PBR_DIFFUSE_POISSON_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "SkyBox_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "SkyBox_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));


        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "PBR_MultiSM_PCSS_POISSON_Hybrid_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "PBR_MultiSM_POISSON64.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "PBR_IBL_MultiSM_PCSS_POISSON_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "PBR_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "PBR_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "ShadowMap_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "ShadowMap_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "SimpleBlur_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "SSAO_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "SSAO_VS.vert.spv",
                                                            SHADER_TYPE::VERTEX_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));


        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "ShadowCatcher_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                    + std::filesystem::path::preferred_separator + "ShadowCatcher_VS.vert.spv",
                                                    SHADER_TYPE::VERTEX_SHADER,
                                                    ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                            + std::filesystem::path::preferred_separator + "Background_PS.frag.spv",
                                                            SHADER_TYPE::PIXEL_SHADER,
                                                            ResourcesLoader::SHADER_EXT::SHADER_SPV));

        _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + std::filesystem::path::preferred_separator + "Shaders"
                                                    + std::filesystem::path::preferred_separator + "Background_VS.vert.spv",
                                                    SHADER_TYPE::VERTEX_SHADER,
                                                    ResourcesLoader::SHADER_EXT::SHADER_SPV));

#endif
        /******************************************END SHADERS NEEDED BY THE RENDER IN RELEASE MODE(COPY&PASTE)********************************************************/

        return _shadersPath;
    }

    shared_ptr<vector<vk::SamplerCreateInfo>> RenderBuilder::getSamplers()
    {
        //create the samplers if does not exists..
        shared_ptr<vector<vk::SamplerCreateInfo>> samplers = make_shared<vector<vk::SamplerCreateInfo>>();
        samplers->reserve(10);
        auto albedoSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eRepeat);
        auto nMapSampCI = _factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eClampToBorder);
        samplers->push_back(albedoSampCI);
        samplers->push_back(nMapSampCI);

        return samplers;
    }

    shared_ptr<vector<TextureDescription>> RenderBuilder::getTextures()
    {
        //to get the textures ready to be build by using ResourcesLoader
        TextureConfigLoader textConfLoader;
        auto texturesDesc = make_shared<vector<TextureDescription>>();

        //read each texture config file and merge all textures in one array to be build
        for (int i = 0; i < _texturesConfFilePath->size(); i++)
        {
            textConfLoader.setFilename(_texturesConfFilePath->at(i));
            textConfLoader.read();
            auto texturesPath = textConfLoader.getTextures();

            //copying new textures
            for (int j = 0; j<texturesPath->size(); j++)
                texturesDesc->push_back(texturesPath->at(j));
        }

        return texturesDesc;
    }

    void RenderBuilder::buildRenderer()
    {

#ifdef LOG
        auto end = high_resolution_clock::now();
#endif
        _renderer = make_shared<Renderer>(_globals);
        _renderer->setHeight(_settings->getSettings()->windowHeight);
        _renderer->setWidth(_settings->getSettings()->windowWidth);

        auto settings = _settings->getSettings();
        auto aoSettings = _settings->getAOSettings();
        auto ciSettings = _settings->getColorInterpolationSettings();

        auto ambInt = settings->ambientIntensity;
        _renderer->setAmbientLight(ambInt, ambInt, ambInt, ambInt);

        //setting up the compression level
        _renderer->setJPGQuality(settings->jpgQuality);

        auto background = settings->background;
        _renderer->setBackgroundColor(background.x, background.y, background.z, background.w);

        _renderer->setRenderParams(settings->attenuationA, settings->attenuationB, settings->exposure,
                                     settings->ambientIntensity, settings->exposureV2);
        _renderer->setAOParams(aoSettings->type, aoSettings->kernelSize, aoSettings->radius);

        _renderer->setHighContrastFactor(ciSettings->highContrastEnabled, ciSettings->highContrastFactor);
        _renderer->setDiffusePBRColor(ciSettings->pbrDiffuseBaseColor);
        _renderer->setOverlayFactor(ciSettings->overlayFactor);
        _renderer->setGaussianBlurKernel(ciSettings->gaussEnabled, ciSettings->gaussSize, ciSettings->gaussRho);
        _renderer->setMedianFilter(ciSettings->medianEnabled, ciSettings->medianType, ciSettings->size,
                                     ciSettings->medianPoissonRadius);
        _renderer->setShadowMapSize(settings->shadowMapResolution, settings->shadowMapResolution);
        _renderer->setScreenRenderType(SCREEN_RENDER_TYPE::ONSCREEN);
        _renderer->setCamera(_camera);
        _renderer->setLights(_lights);

        //enable shadow ibl rendering
        _renderer->setIBLRendering(_settings->getSettings()->iblEnable);

        //enable shadow skybox rendering
        _renderer->setSkyBoxRendering(_settings->getSettings()->skyBoxEnable);

        //enable shadow catcher
        _renderer->setShadowCatcherRendering(_settings->getSettings()->shadowCatcherEnable);
        _renderer->initPipeline();
        
#ifdef LOG
        auto now = high_resolution_clock::now();
        if (_globals->getLogger() != nullptr)
            _globals->getLogger()->log(spdlog::level::info, "RenderBuilder::buildRender() -> time: {0:d} ms", duration_cast<milliseconds>(now - end).count());
#endif
    }

    void RenderBuilder::buildResources()
    {
        _factory = make_shared<VKFactory>(_core, false);
        //don't save resource destructor..
        //will be a ShaderManager, TextureManager, SamplerManager etc..
        //to destroy the resources


        ResourcesLoader loader(_factory);

        loader.setVKResources(_resources);
        loader.setSamplers(getSamplers());
        loader.setShadersPath(getShaders());

        if (_settings->getSettings()->iblEnable)
        {
            string bdrf;
            shared_ptr<vector<string>> skyBoxPath, irradiancePaths;
            shared_ptr<unordered_map<int,shared_ptr<vector<string>>>> mipPaths;

            bdrf = PathHelper::getIBLBDRFPath(_iblOverride ? _iblOverridePath : _workingPath);
            mipPaths = PathHelper::getIBLMonteCarloPath(_iblOverride ? _iblOverridePath : _workingPath);
            skyBoxPath = PathHelper::getIBLSkyBoxPath(_iblOverride ? _iblOverridePath : _workingPath);
            irradiancePaths = PathHelper::getIBLIrradiancePath(_iblOverride ? _iblOverridePath : _workingPath);

            loader.setIBLBDRFPath(bdrf, TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB);
            loader.setIBLCubeMapPath(skyBoxPath, TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB);
            loader.setIBLIrradiancePath(irradiancePaths, TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB);
            loader.setIBLMonteCarloPath(mipPaths, TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB);
        }

        if (_texturesConfFilePath != nullptr)
            loader.setTexturesPath(getTextures());

        loader.buildAll();
    }
}
