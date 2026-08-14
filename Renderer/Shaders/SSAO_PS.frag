#version 450 core
#include "../Def/BufferSlots.h"
#include "includes/ProjectionsBuffer.h"
#include "includes/ResolutionBuffer.h"
#include "includes/ModelConstants.h"
#include "includes/SSAOKernelBuffer.h"
#include "includes/ModelBuffer.h"

layout(set = FB_BINDING, binding = FB_SHADER_BUFFER) uniform ShaderBuffer
{
    float KernelSize;
    float Radius;
    float RandomMapSize;
    float RenderType;
} SHADER_BUFFER;

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec3 inNormal;
layout (location = 2) in vec3 inViewDirection;
layout (location = 3) in vec4 inWorldPosition;

//output write
layout (location = 0) out vec4 OUT_COLOR;

layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_SAMPLER0_SLOT) uniform sampler smSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_SAMPLER1_SLOT) uniform sampler aoSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D textures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

//textures
layout(set = TEXTURE_LIBRARY_BUFFER_BINDING, binding = 0) uniform sampler albedoSampler;
layout(set = TEXTURE_LIBRARY_BUFFER_BINDING, binding = TEXTURE_LIBRARY_ARRAY_SLOT) uniform texture2D library[TEXTURE_LIBRARY_SIZE];


float calcOcclusionSphereKernel()
{
    float occlusion = 0;
    vec2 uv;
    int size = int(SHADER_BUFFER.KernelSize);

    for (int i = 0; i < size; i++)
    {
        vec2 sampText;
        vec2 offset;

        vec4 newPoint = vec4(SSAO_KERNEL_B.POSITION[i].xyz, 0) * SHADER_BUFFER.Radius  + inWorldPosition;
        newPoint.w = 1;
        newPoint = newPoint * PROJECTIONS_B.VP;
        newPoint = newPoint / newPoint.w;

        uv.x = newPoint.x * 0.5f + 0.5f;
        uv.y = -newPoint.y * 0.5f + 0.5f;

        //position will be z,y,x
        float sampDepth = texture(sampler2D(textures[TEMPORAL_SET_SSAO_SM], smSampler), uv).r;
        //        float sampDepth = shadowMapTexture.Sample(shadowMapSampler, uv).r;
        occlusion += (sampDepth < newPoint.z ? 1 : 0);
    }
    //to brighter the darker colors
    return (1 - occlusion / (size));
}

float calcOcclusionHemisphereKernel()
{
    float occlusion = 0;
    vec2 uv;

    //it is in model space
    float nDotC = dot(inNormal, inViewDirection);

    vec3 currentNormal = inNormal;
    if (nDotC < 0)
    currentNormal = -1 * currentNormal;

    //uv coordinates of the point
    vec4 inputPos = inPosition / inPosition.w;
    uv = inputPos.xy * 0.5f + 0.5f;
    //vec2 randomMap = textureSize(textures[AUX_TEXTURE_SET_SSAO_NOISE_MAP_SLOT]);

    vec2 noiseScale = vec2( RESOLUTION_B.Current.x / SHADER_BUFFER.RandomMapSize,
    RESOLUTION_B.Current.y / SHADER_BUFFER.RandomMapSize);

    vec3 rvec = texture(sampler2D(textures[TEMPORAL_SET_SSAO_NORMAL_NOISE], aoSampler), uv * noiseScale).xyz;

    //new plane tangent...
    vec3 tangent = normalize(rvec - currentNormal * dot(rvec, currentNormal));
    vec3 bitangent = cross(tangent, currentNormal);
    mat3x3 tbn = mat3x3(tangent, bitangent,  currentNormal);

    //float bias = 0.001f;
    for (int i = 0; i < SHADER_BUFFER.KernelSize; i++)
    {
        //model space position change to world space
        vec4 newPoint = vec4(tbn * normalize(SSAO_KERNEL_B.POSITION[i].xyz) * SHADER_BUFFER.Radius + inWorldPosition.xyz, 1.0f);

        //changing the position to wvp space
        newPoint = PROJECTIONS_B.VP * newPoint;
        newPoint = newPoint / newPoint.w;

        uv = newPoint.xy * 0.5f + 0.5f;

        //position will be z,y,x
        float sampDepth = texture(sampler2D(textures[TEMPORAL_SET_SSAO_SM], smSampler), uv).r;

        //range check..
        float rangeCheck = smoothstep(0.0f, 1.0f, SHADER_BUFFER.Radius / abs(newPoint.z - sampDepth));// abs(input.Position.z - sampDepth) < Radius ? 1.0 : 0.0;

        //float rangeCheck = smoothstep(0.0f, 1.0f, SSAO_RADIUS / abs(fragPos.z - sampleDepth));
        //occlusion += (sampleDepth >= samplePos.z + bias ? 1.0f : 0.0f) * rangeCheck;

        occlusion += (sampDepth <= newPoint.z ? 1 : 0) * rangeCheck;
    }
    //pow(1 - occlusion / (size), 1);
    return 1 - occlusion / SHADER_BUFFER.KernelSize;
}

float remap(float origStart, float origEnd, float newStart, float newEnd, float  origValue)
{
    return newStart + (origEnd - origStart) * (newEnd - newStart) * origValue;
}

void main()
{
    if (SHADER_BUFFER.RenderType - 0 < 0.0001f)
    OUT_COLOR = vec4(calcOcclusionHemisphereKernel());
    else
    OUT_COLOR = vec4(calcOcclusionSphereKernel());

    vec4 color = texture(sampler2D(library[MODEL_CONSTANTS.AO], albedoSampler), vec2(0,0));

    //remap
    float v = OUT_COLOR.r;
    OUT_COLOR.r = remap(0, 1, color.r, 1, v);
    OUT_COLOR.g = remap(0, 1, color.g, 1, v);
    OUT_COLOR.b = remap(0, 1, color.b, 1, v);
    OUT_COLOR.a = 1.0;
}