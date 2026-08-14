#include "Light.h"

namespace scraphat::render::vulkan
{
		Light::Light() :
			_position({ 0.0f, 0.0f, 0.0f }),
			_color({ 0.0f, 0.0f, 0.0f, 0.0f }),
			_projection(glm::mat4()),
			_view(glm::mat4()),
			_target(glm::vec3({ 0.0f,1.0f,0.0f })),
			_width(1),
			_height(1)
		{
			_updateMatrix = true;
			_target = glm::vec3({0.0f,1.0f,0.0f });
		}

		Light::Light(glm::vec3 position, glm::vec4 color, glm::vec4 specularColor) :
			_position(position), 
			_specularColor(specularColor),
			_color(color),
			_projection(glm::mat4()), 
			_view(glm::mat4()),
			_target(glm::vec3({ 0.0f,1.0f,0.0f })),
			_width(1),
			_height(1)
		{
			_updateMatrix = true;
		}

		void Light::setAxesHand(AXES_HAND hand)
		{
			_axesHand = hand;
		}

		size_t Light::getId()
		{
			return _id;
		}

		glm::vec3 Light::getPosition()
		{ 
			return _position; 
		}

		// Gets the color of the light
		glm::vec4 Light::getColor() 
		{ 
			return _color;
		}


		void Light::setShadowParams(float fov, float nearPlane, float farPlane)
		{
			if (_fov != fov || _nearPlane != nearPlane || _farPlane != farPlane)
			{
				_fov = fov;
				_nearPlane = nearPlane;
				_farPlane = farPlane;
				_updateMatrix = true;
			}
		}

		float Light::getFov()
		{
			return _fov;
		}

		// Sets the color of the light
		// float r, float g, float b: Color to set
		void Light::setColor(float r, float g, float b, float a)
		{
			_color = { r, g, b, a };
		}

		// float r, float g, float b: Color to set
		void Light::setSpecularColor(float r, float g, float b, float a)
		{
			_specularColor = { r,g,b,a };
		}

		void Light::setBias(float bias)
		{
			_bias = bias;
		}

		float Light::getBias()
		{
			return _bias;
		}

		void Light::setLightSize(float lightSize)
		{
			_lightSize = lightSize;
		}

		float Light::getLightSize()
		{
			return _lightSize;
		}

		void Light::setGenerateShadow(bool generate)
		{
			_generateShadow = generate;
		}

		bool Light::generatesShadow()
		{
			return _generateShadow;
		}

		// Gets the color of the light
		glm::vec4 Light::getSpecularColor()
		{
			return _specularColor;
		}

		void Light::setPosition(float x, float y, float z)
		{
			_position = { x, y, z };
			_updateMatrix = true;
		}

		void Light::setTarget(float x, float y, float z)
		{
			_target.x = x;
			_target.y = y;
			_target.z = z;
			_updateMatrix = true;
		}

		void Light::setTarget(glm::vec3 target)
		{
			_target = target;
			_updateMatrix = true;
		}

		glm::vec3 Light::getTarget()
		{
			return _target;
		}

		void Light::setScreen(int width, int height)
		{
			if (_width != width || _height != height)
			{
				_width = width;
				_height = height;
				_updateMatrix = true;
			}
		}
		
		void Light::generateVPMatrix(float nearPlane, float farPlane)
		{
			glm::vec3 up;

			// Setup the vector that points upwards.
			up.x = 0.0f;
			up.y = 1.0f;
			up.z = 0.0f;

			float fieldOfView, screenAspect;


			// Setup field of view and screen aspect for a square light source.
			fieldOfView = (float)glm::pi<float>()/3;
			screenAspect = (float)_width/(float)_height;

			generateVPMatrix(up, fieldOfView, nearPlane, farPlane, screenAspect);
		}

		void Light::generateVPMatrix(float fov, float nearPlane, float farPlane)
		{
			//auto hand = Application::Instance()->getAxesHand();
			glm::vec3 up;

			// Setup the vector that points upwards.
			up.x = 0.0f;
			up.y = 1.0f;
			up.z = 0.0f;

			float screenAspect;

			// Setup field of view and screen aspect for a square light source.
			screenAspect = (float)_width / (float)_height;

			generateVPMatrix(up, fov, nearPlane, farPlane, screenAspect);
		}

		void Light::generateVPMatrix()
		{
			//auto hand = Application::Instance()->getAxesHand();
			glm::vec3 up;

			// Setup the vector that points upwards.
			up.x = 0.0f;
			up.y = 1.0f;
			up.z = 0.0f;

			float screenAspect;

			// Setup field of view and screen aspect for a square light source.
			screenAspect = (float)_width / (float)_height;

			generateVPMatrix(up, _fov, _nearPlane, _farPlane, screenAspect);
		}

        glm::mat4x4 Light::getVPMatrix()
        {
            return getProjectionMatrix() * getViewMatrix();
        }

		void Light::generateVPMatrix(glm::vec3 up, float fov, float nearPlane, float farPlane, float screenAspect)
		{
            _view = glm::lookAt(_position, _target, up);
            _projection = glm::perspective(fov, screenAspect, nearPlane, farPlane);
            _projection[1][1] *= -1;


/*                if (_axesHand == AXES_HAND::RIGHT_HAND)
                {
                    _projection = glm::perspectiveFovRH(_fov, (float) width, (float) height, _nearPlane, _farPlane);
                    _view = glm::lookAtRH(_position, _target, up);
                }
                else
                {
                    _projection = glm::perspectiveFovLH(_fov, (float) width, (float) height, _nearPlane, _farPlane);
                    _view = glm::lookAtLH(_position, _target, up);
                }
*/
			_updateMatrix = false;
		}

		glm::mat4 Light::getViewMatrix()
		{
			if (_updateMatrix)
				generateVPMatrix();
			return _view;
		}

		glm::mat4 Light::getProjectionMatrix()
		{
			if (_updateMatrix)
				generateVPMatrix();
			return _projection;
		}
		
}
