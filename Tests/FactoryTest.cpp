//
// Created by Enrique on 07/04/2022.
//

#include <gtest/gtest.h>
#include <ResourcesManager/ResourcesLoader.h>
#include <Core/Globals.h>
#include <ResourcesManager/TextureConfigLoader.h>
#include <Factory/IResourceFactory.h>
#include <Factory/VKFactory.h>
#include <Export/VKRenderBuilder.h>
#include <memory>
#include <string>
using namespace std;

using namespace scraphat::render::vulkan;

struct Factory : testing::Test
{
    shared_ptr<Globals> globals;
    shared_ptr<VKCore> core;
    shared_ptr<VKRenderBuilder> renderBuilder;
    shared_ptr<VKResources> resources;
    shared_ptr<ResourcesLoader> loader;
    shared_ptr<IResourceFactory> factory;

    Factory()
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

    ~Factory()
    {

    }
};

TEST_F(Factory, testReadHDRI)
{
    auto allocatedImage = factory->buildHDRFromFile("./data/HDRI/STUDIOH_002ST.hdr");
    // TODO: redefine test
//    EXPECT_GT(allocatedImage.vkImage, 0);
}

TEST_F(Factory, testReadCubeMap)
{
    shared_ptr<vector<string>> paths = make_shared<vector<string>>();
    paths->push_back("./data/skybox/right.jpg");
    paths->push_back("./data/skybox/left.jpg");
    paths->push_back("./data/skybox/top.jpg");
    paths->push_back("./data/skybox/bottom.jpg");
    paths->push_back("./data/skybox/front.jpg");
    paths->push_back("./data/skybox/back.jpg");

    auto allocatedImage = factory->buildCubeMapFromFiles(paths);
    // TODO: redefine test
//    EXPECT_GT(allocatedImage.vkImage, 0);
}