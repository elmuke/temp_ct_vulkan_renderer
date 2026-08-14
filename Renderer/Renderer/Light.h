#pragma once

#include <memory>
#include <vector>
#include <Def/AXES_HAND.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <memory>

using namespace std;
namespace scraphat::render::vulkan
{

    /**
     * The light class is a virtual representation of a light in the real world
     */
    class Light
    {
    private:
        // Light pos
        glm::vec3 _position = {0.0f, 0.0f , 0.0f};

        // Light Color
        glm::vec4 _color = {1.0f, 1.0f, 1.0f, 1.0f};

        glm::vec4 _specularColor;

        glm::vec3 _target;

        glm::mat4 _projection = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
        glm::mat4 _view = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

        bool _updateMatrix = true;

        float _bias = 0.0005f;

        bool _generateShadow = true;

        float _lightSize = 5.5f;

        float _nearPlane = 0.1f, _farPlane = 10.0f, _fov = glm::pi<float>()/3;

        long long unsigned int _id;

        int _width, _height;

        AXES_HAND _axesHand = AXES_HAND::RIGHT_HAND;

    public:
        //typedef stuff
        typedef shared_ptr<Light> SPtr;
        typedef std::shared_ptr<vector<SPtr>> SVectorPtr;

        Light();

        Light(glm::vec3 position, glm::vec4 color, glm::vec4 _specularColor = {1,1,1,1});

        void setAxesHand(AXES_HAND hand);

        size_t getId();

        glm::mat4x4 getVPMatrix();

        // Sets the direction of the light
        void setPosition(float x, float y, float z);

        // Gets the direction of the light
        glm::vec3 getPosition();

        // Gets the color of the light
        glm::vec4 getColor();

        void setShadowParams(float fov, float nearPlane, float farPlane);

        float getFov();

        // Sets the color of the light
        // float r, float g, float b: Color to set
        void setColor(float r, float g, float b, float a = 1);

        // float r, float g, float b: specular color generated for the light
        void setSpecularColor(float r, float g, float b, float a = 1);

        //set the bias of the light
        void setBias(float bias);

        //get the bias
        float getBias();

        void setLightSize(float lightSize);

        float getLightSize();

        //to setup if the light will generate the shadow or not
        void setGenerateShadow(bool generate);

        //to know if need to generates shadow
        bool generatesShadow();

        // Gets the color of the light
        glm::vec4 getSpecularColor();

        //generate the View - Projection Matrix
        void generateVPMatrix(float screenDepth, float screenNear);

        //generate the View - Projection Matrix
        void generateVPMatrix(float fov, float screenDepth, float screenNear);

        //generate the View - Projection Matrix
        void generateVPMatrix(glm::vec3 up, float fov, float screenDepth, float screenNear, float screenAspect);

        void generateVPMatrix();

        //return the View Matrix
        glm::mat4 getViewMatrix();

        //return the Projection Matrix
        glm::mat4 getProjectionMatrix();

        void setTarget(float x, float y, float z);
        void setTarget(glm::vec3 target);
        glm::vec3 getTarget();

        void setScreen(int width, int height);
    };

}
