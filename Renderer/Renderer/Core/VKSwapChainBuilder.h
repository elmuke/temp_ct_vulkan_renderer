//
// Created by Enrique on 7/9/2021.
//

#ifndef VULKAN_RENDERER_VKSWAPCHAINBUILDER_H
#define VULKAN_RENDERER_VKSWAPCHAINBUILDER_H
#include <Core/VKCore.h>
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan.hpp>
#include <VK-bootstrap/VkBootstrap.h>
#include <VK-bootstrap/VkBootstrapDispatch.h>
#include <Renderer/Core/SwapChain.h>
#include <Factory/VKFactory.h>
#include <Renderer/Core/VKSwapChainBuilder.h>

namespace scraphat::render::vulkan
{
    class VKSwapChainBuilder
    {
    public:
        VKSwapChainBuilder(shared_ptr<VKCore> vkCore, shared_ptr<IResourceFactory> factory, shared_ptr<DeletorQueue> deletor);

        void build();

        shared_ptr<SwapChain> get();

    private:
        shared_ptr<SwapChain> _swapChain;

        shared_ptr<VKCore> _objectsCore;
        shared_ptr<IResourceFactory> _factory;
        shared_ptr<DeletorQueue> _deletor;

        void createDepthTextures();
    };
}


#endif //VULKAN_RENDERER_VKSWAPCHAINBUILDER_H
