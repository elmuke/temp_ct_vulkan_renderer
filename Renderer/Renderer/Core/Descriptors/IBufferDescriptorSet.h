//
// Created by Enrique on 27/11/2021.
//

#ifndef VULKAN_RENDERER_IBUFFERDESCRIPTORSET_H
#define VULKAN_RENDERER_IBUFFERDESCRIPTORSET_H
#include <vulkan/vulkan.hpp>
#include <Core/Globals.h>
#include <Renderer/Core/Descriptors/IDescriptorSet.h>
#include <Renderer/Core/BufferManager.h>

using namespace std;
namespace scraphat::render::vulkan
{
    class IBufferDescriptorSet: public IDescriptorSet
    {
    public:
        IBufferDescriptorSet(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout);

        virtual void* getBuffer(int buffer_idx) = 0;
        virtual shared_ptr<BufferManager> getBufferManager(int global_idx) = 0;
        virtual void update() = 0;
        bool isBufferDynamic(int idx);
        int getFrameDynamicBuffers();

        void setBuffer(int binding, AllocatedBuffer buffer);

    protected:
        vector<bool> _dirtyBuffer;
        VmaAllocator _allocator;
        shared_ptr<IResourceFactory> _factory;
        unordered_map<int, AllocatedBuffer> _buffer;

        //position 1
        //used for the update method of the buffer to use update eUniformBufferDynamic or eUniformBuffer
        vector<bool> _isBufferDynamic;
        int _amountDynamicBuffers = 0;

    };
}

#endif //VULKAN_RENDERER_IBUFFERDESCRIPTORSET_H
