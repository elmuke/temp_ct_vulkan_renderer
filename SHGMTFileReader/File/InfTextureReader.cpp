#include "InfTextureReader.h"
#include <filesystem>
#include <iostream>
#include <cstdint>
#include <cstring>
#include <algorithm>

InfTextureReader::InfTextureReader() {
    _startIdxToFill = 0;
}

string InfTextureReader::getAbsolutePath(string relative) {
    std::replace(relative.begin(), relative.end(), '\\', '/');
    auto path = std::filesystem::absolute(relative);

// TODO: check path to lower
//	string toLower = "";
//	toLower.reserve(path.string().size());
//	for (int x = 0; x < path.string().size(); x++)
//		toLower.push_back(tolower(path.string().at(x)));

    return path.generic_string();
}

void InfTextureReader::readHeader() {
    char header[12];
    header[11] = '\0';

    //reading the section size
    _file->read(header, 11);
    if (strcmp(header, "INFTEXTURES") == 0)

        _fileVersion = 1;
        //	throw new exception("ERROR, no header INFTEXTURES");
    else if (strcmp(header, "INFTEXTURE2") == 0)
        _fileVersion = 2;
}

void InfTextureReader::setFilename(string path, string filename) {
    _path = path;
    _filename = filename;
    _file = make_shared<ifstream>(_path + _filename, std::ios::in | std::ios::binary);
}

TextureSlot::SPtr InfTextureReader::readSlot() {
    unsigned char type = _buffer->readUnsignedChar();
    unsigned char pathSize;
    string path;
    unsigned char r, g, b, a;
    TextureSlot::SPtr textureMap = nullptr;
    string absolutePath;

    switch (type) {
        case 1:
            pathSize = _buffer->readUnsignedChar();
            if (pathSize < 0) {
                throw "size of the path is < 0";
            }

            path = _buffer->readString(pathSize);
            absolutePath = getAbsolutePath(_path + path);
            textureMap = make_shared<TextureSlot>(absolutePath);

            break;
        case 2:
            r = _buffer->readUnsignedChar();
            g = _buffer->readUnsignedChar();
            b = _buffer->readUnsignedChar();
            a = _buffer->readUnsignedChar();
            textureMap = make_shared<TextureSlot>(r, g, b, a);
            break;

            //case 0: null
        default:
            break;
    }

    return textureMap;

}

void InfTextureReader::readSlots() {
    char size[5];
    //reading the section size
    _file->read(size, 4);
    _sectionSize = StrConverter::getUnsignedInt(size);

    //instantiating the buffered reader
    _buffer = make_unique<FileBuffer>(_sectionSize);
    char *buffer = _buffer->getBufferToStore();

    //read the full section..
    _file->read(buffer, sizeof(char) * _sectionSize);

    auto slotMan = _material->getSlotManager();

    //reading the number of the slots
    _slotNumbers = _buffer->readUnsignedInt();
    for (unsigned int i = 0; i < _slotNumbers; i++)
        slotMan->addSlot(readSlot());
}

void InfTextureReader::readMaterialDef() {
    _materialQtty = _buffer->readUnsignedInt();
    _material->setMaterialSize(_materialQtty);
    auto slotMan = _material->getSlotManager();
    for (unsigned int i = 0; i < _materialQtty; i++) {
        unsigned int matId = _buffer->readUnsignedInt();
        unsigned int txtQtty = _buffer->readUnsignedChar();
        Material::SPtr material = make_shared<Material>();
        material->setID(matId);
        for (unsigned int j = 0; j < txtQtty; j++) {
            //read the texture
            unsigned int slotNumber = _buffer->readUnsignedInt();

            //getting the texture type
            TEXTURE_TYPE type = static_cast<TEXTURE_TYPE>(j);

            //now each texture can be loaded same as RGB as SRGB
            //in case of colors SRGB will be converted to RGB
            auto slot = slotMan->getSlot(slotNumber);
            if (slot != nullptr)
                if (type == TEXTURE_TYPE::TEXTURE_ALBEDO || type == TEXTURE_TYPE::TEXTURE_MIXING ||
                    type == TEXTURE_TYPE::TEXTURE_SOLID) {
                    if (_fileVersion == 2)
                        slot->setTextureFormat(TEXTURE_FORMAT::TEXTURE_SRGB);
                }

            material->setDescription("name");
            material->addSlot(type, slot);
        }
        _material->addMaterial(material);
    }
}

void InfTextureReader::setStartIdxToFill(int meshIdx) {
    _startIdxToFill = meshIdx;
}

void InfTextureReader::fill() {
    readHeader();
    readSlots();
    readMaterialDef();
}

void InfTextureReader::skip() {
    char size[5];
    //reading the section size
    _file->read(size, 4);
    _sectionSize = StrConverter::getUnsignedInt(size);

    char *tempR = new char[_sectionSize + 1];
    _file->read(tempR, _sectionSize);
    delete[] tempR;
}

MaterialManager::SPtr InfTextureReader::getMaterialManager() {
    return _material;
}

void InfTextureReader::setMaterialManager(MaterialManager::SPtr matMan) {
    _material = matMan;
}

int InfTextureReader::getFileVersion() {
    return _fileVersion;
}

