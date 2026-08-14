#version 450 core
#include "includes/ProjectionsBuffer.h"
#include "includes/ModelConstants.h"

layout (location = 0) in vec3 inPosition;

layout (location = 0) out vec4 outPosition;
layout (location = 1) out vec4 outPrevPosition;
layout (location = 2) out vec3 outWorldPosition;
layout (location = 3) out vec3 outViewDirection;
layout (location = 4) out mat4 outWVP;

void main()
{
    outPosition = vec4(inPosition,1.0f);
    outPrevPosition = vec4(inPosition,1.0f);
    outWVP = PROJECTIONS_B.VP * MODEL_CONSTANTS.World;
    outPosition = outWVP * outPosition;
    outWorldPosition = normalize(outPosition).xyz;

    gl_Position = outPosition;
}