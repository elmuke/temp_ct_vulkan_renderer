//
// Created by Enrique on 26/01/2022.
//

#include "TextureConfigLoader.h"

namespace scraphat::render::vulkan
{
    TextureConfigLoader::TextureConfigLoader()
    {
        _materialManager = make_shared<MaterialManager>();
    }

    void TextureConfigLoader::setFilename(string infTextureFile)
    {
        _fullFilename = infTextureFile;

        size_t found;
        found = _fullFilename.find_last_of("/\\");
        _path = _fullFilename.substr(0, found) + '\\';
        _file = _fullFilename.substr(found + 1);
    }

    void TextureConfigLoader::read()
    {
        _infTextureReader.setFilename(_path, _file);
        _infTextureReader.setMaterialManager(_materialManager);
        _infTextureReader.fill();

        _fileVersion = _infTextureReader.getFileVersion();
        _texturesPath = make_shared< vector<TextureDescription>>();
        _texturesPath->reserve(_materialManager->getSlotNumber());

        for (int i = 0; i < _materialManager->getMaterialQtty(); i++)
        {
            auto mat = _materialManager->getMaterialByIdx(i);
            auto slots = mat->getSlots();
            if (slots != nullptr)
                for (int j = 0; j < slots->size(); j++)
                    if (slots->at(j) != nullptr)
                    {
                        if (slots->at(j)->getTextureType() == TEXTURE_CONFIG::TYPE_FILE_PATH)
                        {
                            if (_textureTypeMap.find(slots->at(j)->getPath()) == _textureTypeMap.end())
                            {
                                _texturesPath->push_back(TextureDescription(slots->at(j)->getPath(),
                                                                            slots->at(j)->getTextureFormat() == TEXTURE_FORMAT::TEXTURE_RGB ?
                                                                            TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_RGB :
                                                                            TextureDescription::TEXTURE_DESC_FORMAT::TEXTURE_SRGB));

                                _textureTypeMap[slots->at(j)->getPath()] = true;
                            }
                        }
                        else
                            {
                                glm::vec4 color, rgbColor;
                                color = glm::vec4(slots->at(j)->getColor().r, slots->at(j)->getColor().g, slots->at(j)->getColor().b, slots->at(j)->getColor().a);

                                //check if texture type is SRGB or RGB to convert to RGB
                                /*

                                auto color = glm::vec4(slots->at(j)->getColor().r, slots->at(j)->getColor().g, slots->at(j)->getColor().b, slots->at(j)->getColor().a);*/
                                if (slots->at(j)->getTextureFormat() == TEXTURE_FORMAT::TEXTURE_SRGB)
                                    rgbColor = ColorConversion::convertSRGBtoRGB(color);
                                else
                                    rgbColor = color;

                                auto strColor = StringUtils::getStringFromColor(color);
                                if (_textureTypeMap.find(strColor) == _textureTypeMap.end())
                                {
                                    _texturesPath->push_back(TextureDescription(rgbColor));
                                    _textureTypeMap[strColor] = true;
                                }
                            }
                    }
        }
    }

    //list of textures description
    shared_ptr<vector<TextureDescription>> TextureConfigLoader::getTextures()
    {
        return _texturesPath;
    }
}
