#version 450 core
#include "includes/ProjectionsBuffer.h"
#include "includes/ModelConstants.h"

layout (location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec2 inTexture;
layout (location = 3) in vec4 inTangent;
layout (location = 4) in vec4 inColor;

layout (location = 0) out vec4 outPosition;
layout (location = 1) out vec2 outTexture;

void main()
{
    outPosition = vec4(inPosition,1.0f);
    outPosition = PROJECTIONS_B.VP * MODEL_CONSTANTS.World * outPosition;

    //transformations
    outTexture = outPosition.xy / outPosition.w;
    outTexture = outTexture * 0.5f + 0.5f;

    gl_Position = outPosition;
}