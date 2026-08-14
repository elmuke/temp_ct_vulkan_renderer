#include "CameraUtils.h"
namespace scraphat::render::vulkan
{
		CameraUtils::CameraUtils()
		{
		}

		void CameraUtils::setCamera(shared_ptr<Camera> camera)
		{
			_camera = camera;
			_needRecalculate = true;
		}

		void CameraUtils::setAmountVP(int amountVP)
		{
			_amountVP = amountVP;
			_needRecalculate = true;
		}

		void CameraUtils::setBoundingBox(BoundingBox bbox)
		{
			_boudingBox = bbox;
			_needRecalculate = true;
		}

		void CameraUtils::setSearchParameter(int startWidth, int endWidth, int increment)
		{
			_startWidth = startWidth;
			_endWidth = endWidth;
			_increment = increment;
			_useDefinedSearchParams = true;
		}

		bool CameraUtils::fitInView(BoundingBox bb)
		{
			// Loop through each frustum plane (to know if the _image is inside the scene)
			
			//I will loop to first and second to know if the _image fits in the width..
			for (int planeID = 0; planeID < 2; ++planeID)
			{
				glm::vec3 planeNormal = {_frustumPlanes[planeID].x, _frustumPlanes[planeID].y, _frustumPlanes[planeID].z};
				float planeConstant = _frustumPlanes[planeID].w;

				// Check each axis (x,y,z) to get the AABB vertex furthest away from the direction the plane is facing (plane normal)
                glm::vec3 axisVert;

				// x-axis
				axisVert.x = bb.minX;
				axisVert.y = bb.minY;
				axisVert.z = bb.minZ; // min z plus tree positions z

				// Now we get the signed distance from the AABB vertex that's furthest down the frustum planes normal,
				// and if the signed distance is negative, then the entire bounding box is behind the frustum plane, which means
				// that it should be culled
                auto dotProd = glm::dot(planeNormal, axisVert);
				if (dotProd + planeConstant < 0.0f)
					return false;

				// x-axis
				axisVert.x = bb.maxX;
				axisVert.y = bb.maxY;
				axisVert.z = bb.maxZ; // min z plus tree positions z

                dotProd = glm::dot(planeNormal, axisVert);
				if (dotProd + planeConstant < 0.0f)
					return false;
			}
			return true;
		}

		void CameraUtils::calculate()
		{
			shared_ptr<Camera> tempCamera = make_shared<Camera>();

			//copy all the data from camera to tempCamera
			*tempCamera = *_camera;

			//searching for a width to fit the amount of images in ViewPorts..
			if (!_useDefinedSearchParams)
			{
				_startWidth = tempCamera->getViewportWidth() / 3;
				_endWidth = _startWidth * 4;
				_increment = 20;
			}

			int width;
			for (width = _startWidth; width < _endWidth; width+= _increment)
			{
				int newWidth = width / _amountVP;
				tempCamera->setViewportWidth(newWidth);

				//getting the frustum matrix
				_frustumPlanes = tempCamera->getFrustumPlanes();
				if (fitInView(_boudingBox))
					break;
			}
			_widthToFitAll = width;

		}
/*
		vector<D3D11_VIEWPORT> CameraUtils::getViewPorts()
		{
			if (_needRecalculate)
				calculate();

			shared_ptr<Camera> tempCamera = make_shared<Camera>();
			*tempCamera = *_camera;
			tempCamera->setViewportWidth(_widthToFitAll);

			_vp.resize(_amountVP);

			auto height = tempCamera->getViewportHeight();
			auto vpWidth = _widthToFitAll / _amountVP;
			auto prevX = 0;
			auto prevY = 0;

			for (int i = 0; i < _amountVP; i++)
			{
				_vp[i].TopLeftX = (float)prevX;
				_vp[i].TopLeftY = (float)prevY;
				_vp[i].Width = (float)vpWidth;
				_vp[i].Height = (float)height;
				_vp[i].MinDepth = 0.0f;
				_vp[i].MaxDepth = 1.0f;

				prevX += vpWidth;
			}
			_needRecalculate = false;

			return _vp;
		}
		*/
		int CameraUtils::getMinimunWidthToFitAllVP()
		{
			if (_needRecalculate)
				calculate();
			return _widthToFitAll;
		}

}