//
// Created by Enrique on 19/11/2021.
//

#include <Vertex/InterpolatedColorVertex.h>

#include <utility>
#include "GaussianBlurPass.h"
namespace scraphat::render::vulkan
{
    GaussianBlurPass::GaussianBlurPass(shared_ptr<Globals> globals,
                                       int bufferingFrames,
                                       GAUSS_DIRECTION direction,
                                       int filterSize,
                                       float rho):
            IRenderPass(globals, bufferingFrames, SCREEN_RENDER_TYPE::OFFSCREEN_AUXILIAR)
    {
        //Will not be used the Pixel shader
        _screenRenderPass->setPS("GaussianBlur_PS.frag.spv");
        _screenRenderPass->setVS("CameraPosition_VS.vert.spv");

        _rho = rho;
        _filterSize = filterSize;
        _direction = direction;

        _usedFBSlots.push_back(FB_PROJECTIONS_BUFFER);
        _usedFBSlots.push_back(FB_GAUSSIAN_DISTRIBUTION_BUFFER);
        _usedFBSlots.push_back(FB_SHADER_BUFFER);

        _usedDescriptorSets[FB_BINDING] = true;
        _usedDescriptorSets[TEMPORAL_SET_BINDING] = true;

        _createDescSets.push_back(TEMPORAL_SET_BINDING);

        _inputImageView.resize(_bufferingFrames);
        _inputResolution.resize(_bufferingFrames);

        requestBufferSlots();
    }

    void GaussianBlurPass::setInputTexture(vk::ImageView inputTexture, int width, int height)
    {
        _inputImageView[_bufferingIdx] = inputTexture;
        _inputResolution[_bufferingIdx] = vk::Extent2D(width, height);
        _dirtyDimensions = true;
    }

    float GaussianBlurPass::getGaussianDistribution(float x, float y, float rho)
    {
        double r, s = 2.0 * rho * rho;

        r = sqrt(x * x + y * y);
        return (float)((exp(-(r * r) / s)) / (3.141592654f * s));
        /*
        float g = (float)(1.0f / sqrt(2.0f * 3.141592654f * rho * rho));
        return (float)(g * exp(-(x * x + y * y) / (2 * rho * rho)));*/
    }

    void GaussianBlurPass::generateGaussian()
    {
        glm::vec2 texelSize = glm::vec2(1.0f / _width, 1.0f / _height);
        _offsets[0] = glm::vec2(0.0f, 0.0f);
        _weight[0] = getGaussianDistribution(0, 0, _rho);

        float sum = _weight[0];
        int pos = 1;
        if (_direction == GAUSS_DIRECTION::HORIZONTAL)
        {
            for (int i = 1; i < _filterSize; i += 2)
            {
                _offsets[i + 0] = glm::vec2(pos * texelSize.x, 0.0f);
                _offsets[i + 1] = glm::vec2(-pos * texelSize.x, 0.0f);
                _weight[i + 0] = getGaussianDistribution(float(pos), 0.0f, _rho);
                _weight[i + 1] = getGaussianDistribution(float(-pos), 0.0f, _rho);
                sum += _weight[i + 0] + _weight[i + 1];
                ++pos;
            }
        }
        else
            for (int i = 1; i < _filterSize; i += 2)
            {
                _offsets[i + 0] = glm::vec2(0.0f, pos * texelSize.y);
                _offsets[i + 1] = glm::vec2(0.0f, -pos * texelSize.y);
                _weight[i + 0] = getGaussianDistribution(0.0f, float(pos), _rho);
                _weight[i + 1] = getGaussianDistribution(0.0f, float(-pos), _rho);
                sum += _weight[i + 0] + _weight[i + 1];
                ++pos;
            }

        sum -= _weight[_filterSize - 1];
        for (int i = 0; i < _filterSize; i ++)
            _weight[i] /= sum;

        //setup gaussian buffer
        _gaussBuf = {};
        int tmp = 0;
        for (int i = 0; i < _filterSize / 2; i++)
        {
            _gaussBuf.offsets[i].x = _offsets[tmp].x;
            _gaussBuf.offsets[i].y = _offsets[tmp].y;
            _gaussBuf.offsets[i].z = _offsets[tmp + 1].x;
            _gaussBuf.offsets[i].w = _offsets[tmp + 1].y;
            tmp += 2;
        }
        tmp = 0;
        for (int i = 0; i < _filterSize / 4; i++)
        {
            _gaussBuf.weight[i].x = _weight[tmp];
            _gaussBuf.weight[i].y = _weight[tmp + 1];
            _gaussBuf.weight[i].z = _weight[tmp + 2];
            _gaussBuf.weight[i].w = _weight[tmp + 3];
            tmp += 4;
        }
    }

    void GaussianBlurPass::init()
    {
        requestDescriptors();

        _screenRenderPass->createRenderPass();
        _screenRenderPass->createFrameBuffer();
        _screenRenderPass->createPipeline();
        _screenRenderPass->createRenderPassBeginInfo();
        generateGaussian();
    }

    void GaussianBlurPass::initTextures(int bufferingIdx)
    {
        auto temporalDescSet = _descManager[bufferingIdx]->getTextureDescSet(
                TEMPORAL_SET_BINDING,
                _descConfig.slots[TEMPORAL_SET_BINDING]);

        //TODO: check default sampler
        temporalDescSet->setTexture(0, _inputImageView[bufferingIdx]);
    }

    void GaussianBlurPass::update()
    {
        auto frameBuffers = _descManager[_bufferingIdx]->getFrameBuffer(FB_BINDING,
                                                                          _descConfig.slots[FB_BINDING]);
        _shaderBuffer.A = glm::vec4(_filterSize,0,0,0);
        frameBuffers->setShaderBuffer(_shaderBuffer, _bufferConfigSlots.frameBufferConfig[FB_SHADER_BUFFER]);
        frameBuffers->setGaussianBuffer(_gaussBuf, _bufferConfigSlots.frameBufferConfig[FB_GAUSSIAN_DISTRIBUTION_BUFFER]);
        frameBuffers->setProjections(_camera->getProjections(), _bufferConfigSlots.frameBufferConfig[FB_PROJECTIONS_BUFFER]);

    }
}