//
// Created by Enrique on 27/11/2021.
//

#ifndef VULKAN_RENDERER_GLOBALBUFFER_H
#define VULKAN_RENDERER_GLOBALBUFFER_H

#include <Def/BufferType.h>
#include <Renderer/Core/Descriptors/IBufferDescriptorSet.h>

using namespace std;
namespace scraphat::render::vulkan
{
    class GlobalBuffer: public IBufferDescriptorSet
    {
    public:
        GlobalBuffer(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout);
        void* getBuffer(int buffer_idx);
        shared_ptr<BufferManager> getBufferManager(int global_idx);

        void setCamera(glm::vec3 position, float padding, int idx = 0);
        void setLightBuffer(LightBufferType light, int idx = 0);
        void setRenderParamsBuffer(RenderParamsBufferType renderParams, int idx = 0);

        void update();

    private:
        Buffer<CameraBufferType> _cameraBuffer;
        Buffer<LightBufferType> _lightBuffer;
        Buffer<RenderParamsBufferType> _renderParams;


    };
}


#endif //VULKAN_RENDERER_GLOBALBUFFER_H
