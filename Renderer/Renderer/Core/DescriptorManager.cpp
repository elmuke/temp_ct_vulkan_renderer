//
// Created by Enrique on 27/10/2021.
//

#include <iostream>
#include <utility>
#include <Renderer/Core/Descriptors/GlobalBuffer.h>
#include <Renderer/Core/Descriptors/FrameBuffer.h>
#include <Renderer/Core/Descriptors/PBRTextureDescriptorSet.h>
#include <Renderer/Core/Descriptors/TextureLibraryDescriptorSet.h>
#include <Renderer/Core/Descriptors/TemporalTextureDescriptorSet.h>
#include "DescriptorManager.h"
#include <Renderer/Core/Descriptors/CubeBoxDescriptorSet.h>

namespace scraphat::render::vulkan
{
    DescriptorManager::DescriptorManager(shared_ptr<Globals> globals)
    {
        _globals = globals;
        _device = _globals->getCore()->vkDevice;
        _deletorQueue = make_shared<DeletorQueue>();

        _factory = make_shared<VKFactory>(_globals->getCore(), _deletorQueue, true);
        _gpuProperties = _globals->getCore()->vkPhysicalDevice.getProperties();
        _descSetsLayout = make_shared<vector<vk::DescriptorSetLayout>>(DESCRIPTOR_SETS_SIZE);

        auto textMan = _globals->getResources()->getTextureManager();
        auto defaultColor = glm::vec4(0, 0, 0, 0);
        if (textMan->exist(defaultColor))
            _defaultTexture = textMan->getImageView(defaultColor);
        else
            //creating the descImage for each texture in the array
            _defaultTexture = textMan->buildTextureFromColor(defaultColor, defaultColor);

        _amountToReserve = BufferSlotInit::AmountToReserve;
    }

    void DescriptorManager::setTextureLibrary(shared_ptr<vector<vk::ImageView>> textureLibrary)
    {
        _textureLibrary = textureLibrary;
    }

    void DescriptorManager::setAlbedoSampler(vk::Sampler albedo)
    {
        _albedoSampler = albedo;
    }

    void DescriptorManager::setNMapSampler(vk::Sampler nMap)
    {
        _nMapSampler = nMap;
    }

    void DescriptorManager::setDescriptorPool(vk::DescriptorPool descriptorPool)
    {
        _descriptorPool = descriptorPool;
    }

    shared_ptr<IDescriptorSet> DescriptorManager::getDescriptorSet(int bindIndex, int position)
    {
        return _descSets[bindIndex][position];
    }

    shared_ptr<FrameBuffer> DescriptorManager::getFrameBuffer(int bindIndex, int position)
    {
        return dynamic_pointer_cast<FrameBuffer>(getDescriptorSet(bindIndex, position));
    }

    shared_ptr<GlobalBuffer> DescriptorManager::getGlobalBuffer(int bindIndex, int position)
    {
        return dynamic_pointer_cast<GlobalBuffer>(getDescriptorSet(bindIndex, position));
    }

    shared_ptr<ITextureDescriptorSet> DescriptorManager::getTextureDescSet(int bindIndex, int position)
    {
        return dynamic_pointer_cast<ITextureDescriptorSet>(getDescriptorSet(bindIndex, position));
    }

    shared_ptr<CubeBoxDescriptorSet> DescriptorManager::getCubeBoxDescSet(int bindIndex, int position)
    {
        return dynamic_pointer_cast<CubeBoxDescriptorSet>(getDescriptorSet(bindIndex, position));
    }

    void DescriptorManager::update()
    {
        unordered_map<int, vector<shared_ptr<IDescriptorSet>> >::iterator it;
        for (it = _descSets.begin(); it != _descSets.end(); ++it)
        {
            auto descs = it->second;
            for (auto & desc : descs)
                if (desc->needUpdate())
                    desc->update();
        }
    }

    vk::DescriptorPool DescriptorManager::getDescriptorPool()
    {
        return _descriptorPool;
    }

    shared_ptr<vector<vk::DescriptorSetLayout>> DescriptorManager::getDescSetsLayout()
    {
        return _descSetsLayout;
    }

    shared_ptr<IDescriptorSet> DescriptorManager::createNewDescriptorSet(int bufferTrackerIdx, int binding)
    {
        auto descSet = _factory->buildDescriptorSet(_descriptorPool, 1, &_descSetsLayout->at(binding));
        auto iDescSet = createIDescriptorSet(binding, descSet);

        //TODO: fill the texture set
        assert(_descSets[binding].size() == bufferTrackerIdx);
        _descSets[binding].push_back(iDescSet);
        return iDescSet;
    }

    vk::DescriptorSetLayout DescriptorManager::getDescriptorSetLayout(int index)
    {
        return _descSetsLayout->at(index);
    }

    shared_ptr<IDescriptorSet> DescriptorManager::createIDescriptorSet(int idx, vk::DescriptorSet descSet)
    {
        shared_ptr<IDescriptorSet> descriptorSet;
        //TODO: fill created set
        switch (idx)
        {
            case GLOBAL_BUFFER_BINDING:
                descriptorSet = make_shared<GlobalBuffer>(_globals, descSet, _descSetsLayout->at(idx));
                descriptorSet->setBinding(idx);
                break;
            case FB_BINDING:
                descriptorSet = make_shared<FrameBuffer>(_globals, descSet, _descSetsLayout->at(idx));
                descriptorSet->setBinding(idx);
                break;
            case TEXTURE_LIBRARY_BUFFER_BINDING:
                descriptorSet = make_shared<TextureLibraryDescriptorSet>(_globals, descSet, _descSetsLayout->at(idx));
                descriptorSet->setBinding(idx);
                break;

            case PBR_TEXTURE_BUFFER_BINDING:
                descriptorSet = make_shared<PBRTextureDescriptorSet>(_globals, descSet, _descSetsLayout->at(idx));
                descriptorSet->setBinding(idx);
                break;

            case TEMPORAL_SET_BINDING:
                descriptorSet = make_shared<TemporalTextureDescriptorSet>(_globals, descSet, _descSetsLayout->at(idx));
                descriptorSet->setBinding(idx);
                break;

            case CUBEBOX_SET_BINDING:
                descriptorSet = make_shared<CubeBoxDescriptorSet>(_globals, descSet, _descSetsLayout->at(idx));
                descriptorSet->setBinding(idx);
                break;

        }
        return descriptorSet;
    }

    void DescriptorManager::initTextureLibrary()
    {
        /********************************START WRITE DESC FOR TEXTURE LIBRARY**************************/
        //creating the write descriptors for texturesIdx..
        vk::DescriptorImageInfo albedoSampler = {};
        albedoSampler.sampler = _albedoSampler;

        vk::DescriptorImageInfo nmapSampler = {};
        nmapSampler.sampler = _nMapSampler;

        _descImageInfo.resize(TEXTURE_LIBRARY_SIZE);

        //creating the descImage for each texture in the array
        int size = _textureLibrary->size();
        for (int i = 0; i < TEXTURE_LIBRARY_SIZE; ++i)
        {
            _descImageInfo[i].sampler = nullptr;
            _descImageInfo[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
            if (i < size)
                _descImageInfo[i].imageView = _textureLibrary->at(i);
            else
                _descImageInfo[i].imageView = _textureLibrary->at(0);
        }

        //TEXTURE LIBRARY WILL BE ONLY ONE IN THE SYSTEM
        auto textureLibraryDescriptorSet = _descSets[TEXTURE_LIBRARY_BUFFER_BINDING].at(0)->getDescSet();

        //the descriptor set of texturesIdx (Albedo, NMAP...) is the same for the double buffering..
        //Those texturesIdx and samplers will be IMMUTABLE
        vk::WriteDescriptorSet albedoSampWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                        textureLibraryDescriptorSet,
                                                                                        &albedoSampler,
                                                                                        0);

        vk::WriteDescriptorSet nMapSampWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                      textureLibraryDescriptorSet,
                                                                                      &nmapSampler,
                                                                                      1);

        vk::WriteDescriptorSet textLibWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampledImage,
                                                                                     textureLibraryDescriptorSet,
                                                                                     _descImageInfo.data(),
                                                                                     2,
                                                                                     (int)TEXTURE_LIBRARY_SIZE);

        /********************************END WRITE DESC FOR TEXTURE LIBRARY**************************/
        vk::WriteDescriptorSet writer[3] = {albedoSampWriteDS, nMapSampWriteDS, textLibWriteDS};
        _device.updateDescriptorSets(3, writer,0,nullptr);
    }

    void DescriptorManager::init()
    {
        createDescriptors();
        createWriteDescriptors();
    }

    void DescriptorManager::createDescriptors()
    {
        createGlobalBufferLayouts();
        createFrameBufferLayouts();
        createTextureArrayLayout();
        createTextureBufferLayout();
        createTemporalDescSetLayout();
        createCubeMapDescriptorSetLayout();
    }

    void DescriptorManager::createGlobalBufferLayouts()
    {
        vk::DescriptorSetLayoutBinding cameraBind =
                _factory->createDescSetLayoutBinding(GLOBAL_CAMERA_BUFFER,
                                                     vk::DescriptorType::eUniformBuffer,
                                                     vk::ShaderStageFlagBits::eVertex);

        vk::DescriptorSetLayoutBinding lightsBinding =
                _factory->createDescSetLayoutBinding(GLOBAL_LIGHT_BUFFER,
                                                     vk::DescriptorType::eUniformBuffer,
                                                     vk::ShaderStageFlagBits::eFragment);

        vk::DescriptorSetLayoutBinding renderBind =
                _factory->createDescSetLayoutBinding(GLOBAL_RENDER_PARAMS_BUFFER,
                                                     vk::DescriptorType::eUniformBuffer,
                                                     vk::ShaderStageFlagBits::eFragment);

        vk::DescriptorSetLayoutBinding bindings[] = {cameraBind, lightsBinding, renderBind};

        vk::DescriptorSetLayoutCreateInfo setInfo = {};
        setInfo.bindingCount = GLOBAL_BUFFER_SIZE;
        setInfo.flags = {};
        setInfo.pNext = nullptr;
        setInfo.pBindings = bindings;

        auto globalDescSetLayout = _factory->buildDescriptorSetLayout(setInfo);
        _descSetsLayout->at(GLOBAL_BUFFER_BINDING) = globalDescSetLayout;
//        _device.destroy(globalDescSetLayout);
/*
        auto globalDescriptorSet = _factory->buildDescriptorSet(_descriptorPool, 1, &globalDescSetLayout);

        auto iDescSet = createIDescriptorSet(GLOBAL_BUFFER_BINDING, globalDescriptorSet);
        _descSets[GLOBAL_BUFFER_BINDING].push_back(iDescSet);*/
    }

    void DescriptorManager::createFrameBufferLayouts()
    {
        vk::DescriptorSetLayoutBinding projectionsBind =
                _factory->createDescSetLayoutBinding(FB_PROJECTIONS_BUFFER,
                                                     vk::DescriptorType::eUniformBufferDynamic,
                                                     vk::ShaderStageFlagBits::eVertex | vk::ShaderStageFlagBits::eFragment);

        vk::DescriptorSetLayoutBinding shaderBuffBind =
                _factory->createDescSetLayoutBinding(FB_SHADER_BUFFER,
                                                     vk::DescriptorType::eUniformBufferDynamic,
                                                     vk::ShaderStageFlagBits::eFragment);

        vk::DescriptorSetLayoutBinding doubleSidedBuffBind =
                _factory->createDescSetLayoutBinding(FB_DOUBLESIDED_BUFFER,
                                                     vk::DescriptorType::eUniformBufferDynamic,
                                                     vk::ShaderStageFlagBits::eVertex);

        vk::DescriptorSetLayoutBinding resBuffBind =
                _factory->createDescSetLayoutBinding(FB_RESOLUTION_BUFFER,
                                                     vk::DescriptorType::eUniformBufferDynamic,
                                                     vk::ShaderStageFlagBits::eFragment);

        vk::DescriptorSetLayoutBinding poissonBuffBind =
                _factory->createDescSetLayoutBinding(FB_POISSON_KERNEL_BUFFER,
                                                     vk::DescriptorType::eUniformBufferDynamic,
                                                     vk::ShaderStageFlagBits::eFragment);


        vk::DescriptorSetLayoutBinding gaussBuffBind =
                _factory->createDescSetLayoutBinding(FB_GAUSSIAN_DISTRIBUTION_BUFFER,
                                                     vk::DescriptorType::eUniformBufferDynamic,
                                                     vk::ShaderStageFlagBits::eFragment);

        vk::DescriptorSetLayoutBinding modelBuffBind =
                _factory->createDescSetLayoutBinding(FB_MODEL_BUFFER,
                                                     vk::DescriptorType::eUniformBufferDynamic,
                                                     vk::ShaderStageFlagBits::eFragment);


        vk::DescriptorSetLayoutBinding bindings[] = {
                projectionsBind,
                shaderBuffBind,
                doubleSidedBuffBind,
                resBuffBind,
                poissonBuffBind,
                gaussBuffBind,
                modelBuffBind
        };


        vk::DescriptorSetLayoutCreateInfo frameSet = {};
        frameSet.bindingCount = FB_BUFFER_SIZE;
        frameSet.flags = {};
        frameSet.pNext = nullptr;
        frameSet.pBindings = bindings;

        auto frameDescSetLayout = _factory->buildDescriptorSetLayout(frameSet);
        _descSetsLayout->at(FB_BINDING) = frameDescSetLayout;
/*
        auto frameDescriptorSet = _factory->buildDescriptorSet(_descriptorPool, 1, &frameDescSetLayout);

        auto iDescSet = createIDescriptorSet(FB_BINDING, frameDescriptorSet);
        _descSets[FB_BINDING].push_back(iDescSet);*/
    }

    void DescriptorManager::createTextureArrayLayout()
    {
        //the albedo sampler will be in position 0 of this set
        vk::DescriptorSetLayoutBinding albedoSampler =
                _factory->createDescSetLayoutBinding(0,
                                                     vk::DescriptorType::eSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the nmap sampler will be in position 1 of this set
        vk::DescriptorSetLayoutBinding nmapSampler =
                _factory->createDescSetLayoutBinding(1,
                                                     vk::DescriptorType::eSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the texture array will be in position 2 of this set
        vk::DescriptorSetLayoutBinding textArr =
                _factory->createDescSetLayoutBinding(2,
                                                     vk::DescriptorType::eSampledImage,
                                                     vk::ShaderStageFlagBits::eFragment,
                                                     TEXTURE_LIBRARY_SIZE);

        vk::DescriptorSetLayoutBinding textureArrayBindings[] ={albedoSampler, nmapSampler, textArr};

        vk::DescriptorSetLayoutCreateInfo textureSetInfo = {};
        textureSetInfo.bindingCount = 3;
        textureSetInfo.pNext = nullptr;
        textureSetInfo.pBindings = textureArrayBindings;

        //created the descriptor set layout
        auto textureLibDescSetLayout = _factory->buildDescriptorSetLayout(textureSetInfo);
        _descSetsLayout->at(TEXTURE_LIBRARY_BUFFER_BINDING) = textureLibDescSetLayout;
    }

    void DescriptorManager::createTextureBufferLayout()
    {
        //the shadow map sampler will be in position 0 of this set
        vk::DescriptorSetLayoutBinding smSampler =
                _factory->createDescSetLayoutBinding(PBR_SET_SM_SAMPLER_SLOT,
                                                     vk::DescriptorType::eSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the AO sampler will be in position 1 of this set
        vk::DescriptorSetLayoutBinding aoSampler =
                _factory->createDescSetLayoutBinding(PBR_SET_AO_SAMPLER_SLOT,
                                                     vk::DescriptorType::eSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the texture array will be in position 2 of this set
        vk::DescriptorSetLayoutBinding textArr =
                _factory->createDescSetLayoutBinding(PBR_SET_TEXTURES_SLOT,
                                                     vk::DescriptorType::eSampledImage,
                                                     vk::ShaderStageFlagBits::eFragment,
                                                     PBR_SET_ARRAY_SIZE);

        vk::DescriptorSetLayoutBinding textureArrayBindings[] ={smSampler, aoSampler, textArr};
        vk::DescriptorSetLayoutCreateInfo textureSetInfo = {};
        textureSetInfo.flags = {};
        textureSetInfo.bindingCount = 3;
        textureSetInfo.pNext = nullptr;
        textureSetInfo.pBindings = textureArrayBindings;

        //created the descriptor set layout
        auto frameTextureDescSetLayout = _factory->buildDescriptorSetLayout(textureSetInfo);
        _descSetsLayout->at(PBR_TEXTURE_BUFFER_BINDING) = frameTextureDescSetLayout;
/*
        auto frameTextureDescriptorSet = _factory->buildDescriptorSet(_descriptorPool, 1, &frameTextureDescSetLayout);

        auto iDescSet = createIDescriptorSet(PBR_TEXTURE_BUFFER_BINDING, frameTextureDescriptorSet);

        _descSets[PBR_TEXTURE_BUFFER_BINDING].push_back(iDescSet);*/
    }

    void DescriptorManager::createTemporalDescSetLayout()
    {
        //the shadow map sampler will be in position 0 of this set
        vk::DescriptorSetLayoutBinding sampler0 =
                _factory->createDescSetLayoutBinding(TEMPORAL_SET_SAMPLER0_SLOT,
                                                     vk::DescriptorType::eSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the shadow map sampler will be in position 0 of this set
        vk::DescriptorSetLayoutBinding sampler1 =
                _factory->createDescSetLayoutBinding(TEMPORAL_SET_SAMPLER1_SLOT,
                                                     vk::DescriptorType::eSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the texture array will be in position 2 of this set
        vk::DescriptorSetLayoutBinding textArr =
                _factory->createDescSetLayoutBinding(TEMPORAL_SET_ARRAY_SLOT,
                                                     vk::DescriptorType::eSampledImage,
                                                     vk::ShaderStageFlagBits::eFragment,
                                                     TEMPORAL_SET_TEXTURE_ARRAY_SIZE);

        vk::DescriptorSetLayoutBinding textureArrayBindings[] ={sampler0, sampler1, textArr};
        vk::DescriptorSetLayoutCreateInfo textureSetInfo = {};
        textureSetInfo.bindingCount = TEMPORAL_SET_SIZE;
        textureSetInfo.pNext = nullptr;
        textureSetInfo.pBindings = textureArrayBindings;

        //created the descriptor set layout
        auto temporalLayout = _factory->buildDescriptorSetLayout(textureSetInfo);
        _descSetsLayout->at(TEMPORAL_SET_BINDING) = temporalLayout;
    }

    void DescriptorManager::createCubeMapDescriptorSetLayout()
    {
        //the shadow map sampler will be in position 0 of this set
        vk::DescriptorSetLayoutBinding cubemap =
                _factory->createDescSetLayoutBinding(CUBEBOX_SET_TEXTURE_SAMPLER_SLOT,
                                                     vk::DescriptorType::eCombinedImageSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the shadow map sampler will be in position 1 of this set
        vk::DescriptorSetLayoutBinding irradiance =
                _factory->createDescSetLayoutBinding(CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT,
                                                     vk::DescriptorType::eCombinedImageSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        //the shadow map sampler will be in position 1 of this set
        vk::DescriptorSetLayoutBinding reflection =
                _factory->createDescSetLayoutBinding(CUBEBOX_SET_REFLECTION_TEXTURE_SAMPLER_SLOT,
                                                     vk::DescriptorType::eCombinedImageSampler,
                                                     vk::ShaderStageFlagBits::eFragment);

        vk::DescriptorSetLayoutBinding cubeMapArrayBindings[] ={cubemap, irradiance, reflection};
        vk::DescriptorSetLayoutCreateInfo cubeMapSetInfo = {};
        cubeMapSetInfo.bindingCount = CUBEBOX_SET_TEXTURE_SIZE;
        cubeMapSetInfo.pNext = nullptr;
        cubeMapSetInfo.pBindings = cubeMapArrayBindings;

        //created the descriptor set layout
        auto cubeMapLayout = _factory->buildDescriptorSetLayout(cubeMapSetInfo);
        _descSetsLayout->at(CUBEBOX_SET_BINDING) = cubeMapLayout;
    }


    size_t DescriptorManager::padUniformBufferSize(size_t originalSize) const
    {
        // Calculate required alignment based on minimum device offset alignment
        size_t minUboAlignment = _gpuProperties.limits.minUniformBufferOffsetAlignment;
        size_t alignedSize = originalSize;
        if (minUboAlignment > 0) {
            alignedSize = (alignedSize + minUboAlignment - 1) & ~(minUboAlignment - 1);
        }
        return alignedSize;
    }

    void DescriptorManager::createWriteDescriptors()
    {
        //create 1 descriptor set of each type
        for (int i=0; i<DESCRIPTOR_SETS_SIZE; ++i)
            createNewDescriptorSet(0, i);

        //create default writer for each descriptor set
        createDefaultWriteGlobal(dynamic_pointer_cast<IBufferDescriptorSet>(_descSets[GLOBAL_BUFFER_BINDING].at(0)));
        createDefaultWriteFB(dynamic_pointer_cast<IBufferDescriptorSet>(_descSets[FB_BINDING].at(0)));
        createDefaultWriteTextureLibrary(_descSets[TEXTURE_LIBRARY_BUFFER_BINDING].at(0));
        createDefaultWritePBRText(_descSets[PBR_TEXTURE_BUFFER_BINDING].at(0));
        createDefaultWriteTemporal(_descSets[TEMPORAL_SET_BINDING].at(0));
        createDefaultWriteCubeMap(_descSets[CUBEBOX_SET_BINDING].at(0));

        /*******************************Start push destroyers ****************************/
       /* for (int i=0; i<DESCRIPTOR_SETS_SIZE; ++i)
        {
            _globals->getCore()->vkDeletionQueue->push(
                    make_shared<VKDeviceChildDestroyer<vk::DescriptorSetLayout>>(_device, _descSetsLayout->at(i)));
        }*/
    }

    void DescriptorManager::createDefaultWriteGlobal(const shared_ptr<IBufferDescriptorSet>& descSet)
    {
        GlobalBufferOffsets globalOffsets;
        AllocatedBuffer buffer;
        for (int i = 0; i < GLOBAL_BUFFER_SIZE; i++)
        {
            //creating buffers itself
            buffer = _factory->buildBuffer(
                    globalOffsets.sizeofs[i],
                    vk::BufferUsageFlagBits::eUniformBuffer | vk::BufferUsageFlagBits::eTransferDst,
                    VMA_MEMORY_USAGE_CPU_TO_GPU);

            descSet->setBuffer(i, buffer);
        }
    }

    void DescriptorManager::createDefaultWriteFB(const shared_ptr<IBufferDescriptorSet>& descSet)
    {
        FrameBufferOffsets frameOffsets;
        AllocatedBuffer buffer;
        for (int j = 0; j < FB_BUFFER_SIZE; j++)
        {
            //the amount of lights
            auto fbBufferSize =
                    _amountToReserve.frameBufferConfig[j] *
                    padUniformBufferSize(frameOffsets.sizeofs[j]);

            //creating buffers itself
            buffer = _factory->buildBuffer(
                    fbBufferSize,
                    vk::BufferUsageFlagBits::eUniformBuffer | vk::BufferUsageFlagBits::eTransferDst,
                    VMA_MEMORY_USAGE_CPU_TO_GPU);

            descSet->setBuffer(j, buffer);

        }
    }

    void DescriptorManager::createDefaultWritePBRText(const shared_ptr<IDescriptorSet>& descSet)
    {
        /********************************START WRITE DESC FOR FRAME TEXTURES**************************/
        vk::DescriptorImageInfo smSampler = {};
        smSampler.sampler = _nMapSampler;

        vk::DescriptorImageInfo aoSampler = {};
        aoSampler.sampler = _nMapSampler;

        vector<vk::DescriptorImageInfo> descFrameImageInfo;
        descFrameImageInfo.resize(PBR_SET_ARRAY_SIZE);

        for (uint32_t i = 0; i < PBR_SET_ARRAY_SIZE; ++i)
        {
            descFrameImageInfo[i].sampler = nullptr;
            descFrameImageInfo[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
            descFrameImageInfo[i].imageView = _defaultTexture;
        }

        auto frameTextureDescriptorSet = descSet->getDescSet();

        vk::WriteDescriptorSet smSampWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                    frameTextureDescriptorSet,
                                                                                    &smSampler,
                                                                                    PBR_SET_SM_SAMPLER_SLOT);

        vk::WriteDescriptorSet aoSampWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                    frameTextureDescriptorSet,
                                                                                    &aoSampler,
                                                                                    PBR_SET_AO_SAMPLER_SLOT);

        vk::WriteDescriptorSet frameTextWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampledImage,
                                                                                       frameTextureDescriptorSet,
                                                                                       descFrameImageInfo.data(),
                                                                                       PBR_SET_TEXTURES_SLOT,
                                                                                       (int)descFrameImageInfo.size());

        /********************************END WRITE DESC FOR FRAME TEXTURES**************************/
        vk::WriteDescriptorSet writer[3] = {smSampWriteDS, aoSampWriteDS, frameTextWriteDS};
        _device.updateDescriptorSets(3, writer,0,nullptr);
    }

    void DescriptorManager::createDefaultWriteTextureLibrary(const shared_ptr<IDescriptorSet>& descSet)
    {
        /********************************START WRITE DESC FOR TEXTURE LIBRARY**************************/
        //creating the write descriptors for texturesIdx..
        vk::DescriptorImageInfo albedoSampler = {};
        albedoSampler.sampler = _albedoSampler;

        vk::DescriptorImageInfo nmapSampler = {};
        nmapSampler.sampler = _nMapSampler;

        _descImageInfo.resize(TEXTURE_LIBRARY_SIZE);

        //creating the descImage for each texture in the array
        for (uint32_t i = 0; i < TEXTURE_LIBRARY_SIZE; ++i)
        {
            _descImageInfo[i].sampler = nullptr;
            _descImageInfo[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
            _descImageInfo[i].imageView = _defaultTexture;
        }

        auto textureLibraryDescriptorSet = descSet->getDescSet();
        //the descriptor set of texturesIdx (Albedo, NMAP...) is the same for the double buffering..
        //Those texturesIdx and samplers will be IMMUTABLE
        vk::WriteDescriptorSet albedoSampWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                        textureLibraryDescriptorSet,
                                                                                        &albedoSampler,
                                                                                        0);

        vk::WriteDescriptorSet nMapSampWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                      textureLibraryDescriptorSet,
                                                                                      &nmapSampler,
                                                                                      1);

        vk::WriteDescriptorSet textLibWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampledImage,
                                                                                     textureLibraryDescriptorSet,
                                                                                     _descImageInfo.data(),
                                                                                     2,
                                                                                     (int)TEXTURE_LIBRARY_SIZE);

        /********************************END WRITE DESC FOR TEXTURE LIBRARY**************************/
        vk::WriteDescriptorSet writer[3] = {albedoSampWriteDS, nMapSampWriteDS, textLibWriteDS};
        _device.updateDescriptorSets(3, writer,0,nullptr);
    }

    void DescriptorManager::createDefaultWriteTemporal(const shared_ptr<IDescriptorSet>& descSet)
    {
        vk::DescriptorImageInfo sampler = {};
        sampler.sampler = _nMapSampler;

        vector<vk::DescriptorImageInfo> descFrameImageInfo;
        descFrameImageInfo.resize(TEMPORAL_SET_TEXTURE_ARRAY_SIZE);
        //creating the descImage for each texture in the array
        for (uint32_t i = 0; i < TEMPORAL_SET_TEXTURE_ARRAY_SIZE; ++i)
        {
            descFrameImageInfo[i].sampler = nullptr;
            descFrameImageInfo[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
            descFrameImageInfo[i].imageView = _defaultTexture;
        }

        auto temporalDescriptorSet = descSet->getDescSet();

        vk::WriteDescriptorSet sampWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                  temporalDescriptorSet,
                                                                                  &sampler,
                                                                                  TEMPORAL_SET_SAMPLER0_SLOT);

        vk::WriteDescriptorSet samp1WriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampler,
                                                                                  temporalDescriptorSet,
                                                                                  &sampler,
                                                                                  TEMPORAL_SET_SAMPLER1_SLOT);


        vk::WriteDescriptorSet textWriteDS = _factory->createWriteDescriptorImage(vk::DescriptorType::eSampledImage,
                                                                                  temporalDescriptorSet,
                                                                                  descFrameImageInfo.data(),
                                                                                  TEMPORAL_SET_ARRAY_SLOT,
                                                                                  (int)descFrameImageInfo.size());

        vk::WriteDescriptorSet writer[3] = {sampWriteDS, samp1WriteDS, textWriteDS};
        _device.updateDescriptorSets(3, writer,0,nullptr);
    }

    void DescriptorManager::createDefaultWriteCubeMap(const shared_ptr<IDescriptorSet> &descSet)
    {
        auto cubemapSampCI = _factory->createSamplerCI(
                vk::Filter::eLinear,
                vk::SamplerAddressMode::eClampToEdge,
                vk::BorderColor::eFloatOpaqueWhite,
                0.0f,
                0.0f,
                0.0f,
                //sampler.maxLod = cubeMap.mipLevels;
                VK_LOD_CLAMP_NONE,
                vk::CompareOp::eNever);

        auto samplerMan = _globals->getResources()->getSamplerManager();
        vk::Sampler defaultSampler;
        if (samplerMan->exist(cubemapSampCI))
            defaultSampler = samplerMan->get(cubemapSampCI);
        else
            defaultSampler = samplerMan->buildSampler(cubemapSampCI);

        vector<vk::DescriptorImageInfo> descFrameImageInfo;
        descFrameImageInfo.resize(CUBEBOX_SET_TEXTURE_SIZE);
        //creating the descImage for each texture in the array
        for (uint32_t i = 0; i < CUBEBOX_SET_TEXTURE_SIZE; ++i)
        {
            descFrameImageInfo[i].sampler = defaultSampler;
            descFrameImageInfo[i].imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal;
            descFrameImageInfo[i].imageView = _defaultTexture;
        }

        auto temporalDescriptorSet = descSet->getDescSet();

        vk::WriteDescriptorSet cubeMapWriter = _factory->createWriteDescriptorImage(vk::DescriptorType::eCombinedImageSampler,
                                                                                    temporalDescriptorSet,
                                                                                    descFrameImageInfo.data(),
                                                                                    CUBEBOX_SET_TEXTURE_SAMPLER_SLOT);

        _device.updateDescriptorSets(1, &cubeMapWriter,0,nullptr);
    }

    DescriptorManager::~DescriptorManager()
    {
        _deletorQueue->flush();
    }

}