//
// Created by Enrique on 06/02/2022.
//
#include <gtest/gtest.h>
#include <ResourcesManager/ResourcesLoader.h>
#include <Core/Globals.h>
#include <ResourcesManager/TextureConfigLoader.h>
#include "FakeFactory.h"
#include <Export/VKRenderBuilder.h>

using namespace scraphat::render::vulkan;

struct ResourcesLoaderTest : testing::Test
{
    shared_ptr<Globals> globals;
    shared_ptr<VKCore> core;
    shared_ptr<VKRenderBuilder> renderBuilder;
    shared_ptr<VKResources> resources;
    shared_ptr<ResourcesLoader> loader;
    shared_ptr<IResourceFactory> factory;

    ResourcesLoaderTest()
    {
        auto _window = make_shared<Window>();
        _window->setWindowParams(1,1,"Vulkan Renderer");
        _window->initWindow();

#ifdef _DEBUG
        renderBuilder = make_shared<VKRenderBuilder>("Vulkan Renderer", _window, true);
#else
        renderBuilder = make_shared<VKRenderBuilder>("Vulkan Renderer", _window, false);
#endif

        renderBuilder->build();
        core = renderBuilder->getVulkanCore();
        resources = make_shared<VKResources>(core);

        loader = make_shared<ResourcesLoader>(resources->getFactory());
        factory = resources->getFactory();
        globals = make_shared<Globals>();
        globals->setResources(resources);
        globals->setCore(core);
        loader->setVKResources(resources);
    }

    ~ResourcesLoaderTest()
    {

    }
};

TEST_F(ResourcesLoaderTest, LoadAndBuild)
{
    //create the samplers if does not exists..
    shared_ptr<vector<vk::SamplerCreateInfo>> samplers = make_shared<vector<vk::SamplerCreateInfo>>();
    samplers->reserve(10);
    auto albedoSampCI = factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eRepeat);
    auto nMapSampCI = factory->createSamplerCI(vk::Filter::eLinear, vk::SamplerAddressMode::eClampToBorder);
    samplers->push_back(albedoSampCI);
    samplers->push_back(nMapSampCI);

    shared_ptr<vector<ResourcesLoader::ShaderDesc>> _shadersPath = make_shared<vector<ResourcesLoader::ShaderDesc>>();

    string wp = ".";
    if (wp.at(wp.size() - 1) != '/' && wp.at(wp.size() - 1) != '\\')
        wp.push_back('\\');

    /******************************************START SHADERS NEEDED BY THE RENDER IN RELEASE MODE(COPY&PASTE)********************************************************/
    /**********************************************CSO FILES************************************************/
    //setting up shaders
    _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "\\Shaders\\AdditiveBlending_PS.frag.spv",
                                                        SHADER_TYPE::PIXEL_SHADER,
                                                        ResourcesLoader::SHADER_EXT::SHADER_SPV));

    //setting up shaders
    _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "\\Shaders\\CameraPosition_VS.vert.spv",
                                                        SHADER_TYPE::VERTEX_SHADER,
                                                        ResourcesLoader::SHADER_EXT::SHADER_SPV));

//setting up shaders
    _shadersPath->push_back(ResourcesLoader::ShaderDesc(wp + "\\Shaders\\GaussianBlur_PS.frag.spv",
                                                        SHADER_TYPE::PIXEL_SHADER,
                                                        ResourcesLoader::SHADER_EXT::SHADER_SPV));



    loader->setSamplers(samplers);
    loader->setShadersPath(_shadersPath);

    shared_ptr<vector<string>> text = make_shared<vector<string>>();
    text->push_back(".\\data\\sweater\\shaders.bin");

    //to get the textures ready to be build by using ResourcesLoader
    TextureConfigLoader textConfLoader;
    auto texturesDesc = make_shared<vector<TextureDescription>>();

    //read each texture config file and merge all textures in one array to be build
    for (int i = 0; i < text->size(); i++)
    {
        textConfLoader.setFilename(text->at(i));
        textConfLoader.read();
        auto texturesPath = textConfLoader.getTextures();

        //copying new textures
        for (int j = 0; j<texturesPath->size(); j++)
            texturesDesc->push_back(texturesPath->at(j));
    }

    loader->setTexturesPath(texturesDesc);
    loader->buildAll();

    EXPECT_EQ(resources->getSamplerManager()->count(), 2);
    EXPECT_EQ(resources->getShaderManager()->count(SHADER_TYPE::PIXEL_SHADER), 2);
    EXPECT_EQ(resources->getShaderManager()->count(SHADER_TYPE::VERTEX_SHADER), 1);
    EXPECT_EQ(resources->getTextureManager()->count(), 4);

    EXPECT_TRUE(resources->getShaderManager()->exist(SHADER_TYPE::PIXEL_SHADER, PathHelper::getAbsolute(wp + "\\Shaders\\AdditiveBlending_PS.frag.spv")));
    EXPECT_TRUE(resources->getShaderManager()->exist(SHADER_TYPE::VERTEX_SHADER, PathHelper::getAbsolute(wp + "\\Shaders\\CameraPosition_VS.vert.spv")));

}