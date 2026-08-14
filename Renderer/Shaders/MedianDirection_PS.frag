#version 450 core

#define MAX_KERNEL_SIZE 50
#include "../Def/BufferSlots.h"
#include "includes/ResolutionBuffer.h"
#include "includes/ModelConstants.h"

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec2 inTexture;

layout (location = 0) out vec4 COLOR;


layout(set = FB_BINDING, binding = FB_SHADER_BUFFER) uniform SHADER_BUFFER
{
    //A.x -> kernel size
    //A.y -> 0 to horizontal, 1 to vertical
    float KernelSize;
    float Direction;
    float z;
    float w;

    vec4 B;
} SHADER_B;


//textures
layout(set = TEMPORAL_SET_BINDING, binding = 0) uniform sampler albedoSampler;
//position 0 will be albedo
//position 1 will be depth map(based on camera)
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

void insertSort(int length, inout float sorted[MAX_KERNEL_SIZE])
{
    int i, j;
    float value;
    for (i = 1; i < length; i++)
    {
        value = sorted[i];
        for (j = i - 1; j >= 0 && sorted[j] > value; j--)
        sorted[j + 1] = sorted[j];
        sorted[j + 1] = value;
    }
}

void main()
{
    float r[MAX_KERNEL_SIZE];
    float g[MAX_KERNEL_SIZE];
    float b[MAX_KERNEL_SIZE];

    vec2 smTexelSize = vec2(RESOLUTION_B.ShadowMap.z, RESOLUTION_B.ShadowMap.w);
    vec2 currentResolution = vec2(RESOLUTION_B.Current.z, RESOLUTION_B.Current.w);
    vec4 rgb = vec4(0.0f);
    vec4 depth = vec4(0.0f);
    int length = 0;

    int KernelSize = int(SHADER_B.KernelSize);
    if (SHADER_B.Direction == 0) //horizontal
    {
        for (int x = -KernelSize; x < KernelSize; ++x)
        {
            vec2 offsetSM = vec2(x * smTexelSize.x, 0);
            vec2 offset = vec2(x * currentResolution.x, 0);
            depth = texture(sampler2D(textures[1],albedoSampler), inTexture + offsetSM);
            if (depth.x != 1.0f)
            {
                rgb = texture(sampler2D(textures[0],albedoSampler), inTexture + offset);
                r[length] = rgb.r;
                g[length] = rgb.g;
                b[length] = rgb.b;
                length++;
            }
        }
    }
    else
    {
        for (int y = -KernelSize; y < KernelSize; ++y)
        {
            vec2 offsetSM = vec2(0, y * smTexelSize.y);
            vec2 offset = vec2(0, y * currentResolution.y);
            depth = texture(sampler2D(textures[1],albedoSampler), inTexture + offsetSM);
            if (depth.x != 1.0f)
            {
                rgb = texture(sampler2D(textures[0],albedoSampler), inTexture + offset);
                r[length] = rgb.r;
                g[length] = rgb.g;
                b[length] = rgb.b;
                length++;
            }
        }
    }

    if (length == 0)
        COLOR = vec4(0, 0, 0, 1.0f);
    else
    {
        insertSort(length, r);
        insertSort(length, g);
        insertSort(length, b);

        uint idx = length / 2;
        COLOR = vec4(r[idx], g[idx], b[idx], 1.0f);
    }
}
