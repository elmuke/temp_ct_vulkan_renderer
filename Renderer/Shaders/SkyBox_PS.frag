#version 450 core
#extension GL_ARB_separate_shader_objects : enable
#include "../Def/BufferSlots.h"

//textures
layout(set = CUBEBOX_SET_BINDING, binding = CUBEBOX_SET_TEXTURE_SAMPLER_SLOT) uniform samplerCube cubeMap;

layout (location = 0) in vec3 inTexture;

//output write
layout (location = 0) out vec4 OUT_COLOR;

void main()
{
//    vec3 envColor = texture(cubeMap, inTexture).rgb;
//    envColor = envColor / (envColor + vec3(1.0));
//    envColor = pow(envColor, vec3(1.0/2.2));

//    OUT_COLOR = vec4(envColor, 1.0);
    OUT_COLOR = texture(cubeMap, inTexture);
}
