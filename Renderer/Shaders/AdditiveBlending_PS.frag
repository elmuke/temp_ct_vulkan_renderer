#version 450 core
#include "../Def/BufferSlots.h"


layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec2 inTexture;

layout (location = 0) out vec4 COLOR;

//textures
layout(set = TEMPORAL_SET_BINDING, binding = 0) uniform sampler albedoSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

// blur pixel shader
void main()
{
    // Accumulated color
    COLOR = vec4(0);

    vec4 a = texture(sampler2D(textures[0],albedoSampler), inTexture);
//    vec4 b = texture(sampler2D(textures[1],albedoSampler), inTexture);
//    float depth = texture(sampler2D(textures[2],albedoSampler), inTexture).r;
//    float meshDepth = texture(sampler2D(textures[1],albedoSampler), inTexture).r;

    COLOR = a;
    COLOR.a = 1;
}