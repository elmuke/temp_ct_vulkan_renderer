//
// Created by Enrique on 27/10/2021.
//

#ifndef VULKAN_RENDERER_DESCRIPTORMANAGER_H
#define VULKAN_RENDERER_DESCRIPTORMANAGER_H

#include <vulkan/vulkan.hpp>
#include <Def/BufferType.h>
#include <Def/AllocatedStructs.h>
#include <Def/BufferSlotInit.h>
#include <Core/Globals.h>
#include <Renderer/Core/Descriptors/IDescriptorSet.h>
#include <Renderer/Core/Descriptors/IBufferDescriptorSet.h>
#include <Renderer/Core/Descriptors/FrameBuffer.h>
#include <Renderer/Core/Descriptors/GlobalBuffer.h>
#include <Renderer/Core/Descriptors/ITextureDescriptorSet.h>
#include <Renderer/Core/Descriptors/CubeBoxDescriptorSet.h>
#include <Renderer/Core/ObjectManagement/VKDeviceChildDestroyer.h>
#include <Factory/VKFactory.h>
using namespace std;

namespace scraphat::render::vulkan
{
    class DescriptorManager
    {
    public:
        DescriptorManager(shared_ptr<Globals> globals);

        void init();

        void initTextureLibrary();

        void setTextureLibrary(shared_ptr<vector<vk::ImageView>> textureLibrary);

        //set the albedo sampler
        void setAlbedoSampler(vk::Sampler albedo);

        //set the normal map sampler
        void setNMapSampler(vk::Sampler nMap);

        void setDescriptorPool(vk::DescriptorPool descriptorPool);

        shared_ptr<IDescriptorSet> getDescriptorSet(int bindIndex, int position = 0);
        vk::DescriptorPool getDescriptorPool();
        shared_ptr<vector<vk::DescriptorSetLayout>> getDescSetsLayout();

        //will return new descriptor set, from layout of "binding"
        shared_ptr<IDescriptorSet> createNewDescriptorSet(int bufferTrackerIdx, int binding);

        vk::DescriptorSetLayout getDescriptorSetLayout(int binding);

        shared_ptr<FrameBuffer> getFrameBuffer(int bindIndex, int position = 0);
        shared_ptr<GlobalBuffer> getGlobalBuffer(int bindIndex, int position = 0);
        shared_ptr<ITextureDescriptorSet> getTextureDescSet(int bindIndex, int position = 0);
        shared_ptr<CubeBoxDescriptorSet> getCubeBoxDescSet(int bindIndex, int position = 0);

        void update();
        ~DescriptorManager();

    protected:
        shared_ptr<IDescriptorSet> createIDescriptorSet(int binding, vk::DescriptorSet descSet);

        BufferConfiguration _amountToReserve;
        size_t padUniformBufferSize(size_t originalSize) const;

        void createDescriptors();
        void createWriteDescriptors();
        void createGlobalBufferLayouts();
        void createFrameBufferLayouts();
        void createTextureArrayLayout();
        void createTextureBufferLayout();
        void createTemporalDescSetLayout();
        void createCubeMapDescriptorSetLayout();

        void createDefaultWriteGlobal(const shared_ptr<IBufferDescriptorSet>& descSet);
        void createDefaultWriteFB(const shared_ptr<IBufferDescriptorSet>& descSet);
        void createDefaultWriteTextureLibrary(const shared_ptr<IDescriptorSet>& descSet);
        void createDefaultWritePBRText(const shared_ptr<IDescriptorSet>& descSet);
        void createDefaultWriteTemporal(const shared_ptr<IDescriptorSet>& descSet);
        void createDefaultWriteCubeMap(const shared_ptr<IDescriptorSet>& descSet);

        //the texture _image info to create the array of texturesIdx..
        vector<vk::DescriptorImageInfo> _descImageInfo;
        vk::Sampler _albedoSampler;
        vk::Sampler _nMapSampler;

        /*************************** REFERENCES ********************************/
        //ref to globals vars
        shared_ptr<Globals> _globals;
        vk::Device _device;
        shared_ptr<IResourceFactory> _factory;
        shared_ptr<vector<vk::ImageView>> _textureLibrary;
        vk::DescriptorPool _descriptorPool;
        vk::PhysicalDeviceProperties _gpuProperties;
        /**************************** DESCRIPTORS LAYOUT AND SET ***************/

        vk::ImageView _defaultTexture;

        //descriptor sets
        unordered_map<int, vector<shared_ptr<IDescriptorSet>> > _descSets;

        //the sets layout to add to each filter's layout
        shared_ptr<vector<vk::DescriptorSetLayout>> _descSetsLayout;
        shared_ptr<DeletorQueue> _deletorQueue;

    };
}

#endif //VULKAN_RENDERER_DESCRIPTORMANAGER_H
