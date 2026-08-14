#include "Camera.h"
#include <stdexcept>

namespace scraphat::render::vulkan
{

    // Sets the camera's position
    // float x, float y, float z: Position Coords
    void Camera::setPos(float x, float y, float z)
    {
        _updateView = true;
        _pos = { x, y, z };
    }

    shared_ptr<Projections> Camera::getProjections()
    {
        if (_updateView)
            update();
        return _projections;
    }

    // Sets the camera's target
    // float x, float y, float z: Target coord
    void Camera::setTarget(float x, float y, float z)
    {
        _updateView = true;
        _target = { x, y, z };
    }

    // Sets the camera's up. THIS VECTOR MUST BE SET RELATIVE TO POSITION
    // float x, float y, float z: Up coords
    void Camera::setUp(float x, float y, float z)
    {
        _updateView = true;
        _up = { x, y, z };
    }

    // Field of View Angle
    void Camera::setFov(float radians)
    {
        _updateProjection = true;
        _fov = radians;
    };

    // Window's width
    void Camera::setViewportWidth(uint32_t val)
    {
        _updateProjection = true;
        _viewportWidth = val;
    };

    // Window's height
    void Camera::setViewportHeight(uint32_t val)
    {
        _updateProjection = true;
        _viewportHeight = val;
    };

    // Nearest view frustum plane
    void Camera::setNearPlane(float nearPlane)
    {
        _updateProjection = true;
        _nearPlane = nearPlane;
    };

    // Far view frustum plane
    void Camera::setFarPlane(float farPlane)
    {
        _updateProjection = true;
        _farPlane = farPlane;
    };

    // View matrix
    glm::mat4 Camera::getView()
    {
        if (_updateView) update();
        return _view;
    };

    // Projection matrix
    glm::mat4 Camera::getProjection()
    {
        if (_updateProjection) update();
        return _proj;
    };

    // Ortho matrix for drawing without tranformation
    /*
    XMFLOAT4X4 Camera::getOrtho()
    {
        if (updateView_) init();
        return ortho_;
    };*/

    void Camera::update()
    {

        // Update view
        if (_updateView)
        {
            _view = glm::lookAt(_pos, _target, _up);
            _updateView = false;
//            if (_axesHand == AXES_HAND::RIGHT_HAND)
//            {
//                _view = glm::lookAtRH(_pos, _target, _up);
//                _updateView = false;
//            }
//            else
//            {
//                _view = glm::lookAtLH(_pos, _target, _up);
//                _updateView = false;
//            }
        }

        // Update projection
        if (_updateProjection)
        {
//            if (_axesHand == AXES_HAND::RIGHT_HAND)
//                _proj = glm::perspectiveFovRH(_fov, (float)_viewportWidth, (float)_viewportHeight, _nearPlane, _farPlane);
//            else
//                _proj = glm::perspectiveFovLH(_fov, (float)_viewportWidth, (float)_viewportHeight, _nearPlane, _farPlane);

            _proj = glm::perspective(_fov, (float)_viewportWidth / (float)_viewportHeight, _nearPlane, _farPlane);
            _proj[1][1] *= -1;
            //ortho_ = XMMatrixOrthographicLH((float)viewportWidth_, (float)viewportHeight_, nearPlane_, farPlane_);
            _updateProjection = false;
        }

        _projections->projection = _proj;
        _projections->view = _view;
    }

    void Camera::adjustToBoundingBox(BoundingBox bbox)
    {
        if (bbox.maxX < bbox.minX || bbox.maxY < bbox.minY || bbox.maxZ < bbox.minZ)
            throw std::invalid_argument("Malformed BBox");

        // Sets the camera target in the center of the BB
        _target.x = (bbox.maxX + bbox.minX) * 0.5f;
        _target.y = (bbox.maxY + bbox.minY) * 0.5f;
        _target.z = (bbox.maxZ + bbox.minZ) * 0.5f;

        // Find the BBox size
        float dx = (bbox.maxX - bbox.minX);
        float dy = (bbox.maxY - bbox.minY);
        float dz = (bbox.maxZ - bbox.minZ);
        float bboxSize = fmax(fmax(dx, dy), dz) * 1; // 1.5 gives some head room around the object

        // Remember target is in the center of the object so distance has also to account for that (don't divide bboxsize by 2)
        float distance =  bboxSize / tanf(_fov / 2);
        if (distance < _nearPlane) distance = _nearPlane;

        // Put the eye perpendicular to the target to have an horizontal view
        _pos.x = _target.x;
        _pos.y = _target.y;
        _pos.z = _target.z + distance;

        setFarPlane(distance * (float)1.5);

        _updateView = true;
    }

	//to set the axes hand
	void Camera::setAxesHand(AXES_HAND hand)
	{
		_axesHand = hand;
	}

	//to get the axes hand
    AXES_HAND Camera::getAxesHand()
	{
		return _axesHand;
	}

	std::vector<glm::vec4> Camera::getFrustumPlanes()
	{
		update();
		glm::mat4 viewProj = glm::matrixCompMult(_view, _proj);

		//six planes of frustum		
		std::vector<glm::vec4> FrustumPlane(6);

		// Left Frustum Plane
		// Add first column of the matrix to the fourth column
		//_14 + _11
		FrustumPlane[0].x = viewProj[0][3] + viewProj[0][0];
		//_24 + _21
		FrustumPlane[0].y = viewProj[1][3] + viewProj[1][0];
		//_34 + _31
		FrustumPlane[0].z = viewProj[2][3] + viewProj[2][0];
		//_44 + _41
		FrustumPlane[0].w = viewProj[3][3] + viewProj[3][0];

		// Right Frustum Plane
		// Subtract first column of matrix from the fourth column
		//_14 - _11
		FrustumPlane[1].x = viewProj[0][3] - viewProj[0][0];
		//_24 - _21
		FrustumPlane[1].y = viewProj[1][3] - viewProj[1][0];
		//_34 - _31
		FrustumPlane[1].z = viewProj[2][3] - viewProj[2][0];
		//_44 - _41
		FrustumPlane[1].w = viewProj[3][3] - viewProj[3][0];

		// Top Frustum Plane
		// Subtract second column of matrix from the fourth column
		//_14 - _12
		FrustumPlane[2].x = viewProj[0][3] - viewProj[0][1];
		//_24 - _22
		FrustumPlane[2].y = viewProj[1][3] - viewProj[1][1];
		//_34 - _32
		FrustumPlane[2].z = viewProj[2][3] - viewProj[2][1];
		//_44 - _42
		FrustumPlane[2].w = viewProj[3][3] - viewProj[3][1];


		// Bottom Frustum Plane
		// Add second column of the matrix to the fourth column
		//_14 + _12
		FrustumPlane[3].x = viewProj[0][3] + viewProj[0][1];
		//_24 + _22
		FrustumPlane[3].y = viewProj[1][3] + viewProj[1][1];
		//_34 + _32
		FrustumPlane[3].z = viewProj[2][3] + viewProj[2][1];
		//_44 + _42
		FrustumPlane[3].w = viewProj[3][3] + viewProj[3][1];


		// Near Frustum Plane
		// We could add the third column to the fourth column to get the near plane,
		// but we don't have to do this because the third column IS the near plane
		//_13
		FrustumPlane[4].x = viewProj[0][2];
		//_23
		FrustumPlane[4].y = viewProj[1][2];
		//_33
		FrustumPlane[4].z = viewProj[2][2];
		//_43
		FrustumPlane[4].w = viewProj[3][2];

		// Far Frustum Plane
		// Subtract third column of matrix from the fourth column
		//_14 + _13
		FrustumPlane[3].x = viewProj[0][3] - viewProj[0][2];
		//_24 + _23
		FrustumPlane[3].y = viewProj[1][3] - viewProj[1][2];
		//_34 + _33
		FrustumPlane[3].z = viewProj[2][3] - viewProj[2][2];
		//_44 + _43
		FrustumPlane[3].w = viewProj[3][3] - viewProj[3][2];


		// Normalize plane normals (A, B and C (xyz))
		// Also take note that planes face inward
		/*for (int i = 0; i < 6; ++i)
		{
			float length = sqrt((FrustumPlane[i].x * FrustumPlane[i].x) + (FrustumPlane[i].y * FrustumPlane[i].y) + (FrustumPlane[i].z * FrustumPlane[i].z));
			FrustumPlane[i].x /= length;
			FrustumPlane[i].y /= length;
			FrustumPlane[i].z /= length;
			FrustumPlane[i].w /= length;
		}*/

		return FrustumPlane;
	}
}
