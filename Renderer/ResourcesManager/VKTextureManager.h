//
// Created by Enrique on 18/07/2021.
//

#ifndef VULKAN_RENDERER_VKTEXTUREMANAGER_H
#define VULKAN_RENDERER_VKTEXTUREMANAGER_H

#include <Factory/IResourceFactory.h>
#include <memory>
#include <string>
#include <vulkan/vulkan.hpp>
#include <glm/glm.hpp>
#include <Renderer/Core/ObjectManagement/VKDeviceChildDestroyer.h>
#include <Renderer/Core/ObjectManagement/DeletorQueue.h>
#include <Factory/VKFactory.h>
#include <Core/VKCore.h>
#include <Utils/StringUtils.h>
#include <sys/types.h>
#include <sys/stat.h>

/**
 * VKTextureManager: Texture Manager for Vulkan passes
 * */

using namespace std;
namespace scraphat::render::vulkan
{
    /*
     * Need to use the Build* functions from here to this object manages the Textures destruction
     * 'cause this object is persistent on the render and need to be instanced only once
     * */
    class VKTextureManager
    {
        unordered_map<string, vk::ImageView> _pathTextureIV;
        unordered_map<string, AllocatedImage> _pathTexture;

        shared_ptr<IResourceFactory> _factory;
        shared_ptr<DeletorQueue> _deletorQueue;

    public:
        VKTextureManager(shared_ptr<VKCore> core);
/*
		void set(string path, vk::ImageView texture);

		void set(glm::vec4 color, vk::ImageView texture);
*/
        vk::ImageView getImageView(string path);

        vk::ImageView getImageView(glm::vec4 color);

        vk::ImageView getImageView(shared_ptr<vector<string>> path);

        AllocatedImage getImage(string path);

        AllocatedImage getImage(glm::vec4 color);

        AllocatedImage getImage(shared_ptr<vector<string>> path);

        string getName(string path);

        /*
         * The path to all CubeMap faces in order: +X -X +Y -Y +Z -Z
         * */
        vk::ImageView buildCubeMapFromFiles(shared_ptr<vector<string>> path, vk::Format formatToLoad, int mips=1);

        /*
         * The path to HDR file
         * */
        vk::ImageView buildHDRFromFile(string path, vk::Format formatToLoad = vk::Format::eR8G8B8A8Srgb);

        vk::ImageView buildCubeBoxWithMipsFromFile(shared_ptr<unordered_map<int, shared_ptr<vector<string>>>> mipSizePath,
                                                    vk::Format formatToLoad = vk::Format::eR8G8B8A8Unorm);

        vk::ImageView buildTextureFromFile(string path, vk::Format imageFormat);

        //build the texture from color
        //color -> buildColor to build
        //indexColor -> color to index the "buildColor" value
        vk::ImageView buildTextureFromColor(glm::vec4 buildColor, glm::vec4 indexColor);

        bool exist(string path);

        bool exist(shared_ptr<vector<string>> path);

        bool exist(glm::vec4 color);

        string getTimestamp(string filepath);

        int count();

        ~VKTextureManager();
    };
}


#endif //VULKAN_RENDERER_VKTEXTUREMANAGER_H
