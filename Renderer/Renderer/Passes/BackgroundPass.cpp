//
// Created by Enrique on 08/05/2024.
//

#include "BackgroundPass.h"

namespace scraphat::render::vulkan
{
    BackgroundPass::BackgroundPass(shared_ptr<Globals> globals, int bufferingFrames, SCREEN_RENDER_TYPE screenRenderType):
            IRenderPass(globals, bufferingFrames, screenRenderType)
    {
        _screenRenderPass->setPS("Background_PS.frag.spv");
        _screenRenderPass->setVS("Background_VS.vert.spv");

        _textures = make_shared<vector<vk::ImageView>>();

        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;
        _createDescSets.push_back(TEMPORAL_SET_BINDING);
        requestBufferSlots();
    }

    void BackgroundPass::setTextures(shared_ptr<vector<vk::ImageView>> backgroundTextures, vk::Sampler backgroundSampler)
    {
        _textures = backgroundTextures;
        _imageSize = _textures->size();
        _imageIdx = 0;
        _sampler = backgroundSampler;
    }

    //to change the background image
    void BackgroundPass::changeBackground()
    {
        _imageIdx = (_imageIdx + 1) % _imageSize;
    }

    void BackgroundPass::update()
    {
        auto temporalDescSet = _descManager[_bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        temporalDescSet->setTexture(0, _textures->at(_imageIdx));
    }

    void BackgroundPass::init()
    {
        requestDescriptors();
        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();

        BackgroundVertex vertex;
        auto attrDesc = vertex.getAttributeDescription();
        auto bindingDesc = vertex.getBindingDescription();

        _screenRenderPass->createPipeline(attrDesc,
                                          bindingDesc,
                                          _globals->getCore()->vkAntiAliasing);

        _screenRenderPass->createRenderPassBeginInfo();
    }

    void BackgroundPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[_bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        temporalDescSet->setTexture(0, _textures->at(_imageIdx));
    }
}