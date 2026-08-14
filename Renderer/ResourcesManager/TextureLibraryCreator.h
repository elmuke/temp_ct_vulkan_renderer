//
// Created by Enrique on 17/03/2022.
//

#ifndef VULKAN_RENDERER_TEXTURELIBRARYCREATOR_H
#define VULKAN_RENDERER_TEXTURELIBRARYCREATOR_H

#include <unordered_map>
#include <string>
#include <vulkan/vulkan.hpp>
#include <ResourcesManager/VKTextureManager.h>
using namespace std;

namespace scraphat::render::vulkan
{
    class TextureLibraryCreator
    {
    public:
        TextureLibraryCreator(shared_ptr<VKTextureManager> textureManager);

        void set(string path);

        void set(glm::vec4 color);

        // return the textures library will be used by VKRender as position 0 DescriptorSet..
        shared_ptr<vector<vk::ImageView>> getTexturesLib(bool rebuild = false);

        /*
         * create the textures lib will be used by VKRender as position 0 DescriptorSet..
         * */
        void buildTexturesLib();

        int getTexturePos(string path);
        int getTexturePos(glm::vec4 color);

    private:
        shared_ptr<VKTextureManager> _textureManager;
        unordered_map<string, int> _texturePosition;
        int _textureSize = 0;
        shared_ptr<vector<vk::ImageView>> _texturesLib = nullptr;
    };
}


#endif //VULKAN_RENDERER_TEXTURELIBRARYCREATOR_H
