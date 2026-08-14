#pragma once

#ifndef VULKAN_RENDERER_CAMERA_H
#define VULKAN_RENDERER_CAMERA_H
#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <vector>
#include "Def/AXES_HAND.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <Def/BufferType.h>
#include "BoundingBox.h"
using namespace std;

namespace scraphat::render::vulkan
{

/**
 * The camera class is a virtual representation of a camera in the real world
 */
class Camera
{
private:
	// Camera Position
	glm::vec3 _pos = { 1.0f, 0.0f, 1.0f };

	// Target Look At
    glm::vec3 _target = { 0.0f, 0.0f, 0.0f };

	// Target Look At
    glm::vec3 _up = { 0.0f, 1.0f, 0.0f };

	// Field of View Angle
	float _fov = glm::half_pi<float>();

	// Window's width
	uint32_t _viewportWidth = 800;

	// Window's height
	uint32_t _viewportHeight = 600;

	// Nearest view frustum plane
	float _nearPlane = 1.0f;

	// Far view frustum plane
	float _farPlane = 100.0f;

	// View matrix.
	glm::mat4 _view = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

	// Projection matrix
    glm::mat4 _proj = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

	// Ortho matrix for drawing without tranformation
	//XMFLOAT4X4	ortho_;

	// Indicates wether the Matrices should init
	bool _updateView = false;

	// Indicates wether the Matrices should init
	bool _updateProjection = false;

    shared_ptr<Projections> _projections;

    //to define the system of the camera(right hand or left hand)
	AXES_HAND _axesHand = AXES_HAND::RIGHT_HAND;

	// Update the matrices (can improve to init only the matrices required)
	void update();

public:
	Camera() :
		_pos({ 0.0f, 1.0f, 1.0f }),
		_target({ 0.0f, 1.0f, 0.0f }),
		_up({ 0.0f, 1.0f, 0.0f }),
		_fov(glm::pi<float>() / 3),
		_viewportWidth(1024),
		_viewportHeight(768),
		_nearPlane(0.001f),
		_farPlane(10.0f),
		_updateView(true),
		_updateProjection(true)
	{
	    _projections = make_shared<Projections>();
		update();
	};

	Camera(Camera const&) = default;

	shared_ptr<Projections> getProjections();

	// Sets the camera's position
	// float x, float y, float z: Position Coords
	void setPos(float x, float y, float z);

	// Sets the camera's target
	// float x, float y, float z: Target coord
	void setTarget(float x, float y, float z);

	// Sets the camera's up. THIS VECTOR MUST BE SET RELATIVE TO POSITION
	// float x, float y, float z: Up coords
	void setUp(float x, float y, float z);

	// Field of View Angle (in Radians)
	void setFov(float radians);

	// Window's width
	void setViewportWidth(uint32_t val);

	// Window's height
	void setViewportHeight(uint32_t val);

	// Nearest view frustum plane
	void setNearPlane(float nearPlane);

	// Far view frustum plane
	void setFarPlane(float farPlane);

	// Adjust the view to the bounding box.
	// This is done by placing the target and position of the camera in the middle of the bbox
	// and then moving the z coordinate, creating a `horizontal looking` effect.
	void adjustToBoundingBox(BoundingBox bbox);

	// Sets the camera's position
	// float x, float y, float z: Position Coords
	glm::vec3 getPos() { return _pos; }

	// Sets the camera's target
	// float x, float y, float z: Target coord
	glm::vec3 getTarget() { return _target; }

	// Sets the camera's up
	// float x, float y, float z: Up coords
    glm::vec3 getUp() { return _up; }

	// Field of View Angle
	float getFov() { return _fov; };

	// Window's width
	uint32_t getViewportWidth() { return _viewportWidth; };

	// Window's height
	uint32_t getViewportHeight() { return _viewportHeight; };

	// Nearest view frustum plane
	float getNearPlane() { return _nearPlane; };

	// Far view frustum plane
	float getFarPlane() { return _farPlane; };

	// View matrix
	glm::mat4 getView();

	// Projection matrix
    glm::mat4 getProjection();

	//to set the axes hand
	void setAxesHand(AXES_HAND hand);
	
	//to get the axes hand
    AXES_HAND getAxesHand();

	std::vector<glm::vec4> getFrustumPlanes();

};

}
#endif //VULKAN_RENDERER_CAMERA_H
