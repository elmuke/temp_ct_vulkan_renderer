//
// Created by Enrique on 03/02/2022.
//
#include "Renderer/Camera.h"
#include <gtest/gtest.h>

using namespace scraphat::render::vulkan;

TEST(CameraTest, TestConstructor)
{
shared_ptr<Camera> c = make_shared<Camera>();
glm::vec3 v = c->getPos();
EXPECT_EQ(v.x, 0.0f);
EXPECT_EQ(v.y, 1.0f);
EXPECT_EQ(v.z, 1.0f);

v = c->getUp();
EXPECT_EQ(v.x, 0.0f);
EXPECT_EQ(v.y, 1.0f);
EXPECT_EQ(v.z, 0.0f);

float fov = c->getFov();
EXPECT_EQ(fov, glm::pi<float>() / 3); // Pi/2 (45 deg in radians)
}

TEST(CameraTest, TestView)
{
shared_ptr<Camera> c = make_shared<Camera>();
c->setPos(0.0f, 1.0f, -5.0f);
c->setTarget(0.0f, 1.0f, 0.0f);

// The following numbers were verified by visual observation of the scene
glm::mat4x4 v = c->getView();
EXPECT_FLOAT_EQ(v[0][0], -1.00f);
EXPECT_FLOAT_EQ(v[0][1], 0.00f);
EXPECT_FLOAT_EQ(v[0][2], 0.00f);
EXPECT_FLOAT_EQ(v[0][3], 0.00f);
EXPECT_FLOAT_EQ(v[1][0], 0.00f);
EXPECT_FLOAT_EQ(v[1][1], 1.00f);
EXPECT_FLOAT_EQ(v[1][2], 0.00f);
EXPECT_FLOAT_EQ(v[1][3], 0.00f);
EXPECT_FLOAT_EQ(v[2][0], 0.00f);
EXPECT_FLOAT_EQ(v[2][1], 0.00f);
EXPECT_FLOAT_EQ(v[2][2], -1.00f);
EXPECT_FLOAT_EQ(v[2][3], 0.00f);
EXPECT_FLOAT_EQ(v[3][0], 0.00f);
EXPECT_FLOAT_EQ(v[3][1], -1.0f);
EXPECT_FLOAT_EQ(v[3][2], -5.00f);
EXPECT_FLOAT_EQ(v[3][3], 1.00f);
}
/*
TEST(CameraTest, TestProjection) {
shared_ptr<Camera> c = make_shared<Camera>();
c->setViewportWidth(800);
c->setViewportHeight(600);
c->setNearPlane(1.0f);
c->setFarPlane(100.0f);

// The following numbers were verified by visual observation of the scene
glm::mat4x4 p = c->getProjection();
EXPECT_NEAR(p[0][0], 1.2990381f, 0.0000001f);
EXPECT_FLOAT_EQ(p[0][1], 0.00f);
EXPECT_FLOAT_EQ(p[0][2], 0.00f);
EXPECT_FLOAT_EQ(p[0][3], 0.00f);
EXPECT_FLOAT_EQ(p[1][0], 0.00f);
EXPECT_NEAR(p[1][1], 1.7320508f, 0.0000001f);
EXPECT_FLOAT_EQ(p[1][2], 0.00f);
EXPECT_FLOAT_EQ(p[1][3], 0.00f);
EXPECT_FLOAT_EQ(p[2][0], 0.00f);
EXPECT_FLOAT_EQ(p[2][1], 0.00f);
EXPECT_FLOAT_EQ(p[2][2], 1.01010096f);
EXPECT_FLOAT_EQ(p[2][3], 1.00f);

EXPECT_FLOAT_EQ(p[3][0], 0.00f);
EXPECT_FLOAT_EQ(p[3][1], 0.00f);
EXPECT_FLOAT_EQ(p[3][2], -1.01010096f);
EXPECT_FLOAT_EQ(p[3][3], 0.00f);
}
 */
/*
TEST(CameraTest, TestAjustToBoundingBox) {
	Camera* c = Camera::Instance();
	c->setPos(0.0f, 1.0f, -5.0f);
	c->setTarget(0.0f, 1.0f, 0.0f);
	c->setViewportWidth(800);
	c->setViewportHeight(600);
	c->setNearPlane(1.0f);
	c->setFarPlane(100.0f);

	BoundingBox b;
	b.minX = -1.0f;
	b.minY = -1.0f;
	b.minZ = -1.0f;
	b.maxX = 1.0f;
	b.maxY = 1.0f;
	b.maxZ = 1.0f;

	c->adjustToBoundingBox(b);

	EXPECT_EQ(c->getPos().x, 0.0f);
	EXPECT_EQ(c->getPos().y, 0.0f);
	EXPECT_EQ(c->getPos().z, 2.0f);

	EXPECT_EQ(c->getTarget().x, 0.0f);
	EXPECT_EQ(c->getTarget().y, 0.0f);
	EXPECT_EQ(c->getTarget().z, 0.0f);
}*/