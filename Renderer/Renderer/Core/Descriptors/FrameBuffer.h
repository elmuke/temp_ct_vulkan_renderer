//
// Created by Enrique on 27/11/2021.
//

#ifndef VULKAN_RENDERER_FRAMEBUFFER_H
#define VULKAN_RENDERER_FRAMEBUFFER_H

#include <Def/BufferType.h>
#include <Renderer/Core/Descriptors/IBufferDescriptorSet.h>

using namespace std;
namespace scraphat::render::vulkan
{
    class FrameBuffer: public IBufferDescriptorSet
    {
    public:
        FrameBuffer(shared_ptr<Globals> globals, vk::DescriptorSet descSet, vk::DescriptorSetLayout descSetLayout);
        void* getBuffer(int buffer_idx);
        shared_ptr<BufferManager> getBufferManager(int global_idx);
        void update();

        void setDoubleSided(glm::vec4 normal, int idx = 0);
        void setResolutionBuffer(ResolutionBufferType res, int idx = 0);
        void setShaderBuffer(ShaderBufferType shaderBuffer, int idx = 0);
        void setPoissonBuffer(PoissonBufferType poisson, int idx = 0);
        void setGaussianBuffer(GaussianBufferType blurBuffer, int idx = 0);
        void setModelBuffer(ModelBufferType modelBuffer, int idx = 0);
        void setProjections(glm::mat4x4 vp, int idx = 0);
        void setProjections(shared_ptr<Projections> proj, int idx = 0);

    private:
        Buffer <ProjectionsBufferType> _projectionsBuffer;
        Buffer <ShaderBufferType> _shaderBuffer;
        Buffer <DoubleSidedBufferType> _doubleSided;
        Buffer <GaussianBufferType> _gaussianBuffer;
        Buffer <ResolutionBufferType> _resolutionBuffer;
        Buffer <PoissonBufferType> _poissonBuffer;
        Buffer <ModelBufferType> _modelBuffer;
    };
}


#endif //VULKAN_RENDERER_FRAMEBUFFER_H
