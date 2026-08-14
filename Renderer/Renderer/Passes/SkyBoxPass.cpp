//
// Created by Enrique on 08/04/2022.
//

#include "SkyBoxPass.h"
namespace scraphat::render::vulkan
{
    SkyBoxPass::SkyBoxPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType):
            IRenderPass(globals, bufferingFrames, screenRenderType)
    {
        _screenRenderPass->setPS("SkyBox_PS.frag.spv");
        _screenRenderPass->setVS("SkyBox_VS.vert.spv");

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[CUBEBOX_SET_BINDING] = true;
        requestBufferSlots();
    }

    void SkyBoxPass::setSkyBoxTextures(vk::ImageView skyBox, vk::Sampler skyBoxSampler)
    {
        _cubeBoxIV = skyBox;
        _sampler = skyBoxSampler;
    }

    void SkyBoxPass::setWorld(glm::mat4x4 world)
    {
        _world = world;
    }

    void SkyBoxPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                        _descConfig.slots[FB_BINDING]);
        auto proj = _camera->getProjections();

        //use world to rotate the background like if camera was moving
        glm::mat4x4 mvp = proj->projection * proj->view;/* * glm::inverse(_world);*/
//        mvp = glm::mat4(glm::mat3(mvp));
        frameBuffers->setProjections(mvp, _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

        auto cubeBoxDesc = _descManager[_bufferingIdx]->getCubeBoxDescSet(CUBEBOX_SET_BINDING,
                                                                       _descConfig.slots[CUBEBOX_SET_BINDING]);

        cubeBoxDesc->setTexture(CUBEBOX_SET_TEXTURE_SAMPLER_SLOT,
                                _cubeBoxIV,
                                _sampler,
                                vk::ImageLayout::eShaderReadOnlyOptimal);
    }

    void SkyBoxPass::init()
    {
        requestDescriptors();
        _screenRenderPass->setRasterizer(vk::FrontFace::eClockwise,
                                         vk::PolygonMode::eFill,
                                         vk::CullModeFlagBits::eFront);
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        //skyBox Vertex Type Will be only the positions of the world...
        shared_ptr<std::vector<vk::VertexInputAttributeDescription>> attributeDescriptions =
                make_shared<std::vector<vk::VertexInputAttributeDescription>>(1);

        //calling super class gettAttributeDesc and adding to this to return it
        //attributeDescriptions->at(0) = Vertex::getAttributeDescription()->at(0);
        attributeDescriptions->at(0).binding = 0;
        attributeDescriptions->at(0).location = 0;
        attributeDescriptions->at(0).format = vk::Format::eR32G32B32Sfloat;
        attributeDescriptions->at(0).offset = 0;

        vk::VertexInputBindingDescription bindingDescription = {};
        bindingDescription.binding = 0;
        bindingDescription.stride = sizeof(glm::vec3);
        bindingDescription.inputRate = vk::VertexInputRate::eVertex;

        _screenRenderPass->createPipeline(attributeDescriptions,
                                          bindingDescription,
                                          _globals->getCore()->vkAntiAliasing);

        _screenRenderPass->createRenderPassBeginInfo();
    }

    void SkyBoxPass::initTextures(int bufferingIdx)
    {

    }
}