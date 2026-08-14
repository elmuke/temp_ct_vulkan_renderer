//
// Created by Enrique on 05/02/2022.
//

#include <Settings/AOSettings.h>
#include <Settings/ColorInterpolationSettings.h>
#include <Settings/LightsSettings.h>
#include <Settings/Settings.h>
#include <Settings/SystemSettings.h>
#include <gtest/gtest.h>

using namespace std;
using namespace scraphat::render::vulkan;

INIReader iniReader("./data/readerTester/render.ini");

struct SystemSettingsTester : testing::Test
{
    shared_ptr<Camera> camera = make_shared<Camera>();

    SystemSettings* reader;

    SystemSettingsTester()
    {
        reader = new SystemSettings();
    }

    ~SystemSettingsTester()
    {
        delete reader;
    }
};

struct CameraReaderTester : testing::Test
{
    shared_ptr<Camera> camera = make_shared<Camera>();
    CameraSettings* reader;

    CameraReaderTester()
    {
        reader = new CameraSettings();
    }

    ~CameraReaderTester()
    {
        delete reader;
    }
};

struct SettingsTester : testing::Test
{
    Settings* reader;

    SettingsTester()
    {
        reader = new Settings();
    }

    ~SettingsTester()
    {
        delete reader;
    }
};


struct LightsSettingsTester : testing::Test
{
    LightsSettings* reader;

    LightsSettingsTester()
    {
        reader = new LightsSettings();
    }

    ~LightsSettingsTester()
    {
        delete reader;
    }
};

struct AOSettingsTester : testing::Test
{
    AOSettings* reader;

    AOSettingsTester()
    {
        reader = new AOSettings();
    }

    ~AOSettingsTester()
    {
        delete reader;
    }
};

struct ColorInterpolationSettingsTester : testing::Test
{
    ColorInterpolationSettings* reader;

    ColorInterpolationSettingsTester()
    {
        reader = new ColorInterpolationSettings();
    }

    ~ColorInterpolationSettingsTester()
    {
        delete reader;
    }
};

TEST_F(AOSettingsTester, testReadAOSettings)
{
    reader->read(iniReader);

    EXPECT_EQ(reader->type, "HEMISPHERE_SSAO");
    EXPECT_EQ(reader->kernelSize, 128);
    EXPECT_NEAR(reader->radius, 0.06f, 0.0001f);
}

TEST_F(ColorInterpolationSettingsTester, testReadColorInterpolationSettings)
{
    reader->read(iniReader);

    EXPECT_EQ(reader->colors.size(), 4);

    EXPECT_NEAR(reader->highContrastFactor, 1.0f, 0.0001f);
    EXPECT_NEAR(reader->pbrDiffuseBaseColor.x, 1.0f, 0.0001f);
    EXPECT_NEAR(reader->pbrDiffuseBaseColor.y, 1.0f, 0.0001f);
    EXPECT_NEAR(reader->pbrDiffuseBaseColor.z, 1.0f, 0.0001f);
    EXPECT_NEAR(reader->pbrDiffuseBaseColor.w, 1.0f, 0.0001f);

    EXPECT_NEAR(reader->colors.at(0).color[0], 0.0f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(0).color[1], 0.0f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(0).color[2], 1.0f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(0).value, -0.2f, 0.0001f);

    EXPECT_NEAR(reader->colors.at(1).color[0], 0.808f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(1).color[1], 1.0f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(1).color[2], 0.624, 0.0001f);
    EXPECT_NEAR(reader->colors.at(1).value, 0.0f, 0.0001f);

    EXPECT_NEAR(reader->colors.at(2).color[0], 1.0f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(2).color[1], 0.659f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(2).color[2], 0.0, 0.0001f);
    EXPECT_NEAR(reader->colors.at(2).value, 0.12f, 0.0001f);

    EXPECT_NEAR(reader->colors.at(3).color[0], 0.913f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(3).color[1], 0.2f, 0.0001f);
    EXPECT_NEAR(reader->colors.at(3).color[2], 0.0, 0.0001f);
    EXPECT_NEAR(reader->colors.at(3).value, 0.2f, 0.0001f);

    EXPECT_NEAR(reader->overlayFactor, 0.15f, 0.0001f);
    EXPECT_EQ(reader->medianEnabled, true);
    EXPECT_EQ(reader->medianType, MEDIAN_FILTER_TYPE_DEFS::MEDIAN_POISSON);
    EXPECT_NEAR(reader->size, 10.0f, 0.0001f);
    EXPECT_NEAR(reader->medianPoissonRadius, 3.0f, 0.0001f);

    EXPECT_EQ(reader->gaussEnabled, true);
    EXPECT_NEAR(reader->gaussSize, 16.0f, 0.0001f);
    EXPECT_NEAR(reader->gaussRho, 3.0f, 0.0001f);
}


TEST(LightReaderTest, testReadLights)
{
    SystemSettings sysSet;
    sysSet.readAll(iniReader);

    auto lightSet = sysSet.getLightSettings();
    auto lights = lightSet->getLights();
    EXPECT_EQ(lights->size(), 5);

    //light 0
    EXPECT_NEAR(lights->at(0)->getPosition().x, 4.4376f,0.0001f);
    EXPECT_NEAR(lights->at(0)->getPosition().y, 2.67206f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getPosition().z, 6.46789f, 0.0001f);

    EXPECT_NEAR(lights->at(0)->getColor().x, 0.827451f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getColor().y, 0.827451f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getColor().z, 0.827451f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getColor().w, 1.5f, 0.0001f);

    EXPECT_NEAR(lights->at(0)->getSpecularColor().x, 0.827451f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getSpecularColor().y, 0.827451f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getSpecularColor().z, 0.827451f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getSpecularColor().w, 1.0f, 0.0001f);

    EXPECT_NEAR(lights->at(0)->getBias(), 0.000005f, 0.0001f);
    EXPECT_EQ(lights->at(0)->generatesShadow(), true);

    EXPECT_NEAR(lights->at(0)->getLightSize(), 40.0f, 0.0001f);
    EXPECT_NEAR(lights->at(0)->getFov(), 6.0f, 0.0001f);

    //light 1
    EXPECT_NEAR(lights->at(1)->getPosition().x, -5.5f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getPosition().y, 5.5f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getPosition().z, 2.0f, 0.0001f);

    EXPECT_NEAR(lights->at(1)->getColor().x, 0.8f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getColor().y, 0.75f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getColor().z, 0.62f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getColor().w, 1.2f, 0.0001f);

    EXPECT_NEAR(lights->at(1)->getSpecularColor().x, 0.784314f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getSpecularColor().y, 0.729412f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getSpecularColor().z, 0.619608f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getSpecularColor().w, 1.0f, 0.0001f);

    EXPECT_NEAR(lights->at(1)->getBias(), 0.000005f, 0.0001f);
    EXPECT_EQ(lights->at(1)->generatesShadow(), true);

    EXPECT_NEAR(lights->at(1)->getLightSize(), 40.0f, 0.0001f);
    EXPECT_NEAR(lights->at(1)->getFov(), 6.0f, 0.0001f);

    //light 2
    EXPECT_NEAR(lights->at(2)->getPosition().x, 5.83714f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getPosition().y, 0.86598f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getPosition().z, -2.0f, 0.0001f);

    EXPECT_NEAR(lights->at(2)->getColor().x, 0.619608f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getColor().y, 0.745098f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getColor().z, 0.784314f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getColor().w, 1.5f, 0.0001f);

    EXPECT_NEAR(lights->at(2)->getSpecularColor().x, 0.619608f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getSpecularColor().y, 0.745098f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getSpecularColor().z, 0.784314f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getSpecularColor().w, 1.0f, 0.0001f);

    EXPECT_NEAR(lights->at(2)->getBias(), 0.000005f, 0.0001f);
    EXPECT_EQ(lights->at(2)->generatesShadow(), true);

    EXPECT_NEAR(lights->at(2)->getLightSize(), 20.0f, 0.0001f);
    EXPECT_NEAR(lights->at(2)->getFov(), 6.0f, 0.0001f);

    //light 3
    EXPECT_NEAR(lights->at(3)->getPosition().x, -0.0365002f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getPosition().y, 6.45672f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getPosition().z, 0.0169705f, 0.0001f);

    EXPECT_NEAR(lights->at(3)->getColor().x, 0.505882f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getColor().y, 0.501961f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getColor().z, 0.462745f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getColor().w, 1.0f, 0.0001f);

    EXPECT_NEAR(lights->at(3)->getSpecularColor().x, 0.505882f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getSpecularColor().y, 0.501961f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getSpecularColor().z, 0.462745f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getSpecularColor().w, 1.0f, 0.0001f);

    EXPECT_NEAR(lights->at(3)->getBias(), 0.000005f, 0.0001f);
    EXPECT_EQ(lights->at(3)->generatesShadow(), true);

    EXPECT_NEAR(lights->at(3)->getLightSize(), 40.0f, 0.0001f);
    EXPECT_NEAR(lights->at(3)->getFov(), 6.0f, 0.0001f);

    //light 4
    EXPECT_NEAR(lights->at(4)->getPosition().x, -5.0f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getPosition().y, 0.0f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getPosition().z, -6.0f, 0.0001f);

    EXPECT_NEAR(lights->at(4)->getColor().x, 1.0f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getColor().y, 1.0f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getColor().z, 1.0f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getColor().w, 3.0f, 0.0001f);

    EXPECT_NEAR(lights->at(4)->getSpecularColor().x, 0.6f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getSpecularColor().y, 0.6f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getSpecularColor().z, 0.6f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getSpecularColor().w, 1.0f, 0.0001f);

    EXPECT_NEAR(lights->at(4)->getBias(), 0.000005f, 0.0001f);
    EXPECT_EQ(lights->at(4)->generatesShadow(), false);

    EXPECT_NEAR(lights->at(4)->getLightSize(), 5.0f, 0.0001f);
    EXPECT_NEAR(lights->at(4)->getFov(), 6.0f, 0.0001f);
}

TEST_F(SettingsTester, testReadSettings)
{
    reader->read(iniReader);

    EXPECT_NEAR(reader->windowWidth, 1024.0f, 0.00001f);
    EXPECT_NEAR(reader->windowHeight, 768.0f, 0.00001f);
    EXPECT_NEAR(reader->lightNumber, 5.0f, 0.00001f);
    EXPECT_NEAR(reader->attenuationA, 0.0f, 0.00001f);
    EXPECT_NEAR(reader->attenuationB, 0.2f, 0.00001f);
    EXPECT_NEAR(reader->exposure, 20.0f, 0.00001f);
    EXPECT_NEAR(reader->exposureV2, 12.0f, 0.00001f);
    EXPECT_NEAR(reader->ambientIntensity, 0.013f,0.00001f);
    EXPECT_NEAR(reader->background.x, 0.941177f, 0.00001f);
    EXPECT_NEAR(reader->background.y, 0.941177f, 0.00001f);
    EXPECT_NEAR(reader->background.z, 0.941177f, 0.00001f);
    EXPECT_NEAR(reader->background.w, 1.0f, 0.00001f);
    EXPECT_EQ(reader->samplerType, "POISSON");
    EXPECT_NEAR(reader->samplerSize, 3.0f,0.00001f);
    EXPECT_NEAR(reader->shadowMapResolution, 1024.0f, 0.00001f);
    EXPECT_EQ(reader->meshType, MESH_TYPE::EXTENDED_NO_INDEXED);
    EXPECT_EQ(reader->exposureV2, 12);
    EXPECT_EQ(reader->jpgQuality, 95);
}

TEST_F(CameraReaderTester, testReadCameraSettings)
{
    reader->read(iniReader);

    EXPECT_NEAR(reader->positionX, 0.0f, 0.00001f);
    EXPECT_NEAR(reader->positionY, 1.0f, 0.00001f);
    EXPECT_NEAR(reader->positionZ, 6.0f, 0.00001f);

    EXPECT_NEAR(reader->targetX, 0.0f, 0.00001f);
    EXPECT_NEAR(reader->targetY, 0.86f, 0.00001f);
    EXPECT_NEAR(reader->targetZ, 0.0f, 0.00001f);
    EXPECT_NEAR(reader->fov, 0.3f, 0.00001f);
    EXPECT_NEAR(reader->nearPlane, 4.0f, 0.00001f);
    EXPECT_NEAR(reader->farPlane, 8.0f, 0.00001f);
}

TEST_F(SystemSettingsTester, testReadSettings)
{
    reader->readAll(iniReader);

    EXPECT_NE(reader->getAOSettings(), nullptr);
    EXPECT_NE(reader->getCameraSettings(), nullptr);
    EXPECT_NE(reader->getColorInterpolationSettings(), nullptr);
    EXPECT_NE(reader->getLightSettings(), nullptr);
    EXPECT_NE(reader->getSettings(), nullptr);
}