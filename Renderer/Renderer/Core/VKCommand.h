//
// Created by Enrique on 15/07/2021.
//

#ifndef VULKAN_RENDERER_VKCOMMAND_H
#define VULKAN_RENDERER_VKCOMMAND_H
#include <Factory/VKFactory.h>
#include <vulkan/vulkan.hpp>
#include <Def/VK_CHECK_MACRO.h>
#include <Def/UploadContext.h>

namespace scraphat::render::vulkan
{
    class VKCommand
    {
    public:
        VKCommand(const shared_ptr<IResourceFactory>& factory);
        void beginImmediateSend();
        void bindImageBarrier(vk::PipelineStageFlags sourceFlag,
                              vk::PipelineStageFlags dstFlag,
                              vk::DependencyFlagBits dependencyFlags,
                              vk::ImageMemoryBarrier imageBarrier);
        void endImmediateSend();
        vk::CommandBuffer getCommandBuffer();

    private:
        shared_ptr<IResourceFactory> _factory;
        shared_ptr<VKCore> _vkCore;
        vk::Device _device;
        UploadContext _uploadContext;
        vk::CommandBuffer _commandBuffer;
    };

}
#endif //VULKAN_RENDERER_VKCOMMAND_H
