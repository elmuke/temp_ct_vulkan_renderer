//
// Created by Enrique on 06/02/2022.
//

#include "File/FileReader.h"
#include "File/InfTextureReader.h"
#include <gtest/gtest.h>
#include <Utils/PathHelper.h>
using namespace scraphat::render::vulkan;

using namespace std;

//test read of mesh..
struct FileReaderTest : testing::Test
{
    FileReader* file;

    FileReaderTest()
    {
        file = new FileReader("./data/simulated.mesh");
    }

    ~FileReaderTest()
    {
        delete file;
    }
};

//test read of texture file..
struct InfTextureReaderTest : testing::Test
{
    InfTextureReader* file;

    InfTextureReaderTest()
    {
        file = new InfTextureReader();
        file->setFilename("./data/","shaders.bin");

    }

    ~InfTextureReaderTest()
    {
        delete file;
    }
};


TEST_F(FileReaderTest, ReadFile)
{
    shared_ptr<Data> data = make_shared<Data>();
    file->setData(data);
    file->readAll();

    EXPECT_EQ(data->getMeshManager()->getMeshQtty(),1);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElementQtty(), 6);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElements()->size(), 6);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getMeshVertexQtty(), 6269);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getMeshCoords()->size(), 6269);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getNormalQtty(), 6269);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getNormalsCoords()->size(), 6269);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getMeshTriangleIdxQtty(), 11948);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getMeshTriangleIndexes()->size(), 11948);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getTextureVertexQtty(), 6269);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getTextureTriangleIndexes()->size(), 11948);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getMesh()->getMeshType(), MESH_TYPE::INDEXED_MESH);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(0)->getStartIdx(), 0);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(0)->getEndIdx(), 468);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(0)->getAmount(), 469);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(0)->getTextureId(), 1);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(1)->getStartIdx(), 469);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(1)->getEndIdx(), 935);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(1)->getAmount(), 467);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(1)->getTextureId(), 1);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(2)->getStartIdx(), 936);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(2)->getEndIdx(), 1394);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(2)->getAmount(), 459);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(2)->getTextureId(), 1);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(3)->getStartIdx(), 1395);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(3)->getEndIdx(), 1861);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(3)->getAmount(), 467);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(3)->getTextureId(), 1);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(4)->getStartIdx(), 1862);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(4)->getEndIdx(), 4035);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(4)->getAmount(), 2174);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(4)->getTextureId(), 1);

    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(5)->getStartIdx(), 4036);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(5)->getEndIdx(), 6268);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(5)->getAmount(), 2233);
    EXPECT_EQ(data->getMeshManager()->getMesh(0)->getElement(5)->getTextureId(), 1);
}

TEST_F(InfTextureReaderTest, ReadFile)
{
    MaterialManager::SPtr mat = make_shared<MaterialManager>();
    file->setMaterialManager(mat);
    file->fill();

    //testing the amount of slots..
    EXPECT_EQ(mat->getSlotNumber(), 4);
    EXPECT_EQ(mat->getSlotManager()->getSlotQtty(),4);

    //testing the slot 0 values and type..
    EXPECT_EQ(mat->getSlotManager()->getSlot(0)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);
    EXPECT_EQ(mat->getSlotManager()->getSlot(0)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);
    EXPECT_NEAR(mat->getSlotManager()->getSlot(0)->getColor().r, 0.0f, 0.000001f );
    EXPECT_NEAR(mat->getSlotManager()->getSlot(0)->getColor().g, 0.0f, 0.000001f);
    EXPECT_NEAR(mat->getSlotManager()->getSlot(0)->getColor().b, 0.0f, 0.000001f);
    EXPECT_NEAR(mat->getSlotManager()->getSlot(0)->getColor().a, 0.0f, 1.000001f);

    //testing the slot 1 values and type..
    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);
    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);
    PathHelper helper;
    auto sweater = helper.getAbsolute("./data/sweater base.jpg");

    std::replace( sweater.begin(), sweater.end(), '\\', '/' );
    std::string tmpStr = mat->getSlotManager()->getSlot(1)->getPath();
    std::replace( tmpStr.begin(), tmpStr.end(), '\\', '/' );
    EXPECT_EQ(tmpStr, sweater);

    //testing the slot 2 values and type..
    EXPECT_EQ(mat->getSlotManager()->getSlot(2)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);
    EXPECT_EQ(mat->getSlotManager()->getSlot(2)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);
    EXPECT_NEAR(mat->getSlotManager()->getSlot(2)->getColor().r, 1.0f, 0.000001f);
    EXPECT_NEAR(mat->getSlotManager()->getSlot(2)->getColor().g, 1.0f, 0.000001f);
    EXPECT_NEAR(mat->getSlotManager()->getSlot(2)->getColor().b, 1.0f, 0.000001f);
    EXPECT_NEAR(mat->getSlotManager()->getSlot(2)->getColor().a, 1.0f, 1.000001f);



    //testing the slot 3 values and type..
    EXPECT_EQ(mat->getSlotManager()->getSlot(3)->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);
    auto sweater01_normal_map = helper.getAbsolute("./data/sweater01_normal_map.png");
    std::replace( sweater01_normal_map.begin(), sweater01_normal_map.end(), '\\', '/' );
    tmpStr = mat->getSlotManager()->getSlot(3)->getPath();
    std::replace( tmpStr.begin(), tmpStr.end(), '\\', '/' );
    EXPECT_EQ(tmpStr, sweater01_normal_map);
}

TEST(TextureReaderTest, ReadFileV2)
{
    InfTextureReader* file;
    file = new InfTextureReader();
    file->setFilename("./data/camisaV2/", "rendering.bin");

    MaterialManager::SPtr mat = make_shared<MaterialManager>();
    file->setMaterialManager(mat);
    file->fill();

    //testing the amount of slots..
    EXPECT_EQ(mat->getSlotNumber(), 9);
    EXPECT_EQ(mat->getSlotManager()->getSlotQtty(), 9);

    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);
    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getColor().r, 0.905882359f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getColor().g, 0.905882359f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getColor().b, 0.905882359f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getColor().a, 1.0f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(1)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_SRGB);

    //testing the slot 3 is empty
    EXPECT_EQ(mat->getSlotManager()->getSlot(3), nullptr);

    EXPECT_EQ(mat->getSlotManager()->getSlot(4)->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);
    PathHelper helper;
    auto M_NormalMap = helper.getAbsolute("./data/camisaV2/maps/M_NormalMap.png");

    std::replace( M_NormalMap.begin(), M_NormalMap.end(), '\\', '/' );
    std::string tmpStr = mat->getSlotManager()->getSlot(4)->getPath();
    std::replace( tmpStr.begin(), tmpStr.end(), '\\', '/' );
    EXPECT_EQ(tmpStr, M_NormalMap);
    EXPECT_EQ(mat->getSlotManager()->getSlot(4)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);


    EXPECT_EQ(mat->getSlotManager()->getSlot(5)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);
    EXPECT_EQ(mat->getSlotManager()->getSlot(5)->getColor().r, 0.149019614f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(5)->getColor().g, 1.0f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(5)->getColor().b, 0.0f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(5)->getColor().a, 1.0f);
    EXPECT_EQ(mat->getSlotManager()->getSlot(5)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);

    EXPECT_EQ(mat->getMaterialQtty(), 2);

    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ALBEDO)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_SRGB);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ALBEDO)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ALBEDO)->getColor().r, 0.905882359f);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ALBEDO)->getColor().g, 0.905882359f);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ALBEDO)->getColor().b, 0.905882359f);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ALBEDO)->getColor().a, 1.0f);

    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_NORMAL_MAP)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_NORMAL_MAP)->getTextureType(), TEXTURE_CONFIG::TYPE_FILE_PATH);
    tmpStr = mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_NORMAL_MAP)->getPath();
    std::replace( tmpStr.begin(), tmpStr.end(), '\\', '/' );
    EXPECT_EQ(tmpStr, M_NormalMap);

    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_METALNESS)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_METALNESS)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);

    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ROUGHNESS)->getTextureFormat(), TEXTURE_FORMAT::TEXTURE_RGB);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_ROUGHNESS)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);

    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_MIXING), nullptr);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_SOLID), nullptr);

    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_AO)->getTextureType(), TEXTURE_CONFIG::TYPE_COLOR);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_AO)->getColor().r, 0.149019614f);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_AO)->getColor().g, 1.0f);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_AO)->getColor().b, 0.0f);
    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_AO)->getColor().a, 1.0f);

    EXPECT_EQ(mat->getMaterialByIdx(0)->getSlot(TEXTURE_TYPE::TEXTURE_SHADOW_MAP), nullptr);
}
