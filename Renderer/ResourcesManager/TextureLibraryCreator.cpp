//
// Created by Enrique on 17/03/2022.
//

#include "TextureLibraryCreator.h"
namespace scraphat::render::vulkan
{
    TextureLibraryCreator::TextureLibraryCreator(shared_ptr<VKTextureManager> textureManager)
    {
        _textureManager = textureManager;
    }

    void TextureLibraryCreator::set(string path)
    {
        if (_texturePosition.find(path) == _texturePosition.end())
            _texturePosition[path] = _textureSize++;
    }

    void TextureLibraryCreator::set(glm::vec4 color)
    {
        string c = StringUtils::getStringFromColor(color);
        if (_texturePosition.find(c) == _texturePosition.end())
            _texturePosition[c] = _textureSize++;
    }

    int TextureLibraryCreator::getTexturePos(string path)
    {
        return _texturePosition[path];
    }

    int TextureLibraryCreator::getTexturePos(glm::vec4 color)
    {
        string c = StringUtils::getStringFromColor(color);
        return _texturePosition[c];
    }

    shared_ptr<vector<vk::ImageView>> TextureLibraryCreator::getTexturesLib(bool rebuild)
    {
        if (_texturesLib == nullptr || rebuild)
            buildTexturesLib();

        return _texturesLib;
    }

    void TextureLibraryCreator::buildTexturesLib()
    {
        _texturesLib = make_shared<vector<vk::ImageView>>();
        _texturesLib->resize(_texturePosition.size());

        unordered_map<string, int>::iterator posIt = _texturePosition.begin();
        for (;posIt != _texturePosition.end(); ++posIt)
        {
            if (_textureManager->exist(posIt->first))
                _texturesLib->at(posIt->second) = _textureManager->getImageView(posIt->first);
            else
                _texturesLib->at(posIt->second) = _textureManager->getImageView(glm::vec4(0, 0, 0, 0));
        }
    }

}