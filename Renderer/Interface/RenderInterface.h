#pragma once
#include <string>
#include <stdio.h>
#include <thread>
#include <omp.h>
#include <MainWindow/Window.h>
#include <sstream>
#include <glm/glm.hpp>
#include <Renderer/Camera.h>
#include <Data/Data.h>
#include <Settings/SystemSettings.h>
#include <Model/IModel.h>
#include <Def/RENDERER_TYPE.h>
#include <Core/Globals.h>
#include <Def/MODEL_CREATOR_OUTPUT_MESH_TYPE.h>
#include <Def/RENDER_MODEL_TYPE.h>
#include <Memory/MemoryStreamExport.h>
#include <Mesh/Mesh.h>
#include <Model/ModelCreator.h>
#include <Renderer/Scene.h>
#include <Export/IRender.h>
#include <Image/VKToJPGMemoryExport.h>
#include <spdlog/spdlog.h>
#include <filesystem>
#include <chrono>
#include <spdlog/logger.h>
#include <spdlog/fmt/fmt.h>
#include <spdlog/fmt/ostr.h>
#include <Core/Globals.h>
#include <ResourcesManager/TextureLibraryCreator.h>

using namespace std::chrono;
namespace fs = std::filesystem;
using namespace std;
using namespace scraphat::render::vulkan;

/*
Class to be easy to execute a render with predefined params..

	ini file, the settings are:
	Section Settings:
	[Settings]
	lightnumber -> light number
	windowwidth, windowheight -> window size
	attenuationa, attenuationb, exposure, ambientIntensity -> render attributes
	backgroundr, backgroundg, backgroundb, backgrounda -> background color
	shadowmapres -> shadow map resolution, right now will be squared map.. (shadowmapres x shadowmapres)
	samplertype -> "PCF" or "POISSON"
	samplerSize = number indicating:
	- if filter is PCF -> samplerSize is the sampler ((samplerSize+1)*(samplerSize+1))
	- if filter is POISSON -> the sampler used will be always 32 sampler  and samplerSize will be the radio to sampler shadow based on poisson disk
	tensionMin -> float number used to range min
	tensionHalf -> float number used to range half
	tensionMax -> float number used to range max
	meshType -> meshType:
	- INDEXED -> Indexed mesh
	- EXTENDED -> Extended mesh (3 elements by point)
	hardwaredevice -> int representing hardware device number using DX11Adapters program
	exposurev2 -> exposure 2 used when texture file is version 2
	jpg_quality -> jpg quality for exported images(memory right now)

	Section Color Interpolation
	[ColorInterpolationFilter]
	discreteenabled -> to enable or disable discrete color return(disable or enable interpolation) 
	medianenabled -> to enable or disable median filter
	mediansize -> int sampling size of the median filter (MAX: 12)
	mediantype -> string median sampling type: "POISSON" or "SQUARED"
	medianpoissonradius -> poisson radius of sampling..

	gaussenabled-> to enable or disable gauss
	gausssize-> gauss blur kernel size (NEED TO BE A POWER OF 2) 
	gaussrho-> gauss parameter to generate gaussian kernel (normally is 3.0f)

	stopsize -> amount of color stop

	contrastenabled -> enable or disable contrast filter..
	contrastfactor -> contrast factor for the contrast filter..

	pbrdiffusecolor-> RGB color (example: 0.5,0.5,0.5)
	overlayfactor-> float overlay intensity factor

	
	N-> stop 0 to stopSize-1:
	valuestopN -> tension value
	colorstopN -> Nth color stop (r,g,b)
	Example: 
		stopsize=2
		valuestop0=-1
		;red
		colorstop0=1,0,0
		
		valuestop1=0
		;red
		colorstop1=0,1,0
	


	Section Camera:
	[Camera]
	positionx, positiony, positionz -> position of the camera
	targetx, targety, targetz -> target
	fov, nearplane, farplane -> field of view, near plane and far plane

	For light number 0 to N a section light:
	[LightN]
	positionx, positiony, positionz -> position
	colorr, colorg, colorb, colora -> Color rgba
	specularcolorr, specularcolorg, specularcolorb, specularcolora -> specular RGBA
	bias -> bias of the light
	shadow -> if the light generates shadow
	lightsize -> light Size
	fov -> field of view to generate shadow map
	nearplane -> near plane to generate shadow map
	farPlane -> far plane to generate shadow map
	targetx, targety, targetz -> target of the light(for shadow mapping) DEFAULT VALUE: Camera's Target
	
	[AO]
	type -> 
		0 : HEMISPHERE_SSAO
		1 : SPHERE_SSAO
	radius -> hemisphere radius (0.2 is the default value)
	kernelsize -> size of the sampler kernel
	*/
namespace scraphat
{
	class RenderInterface: public IRender
	{
	public:
		//need to setting up resources to work with
		RenderInterface(shared_ptr<Globals> globals);

        void setRenderer(shared_ptr<IRenderer> renderer);

        void setCamera(shared_ptr<Camera> camera);

        void setLights(Light::SVectorPtr lights);

        void setSettings(shared_ptr<SystemSettings> settings);

        //set the logger to use in the system to log
        void setLogger(shared_ptr<spdlog::logger> logger);

		//start a render
		int render();

		//need to call it before start a render with new models..
		void restart();

		void setRendererType(RENDERER_TYPE flag);

        void setRenderModelForMesh(int meshIdx, RENDER_MODEL_TYPE type);
        RENDER_MODEL_TYPE getRenderModelForMesh(int meshIdx);

		void addLight(const Light::SPtr& light);

		//to build texturesIdx in 'texturePaths'
		void buildTextures(const std::shared_ptr<std::vector<string>>& texturePaths);

		//to setup the OpenMP thread number
		void setOMPThreads(int ompThreadNumber);

		//to adjust the camera according to vertex number 3070 from the avatar Mesh: avatarMeshIdx
		void setAdjustCamera(int avatarMeshIdx, int mouthIdx);

		//ini file parameters will override all system parameters
		void setIniFile(string filename);

		void setBackground(float r, float g, float b, float a = 0);

        void setBackgroundImages(shared_ptr<vector<string>> backgroundImages);
        shared_ptr<vector<string>> getBackgroundImages();

		void setRotationDegree(int rotation);

		//to know if is needed to export the rendered images to memory as: RGBAImage::ArrayOfImages
		void setExportToMemory(bool memoryExport);

		//prefix for the images to generate:
		//The last 4 chars will be replaced using numeration:
		//0000 to 9999 
		void setRenderImgPrefix(string prefix);

		//to know if is needed to save on file the rendered images
		void setSaveOnFile(bool save);

		//render all rotations in same window using viewports..
		void renderAllUseViewPorts(bool optimizeUsingVP);

		//adjust the width of the texture to fit the render models..
		void setOptimizeCameraToAdjustBB(bool optimizeCameraToAdjust);

		//to show the render window
		void setShowWindow(bool showW);

		//to setup render window name
		void setWindowName(string name);

		//to setup a camera..
		void setupCamera(float x, float y, float z, float targetX, float targetY, float targetZ, float FOV, float nearPlane, float farPlane, int vpWidth, int vpHeight);

		//to setup the viewport
		void setupViewPort(int vpWidth, int vpHeight);

		void setRenderParams(float attenuationA, float attenuationB, float exposure, float ambientIntensity);

		shared_ptr<SystemSettings> getSystemSettings();

		void setSysSettings(shared_ptr<SystemSettings> sysSettings);
        void setMesh(shared_ptr <vector<shared_ptr<MultiElementMesh>>> mesh);

		//working path for all the solution
		void setWorkingPath(string workingPath);

		glm::vec4 getBackground();

		int getRotationDegree() const;

		bool getSaveOnFile() const;

		bool getShowWindow() const;

		//return the window name
		string getWindowName();

		//SW_SHOWDEFAULT default parameter
		int getWindowBehaviour();

		//return the Window
        shared_ptr<Window> getWindow();

		//return the Camera
		shared_ptr<Camera> getCamera();

		//if the mesh has a texture file can be used this method:
		// - meshIdx -> index of the mesh
		// - texturePath -> texture path ending on '/' or '\\'
		// - textureFilename -> the filename of the texture file
		void setTexturesForMesh(int meshIdx, string texturePath, string textureFilename);

        void setModelOutput(MODEL_CREATOR_OUTPUT_MESH_TYPE outputMesh);

		void setInterpolationIndexes(float min, float half, float max);

		void setResources(shared_ptr<VKResources> resources);

        void setVulkanCore(shared_ptr<VKCore> core);

        void setWindow(shared_ptr<Window> window);

		//method to call before Render, when all parameters are setup
		void init();

		//set _image directory
		void setImageDir(string dir);

		//get _image directory
		string getImageDir();

		~RenderInterface();

	private:
	    SCREEN_RENDER_TYPE _screenRenderType;

		//to export the rendered images in memory
		bool _exportToMemory = false;
		bool _executedExportToMemory = false;
		bool _executedRenderToVP = false;

		//to store the amount of OMP thread number
		int _ompThreadNumber = 4;
		bool _ompNested = false;

		shared_ptr<Scene> _scene;
		shared_ptr<IRenderer> _renderer;

		vector<int> _originalVersionTextureMesh;

		//to know when is execute the save action
		bool _executedSave = false;

		//if save on file or not..
		bool _saveOnFile = false;

		//rotation degrees to save the _image
		int _rotationDegrees = 0;

		//output _image dimensions
		int _imageWidth = 0, _imageHeight = 0;

		//to know when init() method is already called
		bool _initCalled = false;

		bool _changedRender = true;
		bool _modelsChanged = true;

		//path to the save _image directory
		string _imageDirPath = "";
		string _iniFilename = "";
		bool _iniReaded = false;

		//to store the prefixes of each render to save on disk
		string _saveImgFilePrefixRender = "0000";

		bool _usedOldConfMethod = false;

        //to save the background images
        shared_ptr<vector<string>> _backgroundImages = nullptr;

		bool _hasTextureConfigFile = false;

		//to know if render to window or not
		bool _showWindow = false;

		//the window instance itself
		shared_ptr<Window> _window = {};

		//the window name
		string _windowName = "Renderer";

		//flag to know the current render
		int _rendererFlag = -1;

		shared_ptr<TextureLibraryCreator> _libraryCreator;

		bool _loadIniFile = false;
		bool _dirtyIniFile = false;

		shared_ptr<Camera> _camera = nullptr;
		shared_ptr<Data> _data;
		shared_ptr<SystemSettings> _sysSettings = nullptr;
		shared_ptr<vector<shared_ptr<Light>>> _lights = nullptr;
		shared_ptr<vector<IModel::SPtr>> _models;
		shared_ptr<Globals> _globals = nullptr;
		MODEL_CREATOR_OUTPUT_MESH_TYPE _modelOutputMeshType = MODEL_CREATOR_OUTPUT_MESH_TYPE::MESH_BY_ELEMENT;

		//to export the rgba images..
		MemoryStreamExport::ArrayOfMemoryStreamImages  _imagesToExport = nullptr;

		//id mesh -> pair<path, filename>
		unordered_map<int, pair<string, string>> _meshTextureConfigFile;

		//id mesh -> render_type (if does not exists the id of the mesh will be asumed PBR model)
		unordered_map<int, RENDER_MODEL_TYPE> _meshRenderModel, _originalMeshRenderModel;

		bool _renderAllInSameFrameUsingVP = false;
		bool _optimizeCameraToAdjust = false;

		unordered_map<int, bool> _hasTextureCfgFile;

		//original mesh
		MultiElementMesh::SVectorPtr _originalMesh = nullptr;

		//all parameters about adjust camera
		int _adjustCameraMeshIdx = 0;
		int _mouthIdx = 3070;
		bool _needAdjustCamera = false;

		//createModel for selected render type
		void createModels();

		void buildModels();

		//initialize scene(all lights)
		void initScene();

		void fillMaterials(int meshNumber);

		MemoryStreamExport::ArrayOfMemoryStreamImages getRenderedImages();

		//read the texture config file and return the version of the file
		int readTextureConfigFile(int meshNumber);

		/*
		read the ini file, the settings are:
		Section Settings:
		[Settings]
		lightnumber -> light number
		windowwidth, windowheight -> window size
		attenuationa, attenuationb, exposure, ambientIntensity -> render attributes
		backgroundr, backgroundg, backgroundb, backgrounda -> background color
		shadowmapres -> shadow map resolution, right now will be squared map.. (shadowmapres x shadowmapres)
		samplertype -> "PCF" or "POISSON"
		samplerSize = number indicating:
		- if filter is PCF -> samplerSize is the sampler ((samplerSize+1)*(samplerSize+1))
		- if filter is POISSON -> the sampler used will be always 32 sampler  and samplerSize will be the radio to sampler shadow based on poisson disk

		Section Camera:
		[Camera]
		positionx, positiony, positionz -> position of the camera
		targetx, targety, targetz -> target
		fov, nearplane, farplane -> field of view, near plane and far plane

		For light number 0 to N a section light:
		[LightN]
		positionx, positiony, positionz -> position
		colorr, colorg, colorb, colora -> Color rgba
		specularcolorr, specularcolorg, specularcolorb, specularcolora -> specular RGBA
		bias -> bias of the light
		shadow -> if the light generates shadow
		lightsize -> light Size
		fov -> field of view to generate shadow map
		nearplane -> near plane to generate shadow map
		farPlane -> far plane to generate shadow map
		*/
		void readIniFile();

		string getIniPath();

		string getImagesDir();

		string getFullFilePath(const string& filename);

		void readTextureConfFile();

		//initialize renderer
		void initRenderer();

		void updateRenderModels();
		void reInitRenderer();

		void adjustCamera(int avatarMeshIdx);

		shared_ptr<vector<int>> _meshesAmount= nullptr;
	};
}