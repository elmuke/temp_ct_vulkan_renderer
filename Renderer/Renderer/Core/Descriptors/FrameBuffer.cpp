//
// Created by Enrique on 27/11/2021.
//

#include "FrameBuffer.h"
namespace scraphat::render::vulkan
{
    FrameBuffer::FrameBuffer(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout):
            IBufferDescriptorSet(globals, descSet, descSetLayout),
            _projectionsBuffer(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_PROJECTIONS_BUFFER]),
            _shaderBuffer(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_SHADER_BUFFER]),
            _doubleSided(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_DOUBLESIDED_BUFFER]),
            _gaussianBuffer(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_GAUSSIAN_DISTRIBUTION_BUFFER]),
            _resolutionBuffer(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_RESOLUTION_BUFFER]),
            _poissonBuffer(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_POISSON_KERNEL_BUFFER]),
            _modelBuffer(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_MODEL_BUFFER])
    {
        _shaderBuffer.get()->A = glm::vec4(0, 0, 0, 0);
        _modelBuffer.get()->A = glm::vec4(-1, -1, -1, -1);
        _dirtyBuffer.resize(FB_BUFFER_SIZE);
        _isBufferDynamic.resize(FB_BUFFER_SIZE);
        for (int i=0; i<FB_BUFFER_SIZE; ++i)
        {
            _dirtyBuffer[i] = false;
            _isBufferDynamic[i] = true;
        }
    }

    void* FrameBuffer::getBuffer(int fb_idx)
    {
        switch (fb_idx)
        {
            case FB_PROJECTIONS_BUFFER:
                return _projectionsBuffer.get();
            case FB_SHADER_BUFFER:
                return _shaderBuffer.get();
            case FB_DOUBLESIDED_BUFFER:
                return _doubleSided.get();
            case FB_RESOLUTION_BUFFER:
                return _resolutionBuffer.get();
            case FB_POISSON_KERNEL_BUFFER:
                return _poissonBuffer.get();
            case FB_GAUSSIAN_DISTRIBUTION_BUFFER:
                return _gaussianBuffer.get();
            case FB_MODEL_BUFFER:
                return _modelBuffer.get();
            default:
                return NULL;
        }
    }

    shared_ptr<BufferManager> FrameBuffer::getBufferManager(int fb_idx)
    {
        switch (fb_idx)
        {
            case FB_PROJECTIONS_BUFFER:
                return _projectionsBuffer.getBufferManager();
            case FB_SHADER_BUFFER:
                return _shaderBuffer.getBufferManager();
            case FB_DOUBLESIDED_BUFFER:
                return _doubleSided.getBufferManager();
            case FB_RESOLUTION_BUFFER:
                return _resolutionBuffer.getBufferManager();
            case FB_POISSON_KERNEL_BUFFER:
                return _poissonBuffer.getBufferManager();
            case FB_GAUSSIAN_DISTRIBUTION_BUFFER:
                return _gaussianBuffer.getBufferManager();
            case FB_MODEL_BUFFER:
                return _modelBuffer.getBufferManager();
            default:
                return NULL;
        }
    }

    void FrameBuffer::setProjections(glm::mat4x4 vp, int idx)
    {
        _projectionsBuffer.get(idx)->vp = vp;
        _dirtyBuffer[FB_PROJECTIONS_BUFFER] = true;
        _needUpdate = true;
    }

    void FrameBuffer::setProjections(shared_ptr<Projections> proj, int idx)
    {
        _projectionsBuffer.get(idx)->vp = proj->projection * proj->view;
        _dirtyBuffer[FB_PROJECTIONS_BUFFER] = true;
        _needUpdate = true;
    }

    void FrameBuffer::setDoubleSided(glm::vec4 normal, int idx)
    {
        auto buffer = _doubleSided.get(idx);
        if (buffer->normal != normal)
        {
            buffer->normal = normal;
            _dirtyBuffer[FB_DOUBLESIDED_BUFFER] = true;
            _needUpdate = true;
        }
    }

    void FrameBuffer::setResolutionBuffer(ResolutionBufferType res, int idx)
    {
        auto buffer = _resolutionBuffer.get(idx);
        if ((buffer->currentResolution != res.currentResolution) ||
            (buffer->shadowMapResolution != res.shadowMapResolution))
        {
            _dirtyBuffer[FB_RESOLUTION_BUFFER] = true;
            *buffer = res;
            _needUpdate = true;
        }
    }



    void FrameBuffer::setShaderBuffer(ShaderBufferType shaderBuffer, int idx)
    {
        auto buffer = _shaderBuffer.get(idx);
        if (*buffer != shaderBuffer)
        {
            *buffer = shaderBuffer;
            _dirtyBuffer[FB_SHADER_BUFFER] = true;
            _needUpdate = true;
        }
    }

    void FrameBuffer::setPoissonBuffer(PoissonBufferType poisson, int idx)
    {
        *_poissonBuffer.get(idx) = poisson;
        _dirtyBuffer[FB_POISSON_KERNEL_BUFFER] = true;
        _needUpdate = true;
    }

    void  FrameBuffer::setGaussianBuffer(GaussianBufferType blurBuffer, int idx)
    {
        *_gaussianBuffer.get(idx) = blurBuffer;
        _dirtyBuffer[FB_GAUSSIAN_DISTRIBUTION_BUFFER] = true;
        _needUpdate = true;
    }

    void FrameBuffer::setModelBuffer(ModelBufferType modelBuffer, int idx)
    {
        auto modelBuff = _modelBuffer.get(idx);
        if (modelBuff->A.x != modelBuffer.A.x ||
            modelBuff->A.y != modelBuffer.A.y ||
            modelBuff->A.z != modelBuffer.A.z ||
            modelBuff->A.w != modelBuffer.A.w)
        {
            *modelBuff = modelBuffer;
            _dirtyBuffer[FB_MODEL_BUFFER] = true;
            _needUpdate = true;
        }
    }

    void FrameBuffer::update()
    {
        _needUpdate = false;
        FrameBufferOffsets fbOffsets;

        for (int i=0; i<FB_BUFFER_SIZE; i++)
            if (_dirtyBuffer[i])
            {
                _dirtyBuffer[i] = false;
                auto currentBuffer = _buffer[i];

                auto buffMan = getBufferManager(i);
                int start = buffMan->getFirstIdx();
                int size = buffMan->getTotalInstances();

                //setting up the descriptor type for the write descriptor..
                vk::DescriptorType descriptorType = vk::DescriptorType::eUniformBuffer;
                if (_isBufferDynamic[i])
                    descriptorType = vk::DescriptorType::eUniformBufferDynamic;

                for (int idx=start; idx<size; ++idx)
                {
                    char *data;
                    vmaMapMemory(_allocator, currentBuffer.memoryAllocation, (void **) &data);

                    //setting up the buffer in its position
                    buffMan->setIdx(idx);
                    int paddedBuffOffset = buffMan->getPaddedBufferSize() * idx;
                    data += paddedBuffOffset;

                    memcpy(data, getBuffer(i), fbOffsets.sizeofs[i]);
                    vmaUnmapMemory(_allocator, currentBuffer.memoryAllocation);

                    //The calculation of the buffer seems to be:
                    //offset + dynamic offset write range of bytes..
                    vk::DescriptorBufferInfo descBuffInfo;
                    descBuffInfo.buffer = currentBuffer.vkBuffer;
                    descBuffInfo.offset = 0;
                    descBuffInfo.range = fbOffsets.sizeofs[i];

                    vk::WriteDescriptorSet writeBuff = _factory->createWriteDescriptorBuffer(
                            descriptorType,
                            _descriptorSet,
                            &descBuffInfo,
                            i);

                    _globals->getCore()->vkDevice.updateDescriptorSets(1, &writeBuff, 0, nullptr);
//writeDesc.push_back(writeBuff);
                }
            }
        /*if (writeDesc.size() > 0)
            _globals->getCore()->vkDevice.updateDescriptorSets(writeDesc.size(), writeDesc.data(), 0, nullptr);
        */
    }
}
              