#version 450 core
#include "includes/ProjectionsBuffer.h"
#include "includes/ModelConstants.h"

//INPUT
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexture;
layout (location = 3) in vec4 inTangent;
layout (location = 4) in vec4 color;

//OUTPUT
layout (location = 0) out vec4 outPosition;


//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------


void main()
{
    outPosition = vec4(inPosition,1.0f);
    outPosition = PROJECTIONS_B.VP  * MODEL_CONSTANTS.World * outPosition;
    gl_Position = outPosition;
}