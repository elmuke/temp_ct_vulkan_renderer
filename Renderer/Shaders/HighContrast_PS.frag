#version 450 core
#include "../Def/BufferSlots.h"

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec2 inTexture;

layout (location = 0) out vec4 COLOR;

layout(set = FB_BINDING, binding = FB_SHADER_BUFFER) uniform SHADER_BUFFER
{
    float factor; //contrast factor
    float b; //
    float c;
    float d;

    vec4 B;
} SHADER_B;

//textures
layout(set = TEMPORAL_SET_BINDING, binding = 0) uniform sampler albedoSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

// blur pixel shader
void main()
{
    vec3 rgb = texture(sampler2D(textures[0],albedoSampler), inTexture).rgb;
    COLOR = vec4(SHADER_B.factor*rgb-((SHADER_B.factor-1)/2),1);
}
