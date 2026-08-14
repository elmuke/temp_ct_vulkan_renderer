#version 450 core
#include "../Def/BufferSlots.h"
#include "includes/ResolutionBuffer.h"

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec2 inTexture;

layout (location = 0) out vec4 COLOR;

//textures
layout(set = TEMPORAL_SET_BINDING, binding = 0) uniform sampler albedoSampler;
//position 0 will be albedo
//position 1 will be depth map(based on camera)
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

layout(set = FB_BINDING, binding = FB_SHADER_BUFFER) uniform SHADER_BUFFER
{
    float KernelSize; //kernel Size
    float Ks; //specular refletivity constant
    float Kd; //diffuse constant
    float A; //shininess (specular lights size)
} SHADER_B;

// blur pixel shader
void main()
{
    vec2 texelSize = vec2(RESOLUTION_B.Current.z, RESOLUTION_B.Current.w);
    vec2 smTexelSize = vec2(RESOLUTION_B.ShadowMap.z, RESOLUTION_B.ShadowMap.w);

    vec4 result = vec4(0,0,0,0);
    float amount = 0;
    float depth;
    int KernelSize = int(SHADER_B.KernelSize);

    //float currentDepth = aoTexture.Sample(albedoSampler, input.Texture).x;
    for (int x = -KernelSize; x < KernelSize; ++x)
    {
        for (int y = -KernelSize; y < KernelSize; ++y)
        {
            vec2 offset = inTexture + vec2(x,y) * texelSize;
            vec2 offsetSM = inTexture + vec2(x,y) * smTexelSize;

            depth = texture(sampler2D(textures[1],albedoSampler), offsetSM).x;
            if (depth != 1.0f)
            {
                vec4 rgb = texture(sampler2D(textures[0],albedoSampler), offset);
                result += rgb;
                ++amount;
            }
        }
    }
    COLOR = result / amount;
    COLOR.a = 1.0f;
}
