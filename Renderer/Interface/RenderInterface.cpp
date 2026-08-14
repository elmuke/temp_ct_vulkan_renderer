#include "RenderInterface.h"
#include <File/InfTextureReader.h>
#include <Utils/ColorConversion.h>
#include <Renderer/Renderer.h>

#include <utility>
// TODO: only for linux
#include <sys/stat.h>

namespace scraphat
{
	RenderInterface::RenderInterface(shared_ptr<Globals> globals)
	{
		_data = make_shared<Data>();
		_globals = std::move(globals);

		//CHANGE THE RENDER TYPE
        _screenRenderType = SCREEN_RENDER_TYPE::ONSCREEN;

        setRotationDegree(90);
        setSaveOnFile(false);
        setShowWindow(false);
        _ompThreadNumber = omp_get_max_threads();

        _models = make_shared<vector<IModel::SPtr>>();

		_executedSave = false;
		_windowName = "Renderer";
	}

    void RenderInterface::setRenderer(shared_ptr<IRenderer> renderer)
    {
        _renderer = renderer;
    }

    void RenderInterface::setCamera(shared_ptr<Camera> camera)
    {
        _camera = std::move(camera);
    }

    void RenderInterface::setLights(Light::SVectorPtr lights)
    {
	    _lights = std::move(lights);
    }

    void RenderInterface::setSettings(shared_ptr<SystemSettings> settings)
    {
        _sysSettings = std::move(settings);
        _loadIniFile = false;
    }

	void RenderInterface::setLogger(shared_ptr<spdlog::logger> logger)
	{
		_globals->setLogger(std::move(logger));
	}

	void RenderInterface::setResources(shared_ptr<VKResources> resources)
	{
		_globals->setResources(resources);
	}

    void RenderInterface::setVulkanCore(shared_ptr<VKCore> core)
    {
        _globals->setCore(std::move(core));
    }

    void RenderInterface::setWindow(shared_ptr<Window> window)
    {
	    _window = std::move(window);
    }

	void RenderInterface::setOMPThreads(int ompThreadNumber)
	{
		_ompThreadNumber = ompThreadNumber;
	}

	void RenderInterface::setAdjustCamera(int avatarMeshIdx, int mouthIdx)
	{
		_adjustCameraMeshIdx = avatarMeshIdx;
        _mouthIdx = mouthIdx;
		_needAdjustCamera = true;
	}

	void RenderInterface::adjustCamera(int avatarMeshIdx)
	{
		auto mouthVertex = _originalMesh->at(avatarMeshIdx)->getMesh()->getMeshCoords()->at(_mouthIdx);

		//float yInf = -0.10f;
		auto camPos = _camera->getPos();

		glm::vec3 newTarget = { _camera->getTarget().x, (mouthVertex->y)/2, _camera->getTarget().z };
		float ca =(float)(_camera->getPos().z - mouthVertex->z - 0.18);
		float co = newTarget.y;

		float alpha = atan(co / ca) * 2;

		_camera->setFov(alpha);
		_camera->setTarget(newTarget.x, newTarget.y, newTarget.z);
		_camera->setPos(camPos.x, newTarget.y, camPos.z);
	}

	void RenderInterface::setRendererType(RENDERER_TYPE flag)
	{
		if (_rendererFlag != flag)
		{
			_rendererFlag = flag;
			_changedRender = true;
		}
	}

	void RenderInterface::addLight(const Light::SPtr& light)
	{
		_lights->push_back(light);
	}

	void RenderInterface::setRenderParams(float attenuationA, float attenuationB, float exposure, float ambientIntensity)
	{
		_sysSettings->getSettings()->attenuationA = attenuationA;
		_sysSettings->getSettings()->attenuationB = attenuationB;
		_sysSettings->getSettings()->exposure = exposure;
		_sysSettings->getSettings()->ambientIntensity = ambientIntensity;
	}

	void RenderInterface::setSysSettings(shared_ptr<SystemSettings> sysSettings)
	{
		_sysSettings = std::move(sysSettings);
		_iniReaded = true;
	}

	void RenderInterface::setWorkingPath(string workingPath)
	{
		string wp = std::move(workingPath);
		if (wp.at(wp.size() - 1) != '/' && wp.at(wp.size() - 1) != '\\')
			wp.push_back('/');

		//TODO: setup working path
		_globals->setWorkingPath(wp);
	}

	void RenderInterface::setImageDir(string dir)
	{
		_imageDirPath = std::move(dir);
		if (_imageDirPath.at(_imageDirPath.size() - 1) != '/' && _imageDirPath.at(_imageDirPath.size() - 1) != '\\')
			_imageDirPath.push_back('/');
	}


	void RenderInterface::setupCamera(float x, float y, float z, float targetX, float targetY, float targetZ, float FOV, float nearPlane, float farPlane, int vpWidth, int vpHeight)
	{
		_camera->setPos(x, y, z);
		_camera->setFov(FOV);
		_camera->setNearPlane(nearPlane);
		_camera->setFarPlane(farPlane);
		_camera->setTarget(targetX, targetY, targetZ);
		_sysSettings->getSettings()->windowWidth = vpWidth;
		_sysSettings->getSettings()->windowHeight = vpHeight;
		_camera->setViewportWidth(vpWidth);
		_camera->setViewportHeight(vpHeight);
	}

	void RenderInterface::setIniFile(string iniFilename)
	{
		_iniFilename = std::move(iniFilename);
		//TODO: to change dynammically the iniFile...
        _loadIniFile = true;
	}

	void RenderInterface::setupViewPort(int vpWidth, int vpHeight)
	{
		_sysSettings->getSettings()->windowWidth = vpWidth;
		_sysSettings->getSettings()->windowHeight = vpHeight;
		_camera->setViewportWidth(vpWidth);
		_camera->setViewportHeight(vpHeight);
	}

	void RenderInterface::setBackground(float r, float g, float b, float a)
	{
		_sysSettings->getSettings()->background = glm::vec4({ r,g,b,a });
	}

    void RenderInterface::setBackgroundImages(shared_ptr<vector<string>> backgroundImages)
    {
        if (backgroundImages == nullptr || backgroundImages->size() == 0)
            _backgroundImages = nullptr;
        else
            _backgroundImages = backgroundImages;
    }

    shared_ptr<vector<string>> RenderInterface::getBackgroundImages()
    {
        //if already exists the background images(added throw method setBackgroundImages)
        if (_backgroundImages == nullptr)
            _backgroundImages = _sysSettings->getSettings()->backgroundImages;

        if (_backgroundImages == nullptr || _backgroundImages->size() == 0)
            _backgroundImages = nullptr;

        return _backgroundImages;
    }

	void RenderInterface::setRotationDegree(int rotation)
	{
		_rotationDegrees = rotation;
	}

	void RenderInterface::setRenderImgPrefix(string prefix)
	{
		_saveImgFilePrefixRender = std::move(prefix);
	}

	void RenderInterface::setModelOutput(MODEL_CREATOR_OUTPUT_MESH_TYPE outputMesh)
	{
		_modelOutputMeshType = outputMesh;
	}

	void RenderInterface::setSaveOnFile(bool save)
	{
		_saveOnFile = save;
	}

	void RenderInterface::setExportToMemory(bool memoryExport)
	{
		_exportToMemory = memoryExport;
	}

	void RenderInterface::setShowWindow(bool showW)
	{
		_showWindow = showW;
	}

	void RenderInterface::setMesh(shared_ptr <vector<shared_ptr<MultiElementMesh>>> mesh)
	{
		_originalMesh = mesh;
		for (auto & m : *mesh)
			_data->getMeshManager()->addMesh(m);
	}

	void RenderInterface::setWindowName(string name)
	{
		_windowName = std::move(name);
	}

	shared_ptr<Window> RenderInterface::getWindow()
	{
		return _window;
	}

	shared_ptr<Camera> RenderInterface::getCamera()
	{
		return _camera;
	}

	/*shared_ptr<Scene> RenderInterface::getScene()
	{
		return _scene;
	}

	shared_ptr<IRenderer> RenderInterface::getRenderer()
	{
		return _renderer;
	}*/

	void RenderInterface::setRenderModelForMesh(int meshIdx, RENDER_MODEL_TYPE type)
	{
		_originalMeshRenderModel[meshIdx] = type;
	}

	void RenderInterface::setTexturesForMesh(int meshIdx, string texturePath, string textureFilename)
	{
		_hasTextureConfigFile = true;
		_hasTextureCfgFile[meshIdx] = true;
		_meshTextureConfigFile[meshIdx] = pair<string, string>(texturePath, textureFilename);
	}

	void RenderInterface::setInterpolationIndexes(float min, float half, float max)
	{
		_sysSettings->getSettings()->tensionMin = min;
		_sysSettings->getSettings()->tensionHalf = half;
		_sysSettings->getSettings()->tensionMax = max;
	}

	void RenderInterface::createModels()
	{
	#ifdef LOG
		auto end = high_resolution_clock::now();
	#endif
		

		size_t originalMeshAmount = _originalMesh->size();

		//TO RESERVE THE AMOUNT OF ELEMENTS TO THE ARRAY DOES NOT GROW UP..
		if (_modelOutputMeshType == MODEL_CREATOR_OUTPUT_MESH_TYPE::MESH_BY_ELEMENT)
		{
			int size = 0;
			_meshesAmount = make_shared<vector<int>>(originalMeshAmount + 1);

			for (int i = 0; i < originalMeshAmount; i++)
			{
				_meshesAmount->at(i) = size;
				size += (int)_originalMesh->at(i)->getElementQtty();
			}
			_meshesAmount->at(originalMeshAmount) = size;
			_models->resize(size);
		}
		else
		{
			int size = 0;
			_meshesAmount = make_shared<vector<int>>(originalMeshAmount + 1);

			for (int i = 0; i < originalMeshAmount; i++)
				_meshesAmount->at(i) = size++;
			_meshesAmount->at(originalMeshAmount) = size;
			_models->resize(size);
		}

		shared_ptr<ColorInterpolation> interpolator;
		vector<ColorInterpolation::ColorValuePair> colors;

		//create the color interpolator
		colors = _sysSettings->getColorInterpolationSettings()->colors;
		interpolator = make_shared<ColorInterpolation>();
		interpolator->enableInterpolation(!_sysSettings->getColorInterpolationSettings()->discreteEnabled);
		for (auto & color : colors)
			interpolator->addSortedColorPair(color);

		for (int i = 0; i < originalMeshAmount; i++)
		{
			ModelCreator creator;
			creator.setGlobals(_globals);
			auto renderType = getRenderModelForMesh(i);
			IModel::SVectorPtr models;

			switch (renderType)
			{

			case RENDER_MODEL_TYPE::RENDER_PBR:
			case RENDER_MODEL_TYPE::RENDER_FLAT:
			case RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX:
			case RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED:

				creator.setMesh(_originalMesh->at(i));
				creator.setModel(renderType);
				creator.setColorInterpolator(interpolator);
				creator.setOutputMesh(_modelOutputMeshType);
				creator.createFullModel();
				models = creator.getModels();
				break;
			}

			if (models != nullptr)
				for (int j = 0; j < models->size(); j++)
				{
					models->at(j)->setMeshIdx(i);
					models->at(j)->setTwoSidedRender(true);
                    if (_originalVersionTextureMesh.at(i) == 1)
                        models->at(j)->setExposure(_sysSettings->getSettings()->exposure);
                    else
                        models->at(j)->setExposure(_sysSettings->getSettings()->exposureV2);
					_models->at(_meshesAmount->at(i) + j) = models->at(j);
				}

		}
	#ifdef LOG
		auto now = high_resolution_clock::now();
		if (_globals->getLogger()!=nullptr)
			_globals->getLogger()->log(spdlog::level::info, "RenderInterface::render -> Creating models to be ready to build: {0:d} ms ", duration_cast<milliseconds>(now - end).count());
	#endif
	}


	void RenderInterface::buildModels()
	{
	#ifdef LOG
		auto end = high_resolution_clock::now();
    #endif

		//build models
	#pragma omp parallel for
		for (int i=0; i<_models->size(); ++i)
            _models->at(i)->build(_libraryCreator);
	#ifdef LOG
		auto now = high_resolution_clock::now();
		if (_globals->getLogger() != nullptr)
			_globals->getLogger()->log(spdlog::level::info, "RenderInterface::buildModels -> Building resources time: {0:d} ms", duration_cast<milliseconds>(now - end).count());
	#endif
	}


	string RenderInterface::getIniPath()
	{
		return getFullFilePath(_iniFilename);
	}

	string RenderInterface::getImagesDir()
	{
		return _imageDirPath;
	}

	string RenderInterface::getFullFilePath(const string& filename)
	{
		return _globals->getWorkingPath() + filename;
	}

	void RenderInterface::readTextureConfFile()
	{
		if (_usedOldConfMethod)
			for (int i = 1; i < _originalMesh->size(); i++)
				_meshTextureConfigFile[i] = _meshTextureConfigFile[0];

		_originalVersionTextureMesh.reserve(_originalMesh->size());
		for (int i = 0; i < _originalMesh->size(); i++)
			if (_hasTextureCfgFile.find(i) != _hasTextureCfgFile.end())
				if (_meshTextureConfigFile.at(i).first.length() > 0)
				{
					int v = readTextureConfigFile(i);
					_originalVersionTextureMesh.push_back(v);
					fillMaterials(i);
				}
	}

	int RenderInterface::readTextureConfigFile(int meshN)
	{
		//getting the material manager
		auto materialMan = make_shared<MaterialManager>();
		_data->setMaterialManager(meshN, materialMan);

		//instancing InfTextureReader
		InfTextureReader _textureConfig;

		//getting pair path, filename
		auto pair = _meshTextureConfigFile[meshN];

		//setting path, filename
		_textureConfig.setFilename(pair.first, pair.second);
		_textureConfig.setMaterialManager(materialMan);
		_textureConfig.fill();

		return _textureConfig.getFileVersion();
	}

	void RenderInterface::readIniFile()
	{
	#ifdef LOG
		auto end = high_resolution_clock::now();
	#endif

		INIReader reader(getIniPath());

		if (reader.ParseError() < 0) 
		{
			return;
		}

        if (_sysSettings == nullptr)
            _sysSettings = make_shared<SystemSettings>();

		_sysSettings->readAll(reader);
		_lights = _sysSettings->getLightSettings()->getLights();


	#ifdef LOG
		auto now = high_resolution_clock::now();
		if (_globals->getLogger() != nullptr)
			_globals->getLogger()->log(spdlog::level::info, "RenderInterface::readIniFile() -> time: {0:d} ms", duration_cast<milliseconds>(now - end).count());
	#endif
	}

	RENDER_MODEL_TYPE RenderInterface::getRenderModelForMesh(int meshIdx)
	{
		if (_originalMesh->size() <= meshIdx)
			throw "Error, index of the mesh does not exist";

		auto it = _originalMeshRenderModel.find(meshIdx);
		if (it != _originalMeshRenderModel.end())
			return it->second;

		return RENDER_MODEL_TYPE::RENDER_PBR;
	}

	void RenderInterface::initScene()
	{
	#ifdef LOG
		auto end = high_resolution_clock::now();
	#endif

		_scene = make_shared<Scene>();
		_scene->setCamera(_camera);
		_scene->setModels(_models);

		for (auto & light : *_lights)
		{
			if (light->getTarget().x == -1000.0f)
                light->setTarget(_camera->getTarget());
		}
		_scene->setLights(_lights);
	#ifdef LOG
		auto now = high_resolution_clock::now();
		if (_globals->getLogger() != nullptr)
			_globals->getLogger()->log(spdlog::level::info, "RenderInterface::initScene() -> Time: {0:d} ms", duration_cast<milliseconds>(now - end).count());
	#endif
	}

	void RenderInterface::updateRenderModels()
	{
		_meshRenderModel.clear();

		int idx = 0;
		auto meshes = _originalMesh->size();
		int skipped = 0;
		//OLD way no OMP
		int previousMeshElements = 0;
		for (int i = 0; i < meshes; i++)
		{
			if (_modelOutputMeshType == MODEL_CREATOR_OUTPUT_MESH_TYPE::MESH_BY_ELEMENT)
			{
				if (_originalMesh->at(i)->getMesh()->getMeshVertexQtty() > 0)
				{
					auto type = getRenderModelForMesh(i);
					for (int j = 0; j < _originalMesh->at(i)->getElementQtty(); j++)
					{
						//index of the mesh will be the cumulative amount of elements in previous mesh + new ones - skipped meshes..
						_models->at(previousMeshElements + j)->setRenderModelType(type);
						_meshRenderModel[idx++] = type;
					}

					previousMeshElements += _originalMesh->at(i)->getElementQtty();
				}
				else
					++skipped;
			}
			else
			{
				auto type = getRenderModelForMesh(i);
				//index of the mesh will be the cumulative amount of elements in previous mesh + new ones - skipped meshes..
				_models->at(i)->setRenderModelType(type);
				_meshRenderModel[i] = type;
			}
			
		}
	}

	void RenderInterface::reInitRenderer()
	{
		_imagesToExport = nullptr;
        _renderer->setRendererType(static_cast<render::vulkan::RENDERER_TYPE>(_rendererFlag));
		updateRenderModels();
	}

	void RenderInterface::initRenderer()
	{
        shared_ptr<Renderer> _icRenderer;
        bool needToInitRenderPipeline = false;
        if (_renderer == nullptr)
        {
            _icRenderer = make_shared<Renderer>(_globals);
            _renderer = _icRenderer;
            needToInitRenderPipeline = true;
        }
        else
            _icRenderer = reinterpret_pointer_cast<Renderer>(_renderer);

        //if read a new ini file and the height and with is not the same as saved
        //then need to recreate swapchain and renderer
        if (_dirtyIniFile)
            if (_renderer->getHeight() != _sysSettings->getSettings()->windowHeight ||
                _renderer->getWidth() != _sysSettings->getSettings()->windowWidth)
                needToInitRenderPipeline = true;

        if (_dirtyIniFile || needToInitRenderPipeline)
        {
#ifdef LOG
		    auto end = high_resolution_clock::now();
#endif
            _icRenderer->setHeight(_sysSettings->getSettings()->windowHeight);
            _icRenderer->setWidth(_sysSettings->getSettings()->windowWidth);

            auto settings = _sysSettings->getSettings();
            auto aoSettings = _sysSettings->getAOSettings();
            auto ciSettings = _sysSettings->getColorInterpolationSettings();

            auto ambInt = settings->ambientIntensity;
            _icRenderer->setAmbientLight(ambInt, ambInt, ambInt, ambInt);

            //setting up the compression level
            _icRenderer->setJPGQuality(settings->jpgQuality);

            auto background = settings->background;
            _icRenderer->setBackgroundColor(background.x, background.y, background.z, background.w);

            _icRenderer->setRenderParams(settings->attenuationA, settings->attenuationB, settings->exposure,
                                       settings->ambientIntensity, settings->exposureV2);
            _icRenderer->setAOParams(aoSettings->type, aoSettings->kernelSize, aoSettings->radius);

            _icRenderer->setHighContrastFactor(ciSettings->highContrastEnabled, ciSettings->highContrastFactor);
            _icRenderer->setDiffusePBRColor(ciSettings->pbrDiffuseBaseColor);
            _icRenderer->setOverlayFactor(ciSettings->overlayFactor);
            _icRenderer->setGaussianBlurKernel(ciSettings->gaussEnabled, ciSettings->gaussSize, ciSettings->gaussRho);
            _icRenderer->setMedianFilter(ciSettings->medianEnabled, ciSettings->medianType, ciSettings->size,
                                       ciSettings->medianPoissonRadius);
            _icRenderer->setShadowMapSize(settings->shadowMapResolution, settings->shadowMapResolution);
            _icRenderer->setScreenRenderType(SCREEN_RENDER_TYPE::ONSCREEN);
            _icRenderer->setCamera(_camera);
            _icRenderer->setLights(_lights);

            //enable shadow ibl rendering
            _icRenderer->setIBLRendering(_sysSettings->getSettings()->iblEnable);

            //enable shadow skybox rendering
            _icRenderer->setSkyBoxRendering(_sysSettings->getSettings()->skyBoxEnable);

            //enable shadow catcher
            _icRenderer->setShadowCatcherRendering(_sysSettings->getSettings()->shadowCatcherEnable);

/*
            _icRenderer->setCamera(_camera);
            _icRenderer->setLights(_lights);
            _icRenderer->setHeight(_sysSettings->getSettings()->windowHeight);
            _icRenderer->setWidth(_sysSettings->getSettings()->windowWidth);

            auto settings = _sysSettings->getSettings();
            auto aoSettings = _sysSettings->getAOSettings();
            auto ciSettings = _sysSettings->getColorInterpolationSettings();

            auto ambInt = settings->ambientIntensity;
            _icRenderer->setAmbientLight(ambInt, ambInt, ambInt, ambInt);

            //setting up the compression level
            _icRenderer->setJPGQuality(settings->jpgQuality);

            auto background = settings->background;
            _icRenderer->setBackgroundColor(background.x, background.y, background.z, background.w);

            _icRenderer->setRenderParams(settings->attenuationA, settings->attenuationB, settings->exposure,
                                         settings->ambientIntensity, settings->exposureV2);
            _icRenderer->setAOParams(aoSettings->type, aoSettings->kernelSize, aoSettings->radius);

            _icRenderer->setHighContrastFactor(ciSettings->highContrastEnabled, ciSettings->highContrastFactor);
            _icRenderer->setDiffusePBRColor(ciSettings->pbrDiffuseBaseColor);
            _icRenderer->setOverlayFactor(ciSettings->overlayFactor);
            _icRenderer->setGaussianBlurKernel(ciSettings->gaussEnabled, ciSettings->gaussSize, ciSettings->gaussRho);
            _icRenderer->setMedianFilter(ciSettings->medianEnabled, ciSettings->medianType, ciSettings->size,
                                         ciSettings->medianPoissonRadius);
            _icRenderer->setShadowMapSize(settings->shadowMapResolution, settings->shadowMapResolution);
            _icRenderer->setScreenRenderType(_screenRenderType);
            _icRenderer->setRendererType(static_cast<render::vulkan::RENDERER_TYPE>(_rendererFlag));

*/
            if (needToInitRenderPipeline)
                _icRenderer->initPipeline();

#ifdef LOG
            auto now = high_resolution_clock::now();
            if (_globals->getLogger() != nullptr)
                _globals->getLogger()->log(spdlog::level::info, "RenderInterface::initRenderer() -> time: {0:d} ms",
                                           duration_cast<milliseconds>(now - end).count());
#endif
        }

        auto backgroundImages = getBackgroundImages();

        if (backgroundImages != nullptr)
            _icRenderer->setBackgroundRendering(backgroundImages);
        _icRenderer->setModels(_models);
        _icRenderer->setAmountMeshes(_meshesAmount);
        auto textureLib = _libraryCreator->getTexturesLib();
        _icRenderer->setTextureLibrary(textureLib);
        _renderer->init();
	}

	void RenderInterface::init()
	{
		//setting up the OMP amount of threads
		omp_set_num_threads(_ompThreadNumber);
		omp_set_nested(_ompNested);

#ifdef VERBOSE_LOG
		if (_globals->getLogger() != nullptr)
			_globals->getLogger()->info("RenderInterface::init -> Setting up OMP");
#endif // VERBOSE_LOG

		struct stat buffer;
        if (_camera == nullptr)
            _camera = make_shared<Camera>();


		//check if exist the .ini file
		if (_loadIniFile)
        {
//            _lights = nullptr;
//            _camera = nullptr;

            if (!_iniFilename.empty() && (stat(getIniPath().c_str(), &buffer) == 0))
                readIniFile();
            else
                if (_globals->getLogger() != nullptr)
                    _globals->getLogger()->error("!!!!!!!!!!!!!!!!!!!!: No.ini file found, will be used default settings..!!!!!!!!!!!!!!!!!!!!!!!!!");

            if (_window != nullptr)
                if (_window->getFrameBufferWidth() != _sysSettings->getSettings()->windowWidth ||
                    _window->getFrameBufferHeight() != _sysSettings->getSettings()->windowHeight)
                    _window = nullptr;

            _loadIniFile = false;
            _dirtyIniFile = true;

            auto camSettings = _sysSettings->getCameraSettings();
            _camera->setViewportWidth(_sysSettings->getSettings()->windowWidth);
            _camera->setViewportHeight(_sysSettings->getSettings()->windowHeight);
            _camera->setFarPlane(camSettings->farPlane);
            _camera->setFov(camSettings->fov);
            _camera->setPos(camSettings->positionX, camSettings->positionY, camSettings->positionZ);
            _camera->setNearPlane(camSettings->nearPlane);
            _camera->setTarget(camSettings->targetX, camSettings->targetY, camSettings->targetZ);

            _lights = _sysSettings->getLightSettings()->getLights();
            for (int i = 0; i < _lights->size(); i++)
            {
                if (_lights->at(i)->getTarget().x == -1000.0f)
                    _lights->at(i)->setTarget(_camera->getTarget());
            }
        }

        int colors = _sysSettings->getColorInterpolationSettings()->colors.size();
        //linearize color
        /*for (int i = 0; i < colors; i++)
            _sysSettings->getColorInterpolationSettings()->colors.at(i).color =
                    ColorConversion::convertSRGBtoRGB(
                            _sysSettings->getColorInterpolationSettings()->colors.at(i).color, 2.2f);*/



        if (_lights == nullptr || _lights->empty())
        {
            _lights = _sysSettings->getLightSettings()->getLights();
            for (int i = 0; i < _lights->size(); i++)
            {
                if (_lights->at(i)->getTarget().x == -1000.0f)
                    _lights->at(i)->setTarget(_camera->getTarget());
            }
        }

        _libraryCreator = make_shared<TextureLibraryCreator>(_globals->getResources()->getTextureManager());
        readTextureConfFile();

#ifdef VERBOSE_LOG
        if (_globals->getLogger() != nullptr)
            _globals->getLogger()->info("RenderInterface::init -> readTextureConfFile DONE");
#endif // VERBOSE_LOG

        createModels();

#ifdef VERBOSE_LOG
        if (_globals->getLogger() != nullptr)
            _globals->getLogger()->info("RenderInterface::init -> Models created");
#endif // VERBOSE_LOG

		//to adjust the camera to the mesh vertex
		if (_needAdjustCamera)
		{
			adjustCamera(_adjustCameraMeshIdx);
#ifdef VERBOSE_LOG
			if (_globals->getLogger() != nullptr)
				_globals->getLogger()->info("RenderInterface::init -> adjustCamera Done");
#endif // VERBOSE_LOG
		}

		/*if (_optimizeCameraToAdjust)
		{
			//to get the minimun bounding box to fit all models
			BoundingBoxHelper helper;
			auto bb = helper.getMinimunBBFitsAll(_models);
			CameraUtils utils;
			utils.setCamera(_camera);
			utils.setBoundingBox(bb);

			//render all at once
			if (_renderAllInSameFrameUsingVP)
			{
				utils.setAmountVP(360 / _rotationDegrees);
				utils.setSearchParameter(_camera->getViewportWidth(), _camera->getViewportWidth() * 4, 50);
				_vp = utils.getViewPorts();
			}
			else
			{
				//render 1 _image per frame
				utils.setAmountVP(1);
			}
			auto width = utils.getMinimunWidthToFitAllVP();
			_camera->setViewportWidth(width);
			_sysSettings->getSettings()->windowWidth = width;
		}
*/
		if (_window == nullptr)
        {
		    _window = make_shared<Window>();
            _window->setWindowParams(_sysSettings->getSettings()->windowWidth,
                                     _sysSettings->getSettings()->windowHeight, _windowName);

            //init window
            if (!_window->initWindow())
            {
                if (_globals->getLogger() != nullptr)
                    _globals->getLogger()->error("RenderInterface::init -> Cannot create WINDOW to render to");
                return;
            }
        }

        //show window
        if (_showWindow)
            _window->showW();
        //thread to init renderer and scene

#ifdef VERBOSE_LOG
        if (_globals->getLogger() != nullptr)
            _globals->getLogger()->info("RenderInterface::init -> initRenderer Done");
#endif // VERBOSE_LOG

/*		if (_renderAllInSameFrameUsingVP)
			_renderer->setViewPorts(_vp);*/
        initScene();

        _initCalled = true;
#ifdef VERBOSE_LOG
        if (_globals->getLogger() != nullptr)
            _globals->getLogger()->info("RenderInterface::init -> initScene Done");
#endif // VERBOSE_LOG

        buildModels();

#ifdef VERBOSE_LOG
        if (_globals->getLogger() != nullptr)
            _globals->getLogger()->info("RenderInterface::init -> buildModels Done");
#endif // VERBOSE_LOG

        initRenderer();
	}

	shared_ptr<SystemSettings> RenderInterface::getSystemSettings()
	{
		return _sysSettings;
	}

	void RenderInterface::fillMaterials(int meshNumber)
    {

		auto meshManager = _data->getMeshManager();
		auto matManager = _data->getMaterialManager(meshNumber);
		//getting the mesh i
		auto mesh = meshManager->getMesh(meshNumber);

        _libraryCreator->set(glm::vec4(DEFAULT_ROUGHNESS_VALUE,
                                           DEFAULT_ROUGHNESS_VALUE,
                                           DEFAULT_ROUGHNESS_VALUE,
                                           DEFAULT_ROUGHNESS_VALUE));

		//if exists a texture config file for the mesh
		if (_hasTextureCfgFile.find(meshNumber) != _hasTextureCfgFile.end())
			for (int j = 0; j < mesh->getElementQtty(); j++)
			{
				auto element = mesh->getElement(j);
				auto matId = element->getTextureId();
				auto myMaterial = matManager->getMaterialById(matId);
				//if no material then create a 0-value texture
				if (myMaterial == nullptr)
				{
					for (int k = 0; k < TEXTURE_TYPE::TEXTURE_SHADOW_MAP; k++)
					{
						auto textType = static_cast<TEXTURE_TYPE>(k);
						TextureSlot::SPtr text = make_shared<TextureSlot>();
						text->setColor(0, 0, 0, 0);

						//adding the texture to the library
						_libraryCreator->set(glm::vec4(0,0,0,0));

						element->addTexture(textType, text);
					}
				}
				else
				//auto slots = myMaterial->getSlotQtty();
			
				for (int k = 0; k < TEXTURE_TYPE::TEXTURE_SHADOW_MAP; k++)
				{
					auto textType = static_cast<TEXTURE_TYPE>(k);
					if (myMaterial->getSlot(textType) != nullptr)
                    {
						element->addTexture(textType, myMaterial->getSlot(textType));
                        auto slot = myMaterial->getSlot(textType);
						//adding the texture to the library
						if (slot->getTextureType() == TEXTURE_CONFIG::TYPE_COLOR)
                        {
                            auto color = slot->getColor();

                            //save the two possible versions of the color (RGB and SRGB)
                            auto glmColor = glm::vec4(color.r, color.g, color.b, color.a);
                            _libraryCreator->set(glmColor);
                        }
						else
                            _libraryCreator->set(slot->getPath());
                    }
					else
					{
						TextureSlot::SPtr text = make_shared<TextureSlot>();
						text->setColor(0, 0, 0, 0);

						//adding the texture to the library
                        _libraryCreator->set(glm::vec4(0,0,0,0));

						element->addTexture(textType, text);
					}
				}
			}
	}

	MemoryStreamExport::ArrayOfMemoryStreamImages RenderInterface::getRenderedImages()
	{
		return _imagesToExport;
	}

	void RenderInterface::buildTextures(const std::shared_ptr<std::vector<string>>& texturePaths)
	{
		/*//to get the texturesIdx ready to be build by using ResourcesLoader
		TextureConfigLoader textConfLoader;
		auto texturesDesc = make_shared<vector<TextureDescription>>();

		//read each texture config file and merge all texturesIdx in one array to be build
		for (int i = 0; i < texturePaths->size(); i++)
		{
			textConfLoader.setFilename(texturePaths->at(i));
			textConfLoader.read();
			auto texturesPath = textConfLoader.getTextures();

			//copying new texturesIdx
			for (int j = 0; j < texturesPath->size(); j++)
				texturesDesc->push_back(texturesPath->at(j));
		}


		//class needed to build the resources
		shared_ptr<DXBuilder> builder = make_shared<DXBuilder>(_globals->getResources()->getFactory());

		//will load resources and put each one in its cache..
		ResourcesLoader loader(builder);
		loader.setDXResources(_globals->getResources());
		loader.setTexturesPath(texturesDesc);
		loader.buildAll();*/
	}

	void RenderInterface::renderAllUseViewPorts(bool resize)
	{
		_renderAllInSameFrameUsingVP = resize;
		setOptimizeCameraToAdjustBB(resize);
	
	}

	void RenderInterface::setOptimizeCameraToAdjustBB(bool optimizeCameraToAdjust)
	{
		_optimizeCameraToAdjust = optimizeCameraToAdjust;
	}

	void RenderInterface::restart()
	{
		_data = make_shared<Data>();
		_originalMesh = nullptr;
        if(_meshesAmount != nullptr)
		    _meshesAmount->clear();
		_executedExportToMemory = false;
		_executedRenderToVP = false;
		_imagesToExport = nullptr;
		_initCalled = false;
		_changedRender = true;
		_modelsChanged = true;
		_showWindow = false;
		_hasTextureConfigFile = false;
		_saveOnFile = false;
        _backgroundImages = nullptr;
        _originalVersionTextureMesh.clear();

		_hasTextureCfgFile.clear();
		_meshTextureConfigFile.clear();
		_originalMeshRenderModel.clear();
		_meshRenderModel.clear();
		_models->clear();
        _renderer->restart();
		_executedSave = false;
		_windowName = "Renderer";
		_globals->getCore()->vkDeletionQueue->flush();
	}

	int RenderInterface::render()
	{
	#ifdef LOG	
		auto end = high_resolution_clock::now();
	#endif

#ifdef VERBOSE_LOG
        if (_globals->getLogger() != nullptr)
    		_globals->getLogger()->info("RenderInterface::render -> Starting render");
#endif // VERBOSE_LOG
		if (_changedRender)
		{
			reInitRenderer();

#ifdef VERBOSE_LOG
			if (_globals->getLogger() != nullptr)
				_globals->getLogger()->info("RenderInterface::render -> reInitRenderer() DONE");
#endif // VERBOSE_LOG
			_changedRender = false;
			_renderer->restartModels();

#ifdef VERBOSE_LOG
			if (_globals->getLogger() != nullptr)
				_globals->getLogger()->info("RenderInterface::render -> restartModels() DONE");
#endif // VERBOSE_LOG

#ifdef VERBOSE_LOG
			if (_globals->getLogger() != nullptr)
				_globals->getLogger()->info("RenderInterface::render -> Scene::init() DONE");
#endif // VERBOSE_LOG

		}

        _scene->setRenderer(_renderer);
        _scene->init();
		_executedSave = false;
		_executedExportToMemory = false;
		_executedRenderToVP = false;

#ifdef GLFW
		if (_showWindow)
			glfwShowWindow(_window->getWindow());

		int width, height;
		while (!glfwWindowShouldClose(_window->getWindow()))
		{
			glfwGetFramebufferSize(_window->getWindow(), &width, &height);

			_scene->render();

//			glfwSwapBuffers(_window->getGLFWWindow());
			// Keep running
			glfwPollEvents();
		}
#else
        SDL_Event e;
        bool bQuit = false;

        //main loop
        while (!bQuit)
        {


            if (_exportToMemory && !_executedExportToMemory)
            {
#ifdef LOG
                //save pbr images
                auto startSave = high_resolution_clock::now();
#endif
                auto renderedImages = _scene->getRenderedImages(_rotationDegrees);
#ifdef LOG
                auto end1 = high_resolution_clock::now();
                if (_globals->getLogger() != nullptr)
                    _globals->getLogger()->info("RenderInterface::render -> ONLY render and get images(WITHOUT VIEWPORTS): {0:d} ms", duration_cast<milliseconds>(end1 - startSave).count());
#endif


                _imagesToExport = make_shared<vector<shared_ptr< MemoryStreamExport>>>();
                _imagesToExport->resize(renderedImages->size());

#pragma omp parallel for
                for (int i=0; i<renderedImages->size(); ++i)
                {
                    image::VKToJPGMemoryExport vkToJPG(_globals);
                    vkToJPG.setQuality(_sysSettings->getSettings()->jpgQuality);
                    vkToJPG.setLogger(_globals->getLogger());
                    vkToJPG.setTexture(renderedImages->at(i));
                    //vkToJPG.calculateBoundingBox(true);
                    vkToJPG.save();
                    vkToJPG.unmapResources();
                    _imagesToExport->at(i) = vkToJPG.getImage();

                    //free the allocated memory to don't waste any memory..
                }

                for (int i=0; i<renderedImages->size(); ++i)
                    vmaDestroyImage(_globals->getCore()->vmaAllocator,
                                    renderedImages->at(i)->image->vkImage,
                                    renderedImages->at(i)->image->memoryAllocation);

#ifdef LOG
                auto end2 = high_resolution_clock::now();
                if (_globals->getLogger() != nullptr)
                {
                    _globals->getLogger()->info("RenderInterface::render -> Converting from TEXTURE To JPG: {0:d} ms",
                                                duration_cast<milliseconds>(end2 - end1).count());

                    _globals->getLogger()->info("RenderInterface::render -> Export Images TOTAL TIME: {0:d} ms",
                                                duration_cast<milliseconds>(end2 - startSave).count());
                }
                end1 = end2;
#endif

                if (_saveOnFile)
                {
                    if (_saveImgFilePrefixRender.empty())
                        _saveImgFilePrefixRender = "0000";

                    //convert degree into radians..
                    float radians = glm::radians<float>(_rotationDegrees);
                    int images = 360 / _rotationDegrees;
                    float deg = 0;
#ifdef VERBOSE_LOG
                    if (_globals->getLogger() != nullptr)
                        _globals->getLogger()->info("RenderInterface::render -> Starting to save images to Disk Drive");
#endif // VERBOSE_LOG

                    for (int i = 0; i < images; ++i)
                    {
                        fs::create_directories(_imageDirPath);
                        deg += radians;
                        stringstream ss;
                        ss << _imageDirPath;
                        ss << _saveImgFilePrefixRender;

                        stringstream ssi;
                        ssi << i;

                        string name = ss.str();
                        name.replace(name.size() - ssi.str().length(), ssi.str().length(), ssi.str());

                        if (_imagesToExport->at(i)->imageFormat == MemoryStreamExport::MEMORY_IMAGE_FORMAT::MEMORY_JPG)
                        {
                            name.append(".jpg");
                            ofstream myFile(name, ios::out | ios::binary);
                            myFile.write((char *) _imagesToExport->at(i)->imageMemory,
                                         _imagesToExport->at(i)->imageSize);
                            myFile.close();
                        }
                    }
#ifdef LOG
                    auto end2 = high_resolution_clock::now();
                    if (_globals->getLogger() != nullptr)
                        _globals->getLogger()->info("RenderInterface::render -> Saving images to files: {0:d} ms", duration_cast<milliseconds>(end2 - end1).count());
                    end1 = end2;
#endif
                }

                _executedExportToMemory = true;
                _renderer->setRecordImages(false);
            }

            if (!_showWindow)
                break;

            //Handle events on queue
            while (SDL_PollEvent(&e) != 0)
                //close the window when user alt-f4s or clicks the X button
                if (e.type == SDL_QUIT) {
                    bQuit = true;
                }

            _scene->render();
        }
        _renderer->flush();
#endif
		return 0;
	}

	//set _image directory
	string RenderInterface::getImageDir()
	{
		return _imageDirPath;
	}

	glm::vec4 RenderInterface::getBackground()
	{
		return _sysSettings->getSettings()->background;
	}

	int RenderInterface::getRotationDegree() const
	{
		return _rotationDegrees;
	}

	bool RenderInterface::getSaveOnFile() const
	{
		return _saveOnFile;
	}

	bool RenderInterface::getShowWindow() const
	{
		return _showWindow;
	}

	string RenderInterface::getWindowName()
	{
		return _windowName;
	}

	RenderInterface::~RenderInterface()
	{
    }
}