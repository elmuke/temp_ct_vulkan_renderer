#version 450 core
#extension GL_ARB_separate_shader_objects : enable
#include "../Def/BufferSlots.h"

//textures
layout(set = TEMPORAL_SET_BINDING, binding = 0) uniform sampler albedoSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

layout (location = 0) in vec2 inTexture;

//output write
layout (location = 0) out vec4 OUT_COLOR;

void main()
{
    //    vec3 envColor = texture(cubeMap, inTexture).rgb;
    //    envColor = envColor / (envColor + vec3(1.0));
    //    envColor = pow(envColor, vec3(1.0/2.2));

    //    OUT_COLOR = vec4(envColor, 1.0);
    vec4 a = texture(sampler2D(textures[0],albedoSampler), inTexture);
    OUT_COLOR = a;
    OUT_COLOR.a = 1;
}
