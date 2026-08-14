#pragma once
#include <Model/IModel.h>
#include <Renderer/Camera.h>


namespace scraphat::render::vulkan
{
		/*
		class to find the correct width of the images to fit on the screen with 
		_amountVP viewports all same size
		*/
		class CameraUtils
		{
		private:
			shared_ptr<Camera> _camera;
			int _amountVP;
			IModel::SVectorPtr _models;
			//vector<D3D11_VIEWPORT> _vp;
			std::vector<glm::vec4> _frustumPlanes;
			int _widthToFitAll = 0;

			int _startWidth, _endWidth, _increment;
			bool _useDefinedSearchParams = false;

			bool _needRecalculate = false;
			BoundingBox _boudingBox;

			/*to know if the bounding box of the _image fits _amountVP on the screen dimensions*/
			bool fitInView(BoundingBox bb);

			void calculate();
		public:
			CameraUtils();
			void setCamera(shared_ptr<Camera> camera);
			void setAmountVP(int amountVP);
			void setBoundingBox(BoundingBox bbox);
			void setSearchParameter(int startWidth, int endWidth, int increment);

			//vector<D3D11_VIEWPORT> getViewPorts();
			int getMinimunWidthToFitAllVP();
		};



}