//
// Created by Enrique on 15/07/2021.
//

#include "VKCommand.h"

namespace scraphat::render::vulkan
{
    VKCommand::VKCommand(const shared_ptr<IResourceFactory>& factory)
    {
        _factory = factory;
        _vkCore = factory->getCore();
        _device = _vkCore->vkDevice;

        //allocate the default command buffer that we will use for the instant commands
        //will be destroyd after use it...
        vk::FenceCreateInfo fenceCreateInfo = _factory->createFenceCI();
        _uploadContext.uploadFence = _device.createFence(fenceCreateInfo);

        //will be destroyd after use it...
        vk::CommandPoolCreateInfo cPoolCI = _factory->createCommandPoolCI(_vkCore->vkGraphicsQueueFamily);
        _uploadContext.commandPool = _device.createCommandPool(cPoolCI);

    }

    void VKCommand::bindImageBarrier(vk::PipelineStageFlags sourceFlag,
                                     vk::PipelineStageFlags dstFlag,
                                     vk::DependencyFlagBits dependencyFlags,
                                     vk::ImageMemoryBarrier imageBarrier)
    {
        _commandBuffer.pipelineBarrier(sourceFlag,
                                       dstFlag,
                                       dependencyFlags,
                                       0, NULL,
                                       0, NULL,
                                       1, &imageBarrier);
    }

    void VKCommand::beginImmediateSend()
    {
        vk::CommandBufferAllocateInfo cmdAI = _factory->createCommandBufferAllocatedCI(_uploadContext.commandPool, 1);

        auto allocated = _device.allocateCommandBuffers(cmdAI);
        _commandBuffer = allocated.front();

        //begin the command buffer recording. We will use this command buffer exactly once, so we want to let vulkan know that
        vk::CommandBufferBeginInfo cmdBeginInfo = _factory->createCommandBufferBeginInfo(vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

        _commandBuffer.begin(cmdBeginInfo);
        //VK_CHECK(vk::BeginCommandBuffer(cmd, &cmdBeginInfo));
    }

    void VKCommand::endImmediateSend()
    {
        _commandBuffer.end();
        auto submit = _factory->createSubmitInfo(&_commandBuffer);

        //submit command buffer to the queue and execute it.
        // _uploadFence will now block until the graphic commands finish execution
#pragma omp critical(vkGraphicsQueue)
        VK_CHECK(_vkCore->vkGraphicsQueue.submit(1, &submit, _uploadContext.uploadFence));
        VK_CHECK(_device.waitForFences(1,&_uploadContext.uploadFence, true,9999999999));
        VK_CHECK(_device.resetFences(1, &_uploadContext.uploadFence));

        //clear the command pool. This will free the command buffer too
        _device.resetCommandPool(_uploadContext.commandPool, {});
#pragma omp critical(Destroy)
        {
            _device.destroy(_uploadContext.commandPool);
            _device.destroyFence(_uploadContext.uploadFence);
        }
    }

    vk::CommandBuffer VKCommand::getCommandBuffer()
    {
        return _commandBuffer;
    }

}