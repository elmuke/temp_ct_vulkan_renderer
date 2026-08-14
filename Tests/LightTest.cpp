//
// Created by Enrique on 05/02/2022.
//

#include <Renderer/Light.h>
#include <gtest/gtest.h>

using namespace std;
using namespace scraphat::render::vulkan;

/*
Test light methods
*/

struct LightTesting : testing::Test
{
    Light* light;

    LightTesting()
    {
        glm::vec3 pos = glm::vec3({ 1,2,3 });
        glm::vec4 color = glm::vec4({ 4,3,2,1 });
        light = new Light(pos,color);
    }

    ~LightTesting()
    {
        delete light;
    }
};

/*
Testing setGet color and position
*/
TEST_F(LightTesting, initGetColorPosition)
{
    auto color = light->getColor();
    auto pos = light->getPosition();
    EXPECT_NEAR(color.x, 4.0f, 0.000001);
    EXPECT_NEAR(color.y, 3.0f, 0.000001);
    EXPECT_NEAR(color.z, 2.0f, 0.000001);
    EXPECT_NEAR(color.w, 1.0f, 0.000001);

    EXPECT_NEAR(pos.x, 1.0f, 0.000001);
    EXPECT_NEAR(pos.y, 2.0f, 0.000001);
    EXPECT_NEAR(pos.z, 3.0f, 0.000001);
}

/*
testing set and get methods as setBias, setGenerateShadow
*/
TEST_F(LightTesting, setGetMethods)
{
    light->setBias(0.0005f);
    light->setGenerateShadow(true);
    EXPECT_NEAR(light->getBias(), 0.0005f, 0.000001);
    EXPECT_EQ(light->generatesShadow(), true);
    light->setSpecularColor(0.1f, 0.2f, 0.3f, 1.0f);
    auto specular = light->getSpecularColor();
    EXPECT_NEAR(specular.x, 0.1f, 0.000001);
    EXPECT_NEAR(specular.y, 0.2f, 0.000001);
    EXPECT_NEAR(specular.z, 0.3f, 0.000001);
    EXPECT_NEAR(specular.w, 1.0f, 0.000001);
}

/*
testing if the View Projection matrix is generated successfully
*/
TEST_F(LightTesting, generateVPMatrix)
{
    glm::vec3 up = glm::vec3(0, 1, 0);
    float fov = glm::half_pi<float>();
    float screenAspect = 1.0f;
    float nearPlane = 0.01f;
    float farPlane = 10.0f;
    auto pos = light->getPosition();
    light->generateVPMatrix(up, fov, nearPlane, farPlane, screenAspect);

    auto viewOK = glm::lookAt(pos ,
                              glm::vec3(0.0f, 1.0f, 0.0f),
                              up);
    auto projOK = glm::perspective(fov, screenAspect, nearPlane, farPlane);
    projOK[1][1] *= -1;

    auto proj = light->getProjectionMatrix();
    auto view = light->getViewMatrix();

    for (int i=0; i<4; i++)
        for (int j=0; j<4; j++)
        {
            EXPECT_NEAR(proj[i][j], projOK[i][j], 0.000001);
            EXPECT_NEAR(view[i][j], viewOK[i][j], 0.000001);
        }

}
