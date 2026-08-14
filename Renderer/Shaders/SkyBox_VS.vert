#version 450 core
#include "../Def/BufferSlots.h"
#include "includes/ProjectionsBuffer.h"

layout (location = 0) in vec3 inPosition;

layout (location = 0) out vec3 outTexture;

void main()
{
    outTexture = inPosition.xyz;

    // remove translation from the view matrix
    vec4 pos = mat4(mat3(PROJECTIONS_B.VP)) * vec4(inPosition,1.0f);
    gl_Position = pos.xyww;
}