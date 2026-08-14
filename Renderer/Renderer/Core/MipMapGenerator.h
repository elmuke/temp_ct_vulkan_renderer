//
// Created by Enrique on 15/05/2022.
//

#ifndef VULKAN_TOOLS_MIPMAPGENERATOR_H
#define VULKAN_TOOLS_MIPMAPGENERATOR_H
#include <vulkan/vulkan.hpp>
#include "VKCommand.h"
#include <Core/Globals.h>
#include <iostream>

using namespace std;

/*
 * Class to generate the mips of a previous texture with reserved amount of mips...
 * When texture is created nearly all the time textures will only have images of same size readed from disk
 * Here it is needed that texture be created with amount of mips to generate it here...
 * INPUT LAYOUT: SHADER_READ_ONLY
 * OUTPUT LAYOUT: SHADER_READ_ONLY
 * */

namespace scraphat::render::vulkan
{
    //TODO: generate a new image when amount mips is different than image.subresouce.mips
    class MipMapGenerator
    {
    public:
        MipMapGenerator(shared_ptr<Globals> globals);
        void setMips(int amountMips);
        void setImage(AllocatedImage image);
        void generate();

    private:
        VKCommand _command;
        AllocatedImage _mipMapImage;
        int _amountMips;
        shared_ptr<Globals> _globals;
        vk::ImageMemoryBarrier _barrier;
    };

}

#endif //VULKAN_TOOLS_MIPMAPGENERATOR_H
