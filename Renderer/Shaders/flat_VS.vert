#version 450 core
//#extension GL_ARB_separate_shader_objects : enable
//
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexture;
layout (location = 3) in vec4 inTangent;



layout (location = 0) out vec4 outPosition;
layout (location = 1) out vec3 outNormal;
layout (location = 2) out vec3 outTangent;
layout (location = 3) out vec3 outBinormal;
layout (location = 4) out vec2 outTexture;
layout (location = 5) out vec3 outViewDirection;


//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------

//camera buffer to get the camera position etc..
layout(set = 0, binding = 0) uniform CameraBuffer
{
	vec3 POSITION;
	float PADDING;
} CAMERA;


layout(set = 1, binding = 0) uniform ProjectionsBuffer
{
    // View Matrix
    mat4 VP;
} PROJECTIONS;

layout(set = 1, binding = 2) uniform DoubleSidedBuffer
{
	vec4 normal;
} DOUBLE_SIDED;

layout(push_constant) uniform PER_OBJECT
{
	mat4x4 World;

	int Albedo;
	int Nmap;
	int Metalness;
	int Roughness;
	int Mixing;
	int Solid;
	int Ao;
} modelConstants;

void main()
{
	outPosition = vec4(inPosition,1.0f);
	outPosition = PROJECTIONS.VP  * modelConstants.World * outPosition;

	//for double sided
	outNormal = inNormal * DOUBLE_SIDED.normal.x;
	outNormal = normalize(vec4(outNormal, 0) * modelConstants.World).xyz;

	//flip texture coordinates could be the same as -x in calctangents..
	outTexture = inTexture;

	vec3 worldPosition = (outPosition * modelConstants.World).xyz;
	outViewDirection = normalize(CAMERA.POSITION - worldPosition);

	//add the tangent and binormal
	outTangent = normalize(inTangent * modelConstants.World).xyz;
	outBinormal = cross(outNormal, outTangent) * inTangent.w;

	gl_Position = outPosition;
}