#version 450 core
#include "includes/CameraBuffer.h"
#include "includes/ProjectionsBuffer.h"
#include "includes/DoubleSidedBuffer.h"
#include "includes/ModelConstants.h"

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexture;
layout (location = 3) in vec4 inTangent;
layout (location = 4) in vec4 color;


layout (location = 0) out vec4 outPosition;
layout (location = 1) out vec4 outPrevPosition;
layout (location = 2) out vec3 outNormal;
layout (location = 3) out vec3 outTangent;
layout (location = 4) out vec3 outBinormal;
layout (location = 5) out vec2 outTexture;
layout (location = 6) out vec3 outViewDirection;
layout (location = 7) out vec3 outWorldPosition;
layout (location = 8) out mat4 outWVP;


void main()
{
	outPosition = vec4(inPosition,1.0f);
	outPrevPosition = vec4(inPosition,1.0f);
	outWVP = PROJECTIONS_B.VP * MODEL_CONSTANTS.World;
	outPosition = outWVP * outPosition;

	//for double sided
	outNormal = inNormal * DOUBLE_SIDED_B.normal.x;
	outNormal = (MODEL_CONSTANTS.World * vec4(outNormal, 0)).xyz;

	//flip texture coordinates could be the same as -x in calctangents..
	outTexture = inTexture;

	outWorldPosition = normalize(outPosition).xyz;
	outViewDirection = normalize(CAMERA_B.POSITION - outWorldPosition);

	//add the tangent and binormal
	outTangent = normalize(MODEL_CONSTANTS.World * inTangent).xyz;
	outBinormal = cross(outTangent, outNormal) * inTangent.w;

	gl_Position = outPosition;
}