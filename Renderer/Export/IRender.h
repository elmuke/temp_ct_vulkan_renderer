#pragma once

#include <Def/RENDERER_TYPE.h>
#include <Def/RENDER_MODEL_TYPE.h>
#include <Memory/MemoryStreamExport.h>
#include <Mesh/MultiElementMesh.h>

#include <memory>
#include <vector>
#include <string>


namespace scraphat::render::vulkan
{

	class IRender
	{
	   public:
	    virtual void setRendererType(RENDERER_TYPE flag) = 0;

//	    virtual void setRenderer(shared_ptr<IRenderer> renderer) = 0;

	    virtual void setMesh(std::shared_ptr<std::vector<std::shared_ptr<MultiElementMesh>>> meshes) = 0;

	    virtual void setRenderModelForMesh(int meshIdx, RENDER_MODEL_TYPE type) = 0;

	    virtual void setTexturesForMesh(int meshIdx, std::string directory, std::string filename) = 0;

	    virtual void setAdjustCamera(int avatarMeshIdx, int vertexIdx) = 0;

	    virtual MemoryStreamExport::ArrayOfMemoryStreamImages getRenderedImages() = 0;

//		virtual void setResources(shared_ptr<VKResources> resources) = 0;

        virtual void setBackgroundImages(std::shared_ptr<std::vector<std::string>> backgroundImages) = 0;

        virtual void setIniFile(std::string filename) = 0;

		//builds texturesIdx config files and loads it into resource
		//virtual void buildTextures(std::shared_ptr<std::vector<string>> texturePaths) = 0;

	    virtual int render() = 0;

		virtual void init() = 0;

		//reinitialize the interface to start a new render with the same object
		virtual void restart() = 0;


		//render all rotations in same window using viewports..
		//virtual void renderAllUseViewPorts(bool optimizeUsingVP) = 0;

		//adjust the width of the texture to fit the render models..
		//virtual void setOptimizeCameraToAdjustBB(bool optimizeCameraToAdjust) = 0;
	};
}
