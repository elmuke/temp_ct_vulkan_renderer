#version 450 core
#include "includes/ProjectionsBuffer.h"
#include "includes/ModelConstants.h"

//INPUT
layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec2 inTexture;


//OUTPUT
layout (location = 0) out vec2 outTexture;


//--------------------------------------------------------------------------------------
// Constant Buffer Variables
//--------------------------------------------------------------------------------------


void main()
{
    vec4 outPosition = vec4(inPosition,1.0f);
    outTexture = inTexture;
    gl_Position = outPosition;
}