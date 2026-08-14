//
// Created by Enrique on 05/10/2021.
//

#include "IRenderPass.h"

#include <utility>
namespace scraphat::render::vulkan
{
    IRenderPass::IRenderPass(shared_ptr<Globals> globals,
                             int bufferingFrames,
                             SCREEN_RENDER_TYPE renderType)
    {
        _bufferingFrames = bufferingFrames;
        _globals = globals;
        _device = _globals->getCore()->vkDevice;

        _deletorQueue = make_shared<DeletorQueue>();

        _factory = make_shared<VKFactory>(_globals->getCore(), _deletorQueue, true);

        _descManager.resize(_bufferingFrames);

        _colorAttachments.resize(_bufferingFrames);
        _depthAttachments.resize(_bufferingFrames);

        //copy current state of the buffer tracker
        _globals->getCore()->bufferTracker->copyCurrentState(_bufferConfigSlots);

        //copy the current state of the descriptor sets..
        _globals->getCore()->descriptorTracker->copyCurrentState(_descConfig);
        _usedFBSlots.reserve(FB_BUFFER_SIZE);

        //save and create the Screen Render Type
        _screenRenderType = renderType;
        createScreenRenderType();

        memset(_usedDescriptorSets, 0, sizeof(_usedDescriptorSets));

    }

    void IRenderPass::setScreenRenderType(SCREEN_RENDER_TYPE screenRenderType)
    {
        _screenRenderType = screenRenderType;
    }

    SCREEN_RENDER_TYPE IRenderPass::getScreenRenderType()
    {
        return _screenRenderType;
    }

    void IRenderPass::bind(vk::CommandBuffer commandBuffer)
    {
        auto pipeline = _screenRenderPass->getPipeline();
        commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, pipeline->getPipeline());

        if (_usedDescriptorSets[GLOBAL_BUFFER_BINDING])
        {
            auto globalDesc = _descManager[_bufferingIdx]->getDescriptorSet(
                    GLOBAL_BUFFER_BINDING,
                    _descConfig.slots[GLOBAL_BUFFER_BINDING])->getDescSet();

            //binding the global buffers in 1 position
            commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                             pipeline->getPipelineLayout(),
                                             GLOBAL_BUFFER_BINDING,
                                             1,
                                             &globalDesc,
                                             0,
                                             nullptr
            );
        }

        if (_usedDescriptorSets[FB_BINDING])
        {
            auto frameDesc = _descManager[_bufferingIdx]->getDescriptorSet(
                    FB_BINDING,
                    _descConfig.slots[FB_BINDING])->getDescSet();

            calculateDynamicFBOffsets();

            //binding the frame buffers in 2 position
            commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                             pipeline->getPipelineLayout(),
                                             FB_BINDING,
                                             1,
                                             &frameDesc,
                                             FB_BUFFER_SIZE,
                                             _dynamicFBOffsets
            );
        }

        if (_usedDescriptorSets[TEXTURE_LIBRARY_BUFFER_BINDING])
        {
            auto textLibDesc = _descManager[_bufferingIdx]->getDescriptorSet(
                    TEXTURE_LIBRARY_BUFFER_BINDING,
                    _descConfig.slots[TEXTURE_LIBRARY_BUFFER_BINDING])->getDescSet();
            //binding the global texturesIdx in 0 position
            commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                             pipeline->getPipelineLayout(),
                                             TEXTURE_LIBRARY_BUFFER_BINDING,
                                             1,
                                             &textLibDesc,
                                             0,
                                             nullptr
            );
        }

        if (_usedDescriptorSets[PBR_TEXTURE_BUFFER_BINDING])
        {
            auto textFrameDesc = _descManager[_bufferingIdx]->getDescriptorSet(
                    PBR_TEXTURE_BUFFER_BINDING,
                    _descConfig.slots[PBR_TEXTURE_BUFFER_BINDING])->getDescSet();
            commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                             pipeline->getPipelineLayout(),
                                             PBR_TEXTURE_BUFFER_BINDING,
                                             1,
                                             &textFrameDesc,
                                             0,
                                             nullptr
            );
        }

        if (_usedDescriptorSets[TEMPORAL_SET_BINDING])
        {
            auto tempDesc = _descManager[_bufferingIdx]->getDescriptorSet(
                    TEMPORAL_SET_BINDING,
                    _descConfig.slots[TEMPORAL_SET_BINDING])->getDescSet();

            commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                             pipeline->getPipelineLayout(),
                                             TEMPORAL_SET_BINDING,
                                             1,
                                             &tempDesc,
                                             0,
                                             nullptr
            );
        }

        if (_usedDescriptorSets[CUBEBOX_SET_BINDING])
        {
            auto cubeBox = _descManager[_bufferingIdx]->getDescriptorSet(
                    CUBEBOX_SET_BINDING,
                    _descConfig.slots[CUBEBOX_SET_BINDING])->getDescSet();
            //binding the global texturesIdx in 0 position
            commandBuffer.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                                             pipeline->getPipelineLayout(),
                                             CUBEBOX_SET_BINDING,
                                             1,
                                             &cubeBox,
                                             0,
                                             nullptr
            );
        }
    }

    void IRenderPass::requestBufferSlots()
    {
#pragma omp critical(_bufferConfigSlots)
        {
            //will create framebuffers in _usedFBSlots
            int size = _usedFBSlots.size();
            for (int i = 0; i < size; ++i)
            {
                _bufferConfigSlots.frameBufferConfig[_usedFBSlots[i]] =
                        _globals->getCore()->bufferTracker->getNewFBSlot(_usedFBSlots[i]);
            }
        }
    }

    void IRenderPass::requestDescriptors()
    {
        if (!_descriptorsRequested)
        {
        //will create descriptor sets in _createDescSets
        //if there is nothing on _createDescSets will use the Descriptor in position 0
#pragma omp critical(_descConfig)
            {
                int size = _createDescSets.size();
                for (int i = 0; i < size; ++i)
                {
                    _descConfig.slots[_createDescSets.at(i)] =
                            _globals->getCore()->descriptorTracker->getNewSlot(_createDescSets.at(i));

                    for (int buffering = 0; buffering < _bufferingFrames; ++buffering)
                    {
                        _descManager[buffering]->createNewDescriptorSet(
                                _descConfig.slots[_createDescSets.at(i)],
                                _createDescSets.at(i));
                    }
                }
            }
            _descriptorsRequested = true;
        }
    }

    void IRenderPass::calculateDynamicFBOffsets()
    {
        FrameBufferOffsets fbOffsets;
        memset(_dynamicFBOffsets, 0, sizeof(_dynamicFBOffsets));

        for (int i=0; i<_usedFBSlots.size(); ++i)
        {
            _dynamicFBOffsets[_usedFBSlots[i]] = _bufferConfigSlots.frameBufferConfig[_usedFBSlots[i]] *
                                                       VKBufferPaddingHelper::padUniformBufferSize(_globals->getCore()->vkPhysicalDevice.getProperties(),
                                                                                                   fbOffsets.sizeofs[_usedFBSlots[i]]);

        }
    }

    void IRenderPass::setBufferingIndex(int idx)
    {
        _bufferingIdx = idx;
        _screenRenderPass->setBufferingIndex(idx);
    }

    void IRenderPass::setDescriptorManager(int idx, shared_ptr<DescriptorManager> descManager)
    {
        _descManager[idx] = descManager;
    }

    void IRenderPass::setInput(int bufferingIdx, shared_ptr<FilterOutput> input)
    {
        _screenRenderPass->setInput(bufferingIdx, input);
    }

    void IRenderPass::useInputAsAttachment(bool inputAsAttachment)
    {
        _screenRenderPass->useInputAsAttachment(inputAsAttachment);
    }

    void IRenderPass::setAttachments(int bufferingIdx, vk::ImageView colorAttachments, vk::ImageView depthAttachments)
    {
        _colorAttachments[bufferingIdx] = colorAttachments;
        _depthAttachments[bufferingIdx] = depthAttachments;
        _setupAttachments = true;
    }

    void IRenderPass::setOutputSize(int width, int height)
    {
        _width = width;
        _height = height;
        _screenRenderPass->setScreenSize(_width, _height);
        _dirtyDimensions = true;
    }

    int IRenderPass::getWidth() const
    {
        return _width;
    }

    int IRenderPass::getHeight() const
    {
        return _height;
    }

    void IRenderPass::setClearScreen(bool clearScreen)
    {
        _clearScreen = clearScreen;
        _screenRenderPass->setClearScreen(_clearScreen);
    }

    void IRenderPass::setBackground(glm::vec4 background)
    {
        _background = background;
        _screenRenderPass->setBackground(background);
    }

    void IRenderPass::createScreenRenderType()
    {
        if (_screenRenderType == SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
            _screenRenderPass = make_shared<OffScreenAuxRenderPass>(_globals, _bufferingFrames);
        else
            if (_screenRenderType == SCREEN_RENDER_TYPE::OFFSCREEN_MAIN)
                _screenRenderPass = make_shared<OffScreenMainRenderPass>(_globals, _bufferingFrames);
            else
                if (_screenRenderType == SCREEN_RENDER_TYPE::ONSCREEN)
                    _screenRenderPass = make_shared<OnScreenRenderPass>(_globals, _bufferingFrames);
                else
                    _screenRenderPass = make_shared<OffScreenDepthRenderPass>(_globals, _bufferingFrames);
    }

    shared_ptr<IScreenRenderPass> IRenderPass::getRenderPass()
    {
        return _screenRenderPass;
    }

    void IRenderPass::setCamera(shared_ptr<Camera> camera)
    {
        _camera = camera;
    }

    IRenderPass::~IRenderPass()
    {
        _deletorQueue->flush();
    }
}