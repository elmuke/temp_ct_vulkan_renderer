
#include "Model/IModel.h"
#include "Model/InterpolatedColorModel.h"
#include <gtest/gtest.h>
#include <spdlog/sinks/basic_file_sink.h>
#include "FakeFactory.h"

using namespace scraphat::render::vulkan;

struct VKModelTest : testing::Test
{
    VKModel* vkModel;
    shared_ptr<VKCore> core;
    shared_ptr<Globals> globals;

    VKModelTest()
    {
        core = make_shared<VKCore>();
        shared_ptr<VKResources> res = make_shared<VKResources>(core);
        globals = make_shared<Globals>();
        globals->setResources(res);
        vkModel = new VKModel(globals);
    }

    ~VKModelTest()
    {
        delete vkModel;
    }
};

struct InterpolatedColorTest : testing::Test
{
    InterpolatedColorModel* model;

    InterpolatedColorTest()
    {
        shared_ptr<VKCore> core = make_shared<VKCore>();
        shared_ptr<VKResources> res = make_shared<VKResources>(core);
        shared_ptr<Globals> globals = make_shared<Globals>();
        globals->setResources(res);

        model = new InterpolatedColorModel(globals, 8, 12, false);
    }

    ~InterpolatedColorTest()
    {
        delete model;
    }
};

TEST_F(VKModelTest, buildAll)
{
    shared_ptr<FakeFactory> factory = make_shared<FakeFactory>(core);

    vkModel->setFacesQtty(2);
    EXPECT_EQ(vkModel->getFacesQtty(), 2);
/*
    shared_ptr<InterpolatedColorModel> vertex = make_shared<InterpolatedColorModel>(globals,6,3,false);
    vkModel->buildVertexBuffer<InterpolatedColorModel>(vertex.get(), 6);
    EXPECT_EQ(factory->buildVertexBufferCall, 1);
*/
}

TEST_F(InterpolatedColorTest, Init)
{
    EXPECT_EQ(model->getFaceCount(), 12);
    EXPECT_EQ(model->getVertexCount(), 8);
}

TEST_F(InterpolatedColorTest, SetGetPosition)
{
    model->setPosition(0, 1.0f, 2.0f, 3.0f);
    model->setPosition(7, 5.0f, 6.0f, 7.0f);
    InterpolatedColorVertex v0 = model->getVertex(0);
    InterpolatedColorVertex v7 = model->getVertex(7);
    EXPECT_EQ(v0.Pos.x, 1.0f);
    EXPECT_EQ(v0.Pos.y, 2.0f);
    EXPECT_EQ(v0.Pos.z, 3.0f);
    EXPECT_EQ(v7.Pos.x, 5.0f);
    EXPECT_EQ(v7.Pos.y, 6.0f);
    EXPECT_EQ(v7.Pos.z, 7.0f);
}

TEST_F(InterpolatedColorTest, SetGetNormals)
{
    model->setNormal(0, 0.0f, 1.0f, 0.0f);
    model->setNormal(7, 1.0f, 0.0f, 0.0f);
    InterpolatedColorVertex v0 = model->getVertex(0);
    InterpolatedColorVertex v7 = model->getVertex(7);
    EXPECT_EQ(v0.Norm.x, 0.0f);
    EXPECT_EQ(v0.Norm.y, 1.0f);
    EXPECT_EQ(v0.Norm.z, 0.0f);
    EXPECT_EQ(v7.Norm.x, 1.0f);
    EXPECT_EQ(v7.Norm.y, 0.0f);
    EXPECT_EQ(v7.Norm.z, 0.0f);
}

TEST_F(InterpolatedColorTest, SetGetTextureCoordinates)
{
    model->setTexture(0, 0.5f, 0.3f);
    model->setTexture(7, 0.1f, 0.2f);
    InterpolatedColorVertex v0 = model->getVertex(0);
    InterpolatedColorVertex v7 = model->getVertex(7);
    EXPECT_EQ(v0.Text.x, 0.5f);
    EXPECT_EQ(v0.Text.y, 0.3f);
    EXPECT_EQ(v7.Text.x, 0.1f);
    EXPECT_EQ(v7.Text.y, 0.2f);
}

TEST_F(InterpolatedColorTest, SetGetAlbedo)
{
    model->setAlbedo(0.1f, 0.5f, 0.3f,1);
    auto dx = model->getModel();
    auto text = dx->getTexture(TEXTURE_TYPE::TEXTURE_ALBEDO);
    EXPECT_EQ(text.color.x, 0.1f);
    EXPECT_EQ(text.color.y, 0.5f);
    EXPECT_EQ(text.color.z, 0.3f);
    EXPECT_EQ(text.color.w, 1);
}

TEST_F(InterpolatedColorTest, SetGetWVPMatrix)
{
    glm::mat4x4 world = glm::mat4x4(
            0.1f, 0.2f, 0.3f, 0.4f,
            0.5f, 0.6f, 0.7f, 0.8f,
            0.9f, 0.11f, 0.12f, 0.13f,
            0.14f, 0.15f, 0.16f, 0.17f);

    glm::mat4x4 proj = glm::mat4x4(
            0.01f, 0.02f, 0.03f, 0.04f,
            0.05f, 0.06f, 0.07f, 0.08f,
            0.09f, 0.011f, 0.012f, 0.013f,
            0.014f, 0.015f, 0.016f, 0.017f);

    glm::mat4x4 view = glm::mat4x4(
            0.001f, 0.002f, 0.003f, 0.004f,
            0.005f, 0.006f, 0.007f, 0.008f,
            0.009f, 0.0011f, 0.0012f, 0.0013f,
            0.0014f, 0.0015f, 0.0016f, 0.0017f);

    model->updateViewWorld(world);
    model->updateViewProjections(proj);
    model->updateViewMatrix(view);

    auto vkModel = model->getModel();
    auto projections = vkModel->getProjections();
    for (int i=0; i<4; ++i)
        for (int j=0; j<4; ++j)
        {
            EXPECT_NEAR(projections->projection[i][j], proj[i][j], 0.000001f);
            EXPECT_NEAR(projections->view[i][j], view[i][j], 0.000001f);
        }

}



