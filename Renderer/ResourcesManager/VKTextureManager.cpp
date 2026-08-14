//
// Created by Enrique on 18/07/2021.
//

#include "VKTextureManager.h"
namespace scraphat::render::vulkan {
    VKTextureManager::VKTextureManager(shared_ptr<VKCore> core) {
        _deletorQueue = make_shared<DeletorQueue>();

        _factory = make_shared<VKFactory>(core, _deletorQueue, true);
    }

/*
	void VKTextureManager::set(string path, vk::ImageView texture)
	{
		_texturePosition[path] = _pathTexture.size();
		_pathTexture[path] = texture;

	}

	void VKTextureManager::set(glm::vec4 color, vk::ImageView texture)
	{
		string c = getStringFromColor(color);
		_texturePosition[c] = _pathTexture.size();
		_pathTexture[c] = texture;

	}
*/
    vk::ImageView VKTextureManager::getImageView(string path) {
        //does not exists
        if (_pathTextureIV.find(path) == _pathTextureIV.end()) {
            return nullptr;
            /*
			vk::ImageView resource = _factory->buildTextureFromFile(path.c_str());
            _texturePosition[path] = _pathTexture.size();
			_pathTexture[path] = resource;*/
        }
        return _pathTextureIV[path];
    }

    vk::ImageView VKTextureManager::getImageView(glm::vec4 color) {
        string c = StringUtils::getStringFromColor(color);
        //does not exists
        if (_pathTextureIV.find(c) == _pathTextureIV.end()) {
            return nullptr;
            /*vk::ImageView resource;
            resource = _factory->buildTextureFromColor(glm::vec4(color.x, color.y, color.z, color.w));
            _texturePosition[c] = _pathTexture.size();
            _pathTexture[c] = resource;*/
        }

        return _pathTextureIV[c];
    }

    vk::ImageView VKTextureManager::getImageView(shared_ptr<vector<string>> path) {
        string c = StringUtils::getStringFromManyPath(path);
        //does not exists
        if (_pathTextureIV.find(c) == _pathTextureIV.end()) {
            return nullptr;
            /*vk::ImageView resource;
            resource = _factory->buildTextureFromColor(glm::vec4(color.x, color.y, color.z, color.w));
            _texturePosition[c] = _pathTexture.size();
            _pathTexture[c] = resource;*/
        }

        return _pathTextureIV[c];
    }

    AllocatedImage VKTextureManager::getImage(string path) {
        //does not exists
        if (_pathTexture.find(path) == _pathTexture.end())
            return AllocatedImage();

        return _pathTexture[path];
    }

    AllocatedImage VKTextureManager::getImage(glm::vec4 color) {
        string c = StringUtils::getStringFromColor(color);

        //does not exists
        if (_pathTexture.find(c) == _pathTexture.end())
            return AllocatedImage();

        return _pathTexture[c];
    }

    AllocatedImage VKTextureManager::getImage(shared_ptr<vector<string>> path) {
        string p = StringUtils::getStringFromManyPath(path);

        //does not exists
        if (_pathTexture.find(p) == _pathTexture.end())
            return AllocatedImage();

        return _pathTexture[p];
    }

    string VKTextureManager::getName(string path)
    {
        auto time = getTimestamp(path);
        return path + "_" + time;
    }


    vk::ImageView VKTextureManager::buildCubeMapFromFiles(shared_ptr<vector<string>> path,
                                                          vk::Format formatToLoad,
                                                          int mips) {
        string p = StringUtils::getStringFromManyPath(path);
        auto image = _factory->buildCubeMapFromFiles(path, formatToLoad, mips);
        auto imageView = _factory->buildImageView(image,
                                                  vk::ImageViewType::eCube,
                                                  formatToLoad);
        _pathTextureIV[p] = imageView;
        _pathTexture[p] = image;
        return imageView;
    }

    vk::ImageView VKTextureManager::buildHDRFromFile(string path, vk::Format imageFormat) {
        auto image = _factory->buildHDRFromFile(path, imageFormat);
        auto imageCI = _factory->createImageViewCI(image.vkImage, imageFormat, vk::ImageAspectFlagBits::eColor);
        auto imageView = _factory->buildImageView(imageCI);
        _pathTextureIV[path] = imageView;
        _pathTexture[path] = image;
        return imageView;
    }

    vk::ImageView VKTextureManager::buildCubeBoxWithMipsFromFile(
            shared_ptr<unordered_map<int, shared_ptr<vector<string>>>> mipSizePath,
            vk::Format formatToLoad) {
        auto it = mipSizePath->begin();
        string p = StringUtils::getStringFromManyPath(it->second);
        auto image = _factory->buildCubeBoxWithMipsFromFile(mipSizePath, formatToLoad);
        auto imageView = _factory->buildImageView(image,
                                                  vk::ImageViewType::eCube,
                                                  formatToLoad);
        _pathTextureIV[p] = imageView;
        _pathTexture[p] = image;
        return imageView;
    }

    vk::ImageView VKTextureManager::buildTextureFromFile(string path, vk::Format imageFormat)
    {
        auto image = _factory->buildImageFromFile(path, imageFormat);
        auto timestamp = getTimestamp(path);
        auto imageCI = _factory->createImageViewCI(image.vkImage, imageFormat, vk::ImageAspectFlagBits::eColor);
        auto imageView = _factory->buildImageView(imageCI);
        _pathTextureIV[path] = imageView;
        _pathTexture[path] = image;
        return imageView;
    }

    vk::ImageView VKTextureManager::buildTextureFromColor(glm::vec4 buildColor, glm::vec4 indexColor) {
        string c = StringUtils::getStringFromColor(indexColor);

        auto image = _factory->buildImageFromColor(buildColor);
        auto imageViewCI = _factory->createImageViewCI(image.vkImage, vk::Format::eR32G32B32A32Sfloat,
                                                       vk::ImageAspectFlagBits::eColor);
        auto imageView = _factory->buildImageView(imageViewCI);
        _pathTextureIV[c] = imageView;
        _pathTexture[c] = image;
        return imageView;
    }

    bool VKTextureManager::exist(string path) {
        return _pathTexture.find(path) != _pathTexture.end();
    }

    bool VKTextureManager::exist(shared_ptr<vector<string>> path) {
        return _pathTexture.find(StringUtils::getStringFromManyPath(path)) != _pathTexture.end();
    }

    bool VKTextureManager::exist(glm::vec4 color) {
        return _pathTexture.find(StringUtils::getStringFromColor(color)) != _pathTexture.end();
    }

    string VKTextureManager::getTimestamp(string filepath)
    {
        struct stat FileAttrib;

        if (stat(filepath.c_str(), &FileAttrib) < 0)
            return "0";

        return to_string(FileAttrib.st_mtime);
    }

    int VKTextureManager::count()
    {
        return _pathTexture.size();
    }

    VKTextureManager::~VKTextureManager()
    {
        _deletorQueue->flush();
    }

}