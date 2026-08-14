#version 450 core
#include "../Def/BufferSlots.h"

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec2 inTexture;

// Accumulated color
layout (location = 0) out vec4 COLOR;


layout(set = FB_BINDING, binding = FB_SHADER_BUFFER) uniform SHADER_BUFFER
{
//A.x -> contrast factor
    float factor;
    float a;
    float a1;
    float a2;

    vec4 B;
} SHADER_B;

//textures
layout(set = TEMPORAL_SET_BINDING, binding = 0) uniform sampler albedoSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];


void main()
{
    vec4 a = texture(sampler2D(textures[0],albedoSampler), inTexture);
    vec4 b = texture(sampler2D(textures[1],albedoSampler), inTexture);

    if (a.r < 0.5f && a.g < 0.5 && a.b < 0.5)
        COLOR = 2 * a * b;
    else
        COLOR = 1 - 2*(1 - a)*(1 - b);

    COLOR = COLOR * SHADER_B.factor + b * (1 - SHADER_B.factor);

    COLOR.a = 1;
}
