//
// Created by Enrique on 26/11/2021.
//

#ifndef VULKAN_RENDERER_ITEXTUREDESCRIPTORSET_H
#define VULKAN_RENDERER_ITEXTUREDESCRIPTORSET_H
#include <vulkan/vulkan.hpp>
#include <vector>
#include <Core/Globals.h>
#include <Renderer/Core/Descriptors/IDescriptorSet.h>
using namespace std;

namespace scraphat::render::vulkan
{
    class ITextureDescriptorSet: public IDescriptorSet
    {
    public:
        ITextureDescriptorSet(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout);

        void setSampler(int descIdx, vk::Sampler sampler);

        void setTexture(int descIdx, vk::ImageView imageView, vk::ImageLayout layout=vk::ImageLayout::eShaderReadOnlyOptimal);

        void setTexture(int descIdx, vk::ImageView imageView, vk::Sampler sampler, vk::ImageLayout layout=vk::ImageLayout::eShaderReadOnlyOptimal);


        //virtual void update();
    protected:
        vector<vk::DescriptorImageInfo> _samplers;
        vector<bool> _updatedSampler;

        vector<vk::DescriptorImageInfo> _textures;
        vector<bool> _updatedTextures;
    };
}
#endif //VULKAN_RENDERER_ITEXTUREDESCRIPTORSET_H
