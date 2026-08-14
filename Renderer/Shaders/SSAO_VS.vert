#version 450 core
#include "includes/ModelConstants.h"
#include "includes/ProjectionsBuffer.h"
#include "includes/CameraBuffer.h"

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexture;
layout (location = 3) in vec4 inTangent;
layout (location = 4) in vec4 inColor;

layout (location = 0) out vec4 outPosition;
layout (location = 1) out vec3 outNormal;
layout (location = 2) out vec3 outViewDirection;
layout (location = 3) out vec4 outWorldPosition;

//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------

void main()
{
    outPosition = MODEL_CONSTANTS.World * vec4(inPosition,1.0);
    outWorldPosition = outPosition;

    //camera view direction
    outViewDirection = normalize(CAMERA_B.POSITION.xyz - outPosition.xyz);
    outPosition = PROJECTIONS_B.VP * MODEL_CONSTANTS.World * vec4(inPosition,1.0);
    outNormal = (MODEL_CONSTANTS.World * vec4(inNormal,0)).xyz;

    gl_Position = outPosition;
}
