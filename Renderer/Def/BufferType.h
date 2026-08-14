//
// Created by Enrique on 7/9/2021.
//

#ifndef VULKAN_RENDERER_BUFFERTYPE_H
#define VULKAN_RENDERER_BUFFERTYPE_H
#include <glm/glm.hpp>
#include <vulkan/vulkan.hpp>
#include <limits>
#include <Mesh/mesh_enums.h>
#include <Renderer/Core/Buffer.h>
#include <Def/BufferSlots.h>
#include <Def/BufferSlotInit.h>
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

using namespace std;

namespace scraphat::render::vulkan
{
/*************************CONSTANTS FOR THE ENTIRE RENDER***************************/
	/*
    Buffer for the camera
    Will store camera position,
	Right now will no vary in the entire render..
   */
	struct CameraBufferType
	{
		glm::vec3 cameraPosition = glm::vec3( (float)std::numeric_limits<float>::min(),
		                                      (float)std::numeric_limits<float>::min(),
		                                      (float)std::numeric_limits<float>::min());
		float padding;
	};

	struct ModelPushConstants
	{
    	//the world matrix for each model
        glm::mat4x4 world;

        int texturesIdx[PUSH_CONSTANTS_SIZE];

        float exposure;

		vk::PushConstantRange getPushRange()
		{
			vk::PushConstantRange range;

			//offset 0
			range.offset = 0;
			//size of a ModelPushConstants struct
			range.size = sizeof(ModelPushConstants);
			//for the shader
			range.stageFlags = vk::ShaderStageFlagBits::eFragment | vk::ShaderStageFlagBits::eVertex;

			return range;
		}

	};

	/*
	Buffer for the light parameters
	SPECULAR_COLOR -> specular color for each light
	LIGHT_POSITION -> light position for each light
	LIGHT_VP -> light World View Projection matrix (point of view of the light)
	LIGHT_COLOR -> light color for each light
	LIGHT_SIZE -> will be used the first field for the amount of lights
	SPECULAR_POWER -> specular power
	LIGHT_PARAMS -> will use
		**first field for bias
		**second field to know is light will generate shadow or not..
		**third field will be the size of the light
	*/
	struct SingleLightBufferType
	{
		glm::vec4 SPECULAR_COLOR;
		glm::vec4 LIGHT_POSITION;
		//remember this will be the trasposed matrix(PV)
		glm::mat4 LIGHT_VP;
		glm::vec4 LIGHT_COLOR;
		glm::vec4 LIGHT_PARAMS;

	};

	struct LightBufferType
	{
		SingleLightBufferType Light[MAX_LIGHT_NUMBER];
//
//		//we will use the first field to store the amount of lights
		float LIGHT_SIZE = 0;
		float SPECULAR_POWER = 0;
		float A = 0;
		float B = 0;
	};

	/*
     * this buffer will not vary in the entire render
     * */
    struct RenderParamsBufferType
    {
        float a = std::numeric_limits<float>::min();
        float b = std::numeric_limits<float>::min();
        float exposure = std::numeric_limits<float>::min();
        float ambientIntensity = std::numeric_limits<float>::min();

        friend int operator!=(const RenderParamsBufferType &left, const RenderParamsBufferType &right)
        {
            return (left.a != right.a || left.b != right.b || left.ambientIntensity != right.ambientIntensity ||
                    left.exposure != right.exposure);
        }

        friend int operator==(const RenderParamsBufferType &left, const RenderParamsBufferType &right)
        {
            return !(left != right);
        }
    };


/*************************END CONSTANTS FOR THE ENTIRE RENDER***************************/

/*************************START BUFFER WILL BE UPDATED IN EACH FRAME***************************/

/*
Buffer for double sided
//now is used only in Vertex shader
*/
    struct DoubleSidedBufferType
    {
        glm::vec4 normal;
    };

    /*
    Buffer for the projections
    wvp -> World*View*Projection matrix
    world -> world matrix
    */
    struct ProjectionsBufferType
    {
        glm::mat4 vp = glm::mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    };

    struct ShaderBufferType
    {
        glm::vec4 A;
        //for SSAO will be used for the size of the kernel
        /*float a = std::numeric_limits<float>::min();
         * //for PCF will be the sampler size(a*2+1) and for POISSON will be the area to search

        //for SSAO will be used for radius
        float b = std::numeric_limits<float>::min();
        float c = std::numeric_limits<float>::min();
        float d = std::numeric_limits<float>::min(); */

        //for ssao to the AO value to rearrange based on colors..
        glm::vec4 B = glm::vec4(0, 0, 0, 0);

        friend int operator==(const ShaderBufferType &left, const ShaderBufferType &right)
        {
            return !(left != right);
        }

        friend int operator!=(const ShaderBufferType &left, const ShaderBufferType &right)
        {
            return (left.A.x != right.A.x || left.A.y != right.A.y || left.A.z != right.A.z || left.A.w != right.A.w ||
                    left.B.x != right.B.x || left.B.y != right.B.y || left.B.z != right.B.z || left.B.w != right.B.w);
        }
    };

//offsets is MAX/2
//Weight is MAX/4
#define MAX_GAUSSIAN_SIZE 128
    struct GaussianBufferType
    {
        glm::vec4 offsets[MAX_GAUSSIAN_SIZE / 2];
        glm::vec4 weight[MAX_GAUSSIAN_SIZE / 4];
    };

/*
Resolution buffer
Will store the resolution of the onscreen buffer and the resolution of the shadow map buffer
	//x -> width
	//y -> height
	//z -> 1/width ->width texel size
	//w -> 1/height -> height texel size
	glm::vec4 currentResolution;

	//x -> width
	//y -> height
	//z -> 1/width ->width texel size
	//w -> 1/height -> height texel size
	glm::vec4 shadowMapResolution;
*/
    struct ResolutionBufferType
    {
        ResolutionBufferType()
        {
            currentResolution = glm::vec4(0, 0, 0, 0);
            shadowMapResolution = glm::vec4(0, 0, 0, 0);
        };

        //current
        ResolutionBufferType(float width, float height)
        {
            currentResolution = glm::vec4(width, height, 1.0f / width, 1.0f / height);
        }

        ResolutionBufferType(float cWidth, float cHeight, float smWidth, float smHeight)
        {
            currentResolution = glm::vec4(cWidth, cHeight, 1.0f / cWidth, 1.0f / cHeight);
            shadowMapResolution = glm::vec4(smWidth, smHeight, 1.0f / smWidth, 1.0f / smHeight);
        }

        void setup(float cWidth, float cHeight, float smWidth, float smHeight)
        {
            currentResolution = glm::vec4(cWidth, cHeight, 1.0f / cWidth, 1.0f / cHeight);
            shadowMapResolution = glm::vec4(smWidth, smHeight, 1.0f / smWidth, 1.0f / smHeight);
        }

        //x -> width
        //y -> height
        //z -> 1/width ->width texel size
        //w -> 1/height -> height texel size
        glm::vec4 currentResolution = glm::vec4(std::numeric_limits<float>::min(), std::numeric_limits<float>::min(), std::numeric_limits<float>::min(), std::numeric_limits<float>::min());

        glm::vec4 shadowMapResolution = glm::vec4(std::numeric_limits<float>::min(), std::numeric_limits<float>::min(), std::numeric_limits<float>::min(), std::numeric_limits<float>::min());

        friend int operator!=(const ResolutionBufferType &left, const ResolutionBufferType &right)
        {
            return (left.currentResolution.x != right.currentResolution.x ||
                    left.currentResolution.y != right.currentResolution.y ||
                    left.currentResolution.z != right.currentResolution.z ||
                    left.currentResolution.w != right.currentResolution.w ||
                    left.shadowMapResolution.x != right.shadowMapResolution.x ||
                    left.shadowMapResolution.y != right.shadowMapResolution.y ||
                    left.shadowMapResolution.z != right.shadowMapResolution.z ||
                    left.shadowMapResolution.w != right.shadowMapResolution.w);
        }

        friend int operator==(const ResolutionBufferType &left, const ResolutionBufferType &right)
        {
            return !(left != right);
        }

    };



#define MAX_KERNEL_SIZE 512
    struct PoissonBufferType
    {
        glm::vec4 kernel[MAX_KERNEL_SIZE];
    };

//to all model parameters which need to be updated on each draw
//now: A -> SSAO color replacement
    struct ModelBufferType
    {
        glm::vec4 A;
    };

    /*
    Auxiliar struct to automatically get a projection buffer without need to manually
    made a multiplication for wvp matrix
    */
    struct Projections
    {
    private:
        shared_ptr <ProjectionsBufferType> _buffer = nullptr;

    public:
//        glm::mat4 world = glm::mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        glm::mat4 view = glm::mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        glm::mat4 projection = glm::mat4(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

        shared_ptr <ProjectionsBufferType> getBuffer()
        {
            if (_buffer == nullptr)
                _buffer = make_shared<ProjectionsBufferType>();

//            _buffer->world = world;
            _buffer->vp = projection * view;

            return _buffer;
        }

    };

	struct GlobalBufferOffsets
	{
		unsigned int sizeofs[GLOBAL_BUFFER_SIZE] =
				{
					sizeof(CameraBufferType),
					sizeof(LightBufferType),
					sizeof(RenderParamsBufferType)
				};
	};

	struct FrameBufferOffsets
	{
		unsigned int sizeofs[FB_BUFFER_SIZE] =
				{
					sizeof(ProjectionsBufferType),
					sizeof(ShaderBufferType),
					sizeof(DoubleSidedBufferType),
					sizeof(ResolutionBufferType),
					sizeof(PoissonBufferType),
					sizeof(GaussianBufferType),
					sizeof(ModelBufferType)
				};
	};
/*
	//buffers constant for all the render...
	struct GlobalBuffer
	{
        GlobalBuffer(shared_ptr<Globals> globals):
                _cameraBuffer(globals,BufferSlotInit::AmountToReserve.globalBufferConfig[GLOBAL_CAMERA_BUFFER]),
                _lightBuffer(globals,BufferSlotInit::AmountToReserve.globalBufferConfig[GLOBAL_LIGHT_BUFFER]),
                _renderParams(globals,BufferSlotInit::AmountToReserve.globalBufferConfig[GLOBAL_RENDER_PARAMS_BUFFER])
        {

        }

		Buffer<CameraBufferType> _cameraBuffer;
		Buffer<LightBufferType> _lightBuffer;
        Buffer<RenderParamsBufferType> _renderParams;

        void* getBuffer(int global_idx)
        {
            switch (global_idx)
            {
                case GLOBAL_CAMERA_BUFFER: return _cameraBuffer.get();
                case GLOBAL_LIGHT_BUFFER: return _lightBuffer.get();
                case GLOBAL_RENDER_PARAMS_BUFFER: return _renderParams.get();
                default:
                    return NULL;
            }
        }

        shared_ptr<BufferManager> getBufferManager(int global_idx)
        {
            switch (global_idx)
            {
                case GLOBAL_CAMERA_BUFFER: return _cameraBuffer.getBufferManager();
                case GLOBAL_LIGHT_BUFFER: return _lightBuffer.getBufferManager();
                case GLOBAL_RENDER_PARAMS_BUFFER: return _renderParams.getBufferManager();
                default:
                    return NULL;

            }
        }
	};

	//buffers per frame (will change)
	struct FrameBuffer
	{

	    FrameBuffer(shared_ptr<Globals> globals):
                _projectionsBuffer(globals, BufferSlotInit::AmountToReserve.frameBufferConfig[FB_PROJECTIONS_BUFFER]),
                _shaderBuffer(globals,BufferSlotInit::AmountToReserve.frameBufferConfig[FB_SHADER_BUFFER]),
                _doubleSided(globals,BufferSlotInit::AmountToReserve.frameBufferConfig[FB_DOUBLESIDED_BUFFER]),
                _gaussianBuffer(globals,BufferSlotInit::AmountToReserve.frameBufferConfig[FB_GAUSSIAN_DISTRIBUTION_BUFFER]),
                _resolutionBuffer(globals,BufferSlotInit::AmountToReserve.frameBufferConfig[FB_RESOLUTION_BUFFER]),
                _poissonBuffer(globals,BufferSlotInit::AmountToReserve.frameBufferConfig[FB_POISSON_KERNEL_BUFFER]),
                _modelBuffer(globals,BufferSlotInit::AmountToReserve.frameBufferConfig[FB_MODEL_BUFFER])
        {

        }

        Buffer<ProjectionsBufferType> _projectionsBuffer;
        Buffer<ShaderBufferType> _shaderBuffer;
        Buffer<DoubleSidedBufferType> _doubleSided;
        Buffer<GaussianBufferType> _gaussianBuffer;
        Buffer<ResolutionBufferType> _resolutionBuffer;
        Buffer<PoissonBufferType> _poissonBuffer;
        Buffer<ModelBufferType> _modelBuffer;

        void* getBuffer(int fb_idx)
        {
            switch (fb_idx)
            {
                case FB_PROJECTIONS_BUFFER: return _projectionsBuffer.get();
                case FB_SHADER_BUFFER: return _shaderBuffer.get();
                case FB_DOUBLESIDED_BUFFER: return _doubleSided.get();
                case FB_RESOLUTION_BUFFER: return _resolutionBuffer.get();
                case FB_POISSON_KERNEL_BUFFER: return _poissonBuffer.get();
                case FB_GAUSSIAN_DISTRIBUTION_BUFFER: return _gaussianBuffer.get();
                case FB_MODEL_BUFFER: return _modelBuffer.get();
                default:
                    return NULL;
            }
        }

        shared_ptr<BufferManager> getBufferManager(int fb_idx)
        {
            switch (fb_idx)
            {
                case FB_PROJECTIONS_BUFFER: return _projectionsBuffer.getBufferManager();
                case FB_SHADER_BUFFER: return _shaderBuffer.getBufferManager();
                case FB_DOUBLESIDED_BUFFER: return _doubleSided.getBufferManager();
                case FB_RESOLUTION_BUFFER: return _resolutionBuffer.getBufferManager();
                case FB_POISSON_KERNEL_BUFFER: return _poissonBuffer.getBufferManager();
                case FB_GAUSSIAN_DISTRIBUTION_BUFFER: return _gaussianBuffer.getBufferManager();
                case FB_MODEL_BUFFER: return _modelBuffer.getBufferManager();
                default:
                    return NULL;
            }
        }
	};
*/

}

#endif //VULKAN_RENDERER_BUFFERTYPE_H
