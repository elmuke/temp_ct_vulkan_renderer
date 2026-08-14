//
// Created by Enrique on 27/11/2021.
//

#include "GlobalBuffer.h"

namespace scraphat::render::vulkan
{
    GlobalBuffer::GlobalBuffer(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout):
            IBufferDescriptorSet(globals, descSet, descSetLayout),
            _cameraBuffer(globals, BufferSlotInit::AmountToReserve.globalBufferConfig[GLOBAL_CAMERA_BUFFER]),
            _lightBuffer(globals, BufferSlotInit::AmountToReserve.globalBufferConfig[GLOBAL_LIGHT_BUFFER]),
            _renderParams(globals, BufferSlotInit::AmountToReserve.globalBufferConfig[GLOBAL_RENDER_PARAMS_BUFFER])
    {
        _isBufferDynamic.resize(GLOBAL_BUFFER_SIZE);
        _dirtyBuffer.resize(GLOBAL_BUFFER_SIZE);
        for (int i=0; i<GLOBAL_BUFFER_SIZE; ++i)
        {
            _dirtyBuffer[i] = false;
            _isBufferDynamic[i] = false;
        }
    }

    void* GlobalBuffer::getBuffer(int global_idx)
    {
        switch (global_idx)
        {
            case GLOBAL_CAMERA_BUFFER: return _cameraBuffer.get();
            case GLOBAL_LIGHT_BUFFER: return _lightBuffer.get();
            case GLOBAL_RENDER_PARAMS_BUFFER: return _renderParams.get();
            default:
                return NULL;
        }
    }

    shared_ptr<BufferManager> GlobalBuffer::getBufferManager(int global_idx)
    {
        switch (global_idx)
        {
            case GLOBAL_CAMERA_BUFFER: return _cameraBuffer.getBufferManager();
            case GLOBAL_LIGHT_BUFFER: return _lightBuffer.getBufferManager();
            case GLOBAL_RENDER_PARAMS_BUFFER: return _renderParams.getBufferManager();
            default:
                return NULL;
        }
    }

    void GlobalBuffer::setCamera(glm::vec3 position, float padding, int idx)
    {
        auto buffer = _cameraBuffer.get(idx);
        if (buffer->cameraPosition != position)
        {
            _dirtyBuffer[GLOBAL_CAMERA_BUFFER] = true;
            buffer->cameraPosition = position;
            buffer->padding = padding;
            _needUpdate = true;
        }
    }

    void GlobalBuffer::setLightBuffer(LightBufferType light, int idx)
    {
        auto lightbuffer = _lightBuffer.get(idx);
//        *lightbuffer = light;
//        memcpy(lightbuffer, &light, sizeof(LightBufferType));
        lightbuffer->A = light.A;
        lightbuffer->B = light.B;
        lightbuffer->LIGHT_SIZE = light.LIGHT_SIZE;
        lightbuffer->SPECULAR_POWER = light.SPECULAR_POWER;
        for (int i=0; i<light.LIGHT_SIZE; ++i)
            lightbuffer->Light[i] = light.Light[i];
        _dirtyBuffer[GLOBAL_LIGHT_BUFFER] = true;
        _needUpdate = true;
    }

    void GlobalBuffer::setRenderParamsBuffer(RenderParamsBufferType renderParams, int idx)
    {
        auto buffer = _renderParams.get(idx);
        if (*buffer != renderParams)
        {
            _dirtyBuffer[GLOBAL_RENDER_PARAMS_BUFFER] = true;
            *buffer = renderParams;
            _needUpdate = true;
        }
    }

    void GlobalBuffer::update()
    {
        _needUpdate = false;
        GlobalBufferOffsets globalOffsets;

        for (int i = 0; i < GLOBAL_BUFFER_SIZE; i++)
            if (_dirtyBuffer[i])
            {
                auto currentBuffer = _buffer[i];

                _dirtyBuffer[i] = false;

                auto buffMan = getBufferManager(i);
                int start = buffMan->getFirstIdx();
                int size = buffMan->getTotalInstances();

                //setting up the descriptor type for the write descriptor..
                vk::DescriptorType descriptorType = vk::DescriptorType::eUniformBuffer;
                if (_isBufferDynamic[i])
                    descriptorType = vk::DescriptorType::eUniformBufferDynamic;

                for (int idx = start; idx < size; ++idx)
                {
                    char *data;
                    vmaMapMemory(_allocator, currentBuffer.memoryAllocation, (void **) &data);

                    //setting up the buffer in its position
                    buffMan->setIdx(idx);
                    int paddedBuffOffset = buffMan->getPaddedBufferSize() * idx;
                    data += paddedBuffOffset;

                    memcpy(data, getBuffer(i), globalOffsets.sizeofs[i]);
                    vmaUnmapMemory(_allocator, currentBuffer.memoryAllocation);

                    vk::DescriptorBufferInfo descBuffInfo;
                    descBuffInfo.buffer = currentBuffer.vkBuffer;
                    descBuffInfo.offset = 0;
                    descBuffInfo.range = globalOffsets.sizeofs[i];

                    vk::WriteDescriptorSet writeBuff = _factory->createWriteDescriptorBuffer(
                            descriptorType,
                            _descriptorSet,
                            &descBuffInfo,
                            i);

                    _globals->getCore()->vkDevice.updateDescriptorSets(1, &writeBuff, 0, nullptr);
                    //writeDesc.push_back(writeBuff);
                }
            }
    }
}