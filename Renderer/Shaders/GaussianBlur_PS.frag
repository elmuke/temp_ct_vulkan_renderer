#version 450 core
#include "../Def/BufferSlots.h"
#include "includes/ShaderBuffer.h"
#include "includes/GaussBuffer.h"
#include "includes/ModelConstants.h"

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec2 inTexture;

layout (location = 0) out vec4 COLOR;

//textures
layout(set = TEMPORAL_SET_BINDING, binding = 0) uniform sampler albedoSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

void main()
{
    COLOR = vec4(0);
    int wIdx = 0;
    for (int i = 0; i < 64; i+=2)
    {
        if (i >= SHADER_B.A.x)
        break;
        COLOR += texture(sampler2D(textures[0],albedoSampler), inTexture + GAUSS_B.offsets[i].xy) * GAUSS_B.weight[wIdx].x;
        //OUT += albedoTexture.Sample(albedoSampler, inTexture + GAUSS_BUFFER.offsets[i].xy) * GAUSS_BUFFER.weight[wIdx].x;
        COLOR += texture(sampler2D(textures[0],albedoSampler), inTexture + GAUSS_B.offsets[i].zw) * GAUSS_B.weight[wIdx].y;
        //OUT += albedoTexture.Sample(albedoSampler, inTexture + GAUSS_BUFFER.offsets[i].zw) * GAUSS_BUFFER.weight[wIdx].y;
        COLOR += texture(sampler2D(textures[0],albedoSampler), inTexture + GAUSS_B.offsets[i+1].xy) * GAUSS_B.weight[wIdx].z;
//        OUT += albedoTexture.Sample(albedoSampler, inTexture + GAUSS_BUFFER.offsets[i+1].xy) * GAUSS_BUFFER.weight[wIdx].z;
        COLOR += texture(sampler2D(textures[0],albedoSampler), inTexture + GAUSS_B.offsets[i+1].zw) * GAUSS_B.weight[wIdx].w;
//        OUT += albedoTexture.Sample(albedoSampler, inTexture + GAUSS_BUFFER.offsets[i+1].zw) * GAUSS_BUFFER.weight[wIdx].w;
        wIdx++;
    }
}