//
// Created by Enrique on 26/01/2022.
//

#ifndef VULKAN_RENDERER_TEXTURECONFIGLOADER_H
#define VULKAN_RENDERER_TEXTURECONFIGLOADER_H

#include <Texture/MaterialManager.h>
#include <File/InfTextureReader.h>
#include <Export/TextureDescription.h>
#include "VKTextureManager.h"
#include <Utils/ColorConversion.h>
#include <unordered_map>
#include <string>
#include <memory>

using namespace std;
namespace scraphat::render::vulkan
{
    /*
    class to read texture config file and create a list of
    ResourcesLoader::TextureDesc to be used by ResourcesLoader to load textures
    */
    class TextureConfigLoader
    {
        MaterialManager::SPtr _materialManager;

        InfTextureReader _infTextureReader;

        string _fullFilename, _path, _file;

        int _fileVersion;

        shared_ptr<vector<TextureDescription>> _texturesPath;
        unordered_map<string, bool> _textureTypeMap;

    public:
        TextureConfigLoader();

        //texture filename (full filename, path included)
        void setFilename(string infTextureFile);

        //read the file and create a list of ResourcesLoader::TextureDesc
        void read();

        //list of textures description
        shared_ptr<vector<TextureDescription>> getTextures();

    };
}


#endif //VULKAN_RENDERER_TEXTURECONFIGLOADER_H
