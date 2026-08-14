//
// Created by Enrique on 06/02/2022.
//

#include "Model/IModel.h"
#include "Model/ModelCreator.h"
#include "FakeFactory.h"
#include <gtest/gtest.h>
#include "File/FileReader.h"

using namespace scraphat::render::vulkan;

struct ModelCreatorTest : testing::Test
{
    ModelCreator* creator;
    shared_ptr<Globals> globals;
    shared_ptr<VKCore> core;

    ModelCreatorTest()
    {
        core = make_shared<VKCore>();
        shared_ptr<VKResources> res = make_shared<VKResources>(core);
        globals = make_shared<Globals>();
        globals->setResources(res);
        creator = new ModelCreator();
        creator->setGlobals(globals);
    }

    ~ModelCreatorTest()
    {
        delete creator;
    }
};


TEST_F(ModelCreatorTest, createFullModels)
{
    shared_ptr<FakeFactory> fake = make_shared< FakeFactory>(nullptr);

    FileReader* file = new FileReader("./data/simulated.mesh");
    shared_ptr<Data> data = make_shared<Data>();
    file->setData(data);
    file->readAll();

    creator->setMesh(data->getMeshManager()->getMesh(0));
    creator->setModel(RENDER_MODEL_TYPE::RENDER_PBR);
    creator->createFullModel();
    auto models = creator->getModels();
    auto model = models->at(0);

    EXPECT_EQ(models->size(), 6);
    EXPECT_EQ(models->at(0)->getVertexCount(), 7776);
    EXPECT_EQ(models->at(0)->getFaceCount(), 2592);

    EXPECT_EQ(models->at(1)->getVertexCount(), 7740);
    EXPECT_EQ(models->at(1)->getFaceCount(), 2580);

    EXPECT_EQ(models->at(2)->getVertexCount(), 7596);
    EXPECT_EQ(models->at(2)->getFaceCount(), 2532);

    EXPECT_EQ(models->at(3)->getVertexCount(), 7740);
    EXPECT_EQ(models->at(3)->getFaceCount(), 2580);

    EXPECT_EQ(models->at(4)->getVertexCount(), 37782);
    EXPECT_EQ(models->at(4)->getFaceCount(), 12594);

    EXPECT_EQ(models->at(5)->getVertexCount(), 38898);
    EXPECT_EQ(models->at(5)->getFaceCount(), 12966);

    for (int i=0; i<models->size(); ++i)
    {
        EXPECT_EQ(models->at(i)->getModelType(), RENDER_MODEL_TYPE::RENDER_PBR);
        EXPECT_EQ(models->at(i)->getCreateIndexes(), false);
        EXPECT_EQ(models->at(i)->getTwoSidedRender(), true);
    }
}

TEST_F(ModelCreatorTest, createHybrid)
{
    FileReader* file = new FileReader("./data/simulated.mesh");
    shared_ptr<Data> data = make_shared<Data>();
    file->setData(data);
    file->readAll();

    creator->setMesh(data->getMeshManager()->getMesh(0));
    creator->setModel(RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
    creator->createFullModel();
    auto models = creator->getModels();
    auto model = models->at(0);

    EXPECT_EQ(models->size(), 6);
    EXPECT_EQ(models->at(0)->getVertexCount(), 7776);
    EXPECT_EQ(models->at(0)->getFaceCount(), 2592);

    EXPECT_EQ(models->at(1)->getVertexCount(), 7740);
    EXPECT_EQ(models->at(1)->getFaceCount(), 2580);

    EXPECT_EQ(models->at(2)->getVertexCount(), 7596);
    EXPECT_EQ(models->at(2)->getFaceCount(), 2532);

    EXPECT_EQ(models->at(3)->getVertexCount(), 7740);
    EXPECT_EQ(models->at(3)->getFaceCount(), 2580);

    EXPECT_EQ(models->at(4)->getVertexCount(), 37782);
    EXPECT_EQ(models->at(4)->getFaceCount(), 12594);

    EXPECT_EQ(models->at(5)->getVertexCount(), 38898);
    EXPECT_EQ(models->at(5)->getFaceCount(), 12966);

    for (int i=0; i<models->size(); ++i)
    {
        EXPECT_EQ(models->at(i)->getModelType(), RENDER_MODEL_TYPE::RENDER_DIFFUSE_MIXED);
        EXPECT_EQ(models->at(i)->getCreateIndexes(), false);
        EXPECT_EQ(models->at(i)->getTwoSidedRender(), true);
    }
}

TEST_F(ModelCreatorTest, createColorInterpolationModel)
{
    FileReader _reader("./data/tension/tension.mesh");
    shared_ptr<Data> data = make_shared<Data>();
    _reader.setData(data);
    _reader.readAll();

    int amount;
    ifstream file("./data/tension/tensions.txt");

    file >> amount;
    shared_ptr<vector<float>> tension = make_shared< vector<float>>();
    tension->reserve(amount);
    float tens;
    for (int i = 0; i < amount; i++)
    {
        file >> tens;
        tension->push_back(tens);
    }

    _reader.getData()->getMeshManager()->getMesh(0)->getMesh()->setTensionValues(tension);

    shared_ptr<ColorInterpolation> interpolator = make_shared<ColorInterpolation>();
    interpolator->addSortedColorPair(ColorInterpolation::ColorValuePair(0,0,0,0));
    interpolator->addSortedColorPair(ColorInterpolation::ColorValuePair(0.5, 0, 0, 0));
    interpolator->addSortedColorPair(ColorInterpolation::ColorValuePair(1.0, 0, 0, 0));

    creator->setColorInterpolator(interpolator);
    creator->setMesh(_reader.getData()->getMeshManager()->getMesh(0));
    creator->setModel(RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);

    creator->createFullModel();
    auto models = creator->getModels();
    EXPECT_EQ(models->size(), 1);
    EXPECT_EQ(models->at(0)->getVertexCount(), 275580);
    EXPECT_EQ(models->at(0)->getFaceCount(), 91860);
    EXPECT_EQ(models->at(0)->getModelType(), RENDER_MODEL_TYPE::RENDER_INTERPOLATED_COLOR_VERTEX);
    EXPECT_EQ(models->at(0)->getCreateIndexes(), false);


    auto model = models->at(0)->getModel();
    model->setExposure(0.1f);
    EXPECT_EQ(model->getExposure(), 0.1f);
    EXPECT_EQ(model->getFacesQtty(), 91860);
}