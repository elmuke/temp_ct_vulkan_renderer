#version 450 core
#include "../Def/BufferSlots.h"
#include "includes/ModelConstants.h"
#include "includes/LightBuffer.h"
#include "includes/ShaderBuffer.h"
#include "includes/ResolutionBuffer.h"
#include "includes/PoissonDisk64.h"

//textures
layout(set = PBR_TEXTURE_BUFFER_BINDING, binding = PBR_SET_SM_SAMPLER_SLOT) uniform sampler shadowMapSampler;
layout(set = PBR_TEXTURE_BUFFER_BINDING, binding = PBR_SET_TEXTURES_SLOT) uniform texture2D shadowMapTexture[PBR_SET_ARRAY_SIZE];

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec4 prevPosition;
layout (location = 2) in vec3 inWorldPosition;
layout (location = 3) in vec3 inViewDirection;
layout (location = 4) in mat4 inWVP;

//output write
layout (location = 0) out vec4 OUT_COLOR;

vec4 lit(float NdotL, float NdotH, float m) {

    float ambient = 1.0;
    float diffuse = max(NdotL, 0.0);
    float specular = step(0.0, NdotL) * max(NdotH * m, 0.0);

    return vec4(ambient, diffuse, specular, 1.0);
}

float clampToBorderTexture(vec2 uv, float borderColor, float sampledColor)
{
    if(uv.x > 1.0f || uv.y > 1.0f || uv.x < 0.0f || uv.y < 0.0f)
        return borderColor;
    return sampledColor;
}

#define _Offset RESOLUTION_B.ShadowMap.z
//#define POISSON_RATIO 1
float FindBlocker(vec2 uv, out float numBlockers, float zReceiver, int lightIdx)
{
    float ratio = _Offset * SHADER_B.POISSON_RATIO;
    numBlockers = 0;
    float avgDepth = 0.0;
    for (int i = 0; i < SAMPLE_COUNT; i++)
    {
        vec2 offset = poissonDisk[i] * LIGHTS_B.light[lightIdx].LIGHT_PARAMS.z * ratio;

        //distance from blocker to light
        float shadowMapDepth = texture(sampler2D(shadowMapTexture[PBR_SET_SM_START_SLOT + lightIdx], shadowMapSampler), uv + offset).r;
        shadowMapDepth = clampToBorderTexture(uv + offset, zReceiver, shadowMapDepth);

        if (shadowMapDepth < zReceiver)
        {
            avgDepth += shadowMapDepth;
            numBlockers += 1.0;
        }
    }

    if (numBlockers < 1)
        return 0;
    else
    {
        avgDepth /= numBlockers;
        return avgDepth;
    }
}

float PCSS_PCF(float zReceiver, vec2 uv, float penumbraSize, int lightIdx)
{
    float ratio = _Offset * SHADER_B.POISSON_RATIO;
    float shadow = 0.0;
    float shadowSamples = 0.0;
    for (int i = 0; i < SAMPLE_COUNT; i++)
    {
        //poissonDisk[i] * penumbraSize + ratio;
        vec2 offset = poissonDisk[i] * penumbraSize;

        //distance from blocker to light
        float depthSample = texture(sampler2D(shadowMapTexture[PBR_SET_SM_START_SLOT + lightIdx],shadowMapSampler), uv + offset).r;
        depthSample = clampToBorderTexture(uv + offset, zReceiver, depthSample);

        shadow += depthSample < zReceiver ? 1.0 : 0.0;
        shadowSamples += 1.0;
    }

    if (shadowSamples < 1)
        return 0;
    else
        return shadow / (shadowSamples);
}

float PenumbraSize(float zReceiver, float avgBlockerDepth, float lightSize) //Parallel plane estimation
{
    if (avgBlockerDepth == 0)
        return 0;
    else
        return (zReceiver - avgBlockerDepth) * lightSize / avgBlockerDepth;
}

float PCSS(vec4 LightViewPos, int lightIdx)
{
    /*float bias = 0.0005 * tan(acos(NdotL)); // cosTheta is dot( n,l ), clamped between 0 and 1
    bias = clamp(bias, 0, 0.001);*/

    float bias = LIGHTS_B.light[lightIdx].LIGHT_PARAMS.x;
    float shadow = 0;

    // Calculate the projected texture coordinates. Convert from (-1..1, -1..1) -> (0..1, 0..1)
    vec2 uv = LightViewPos.xy * 0.5f + 0.5f;
    //// Assumed to be eye-space z in this code
    //LightViewPos.z -> distance from receiver to light

    //If the receiver is outside of the shadow map 
    if (LightViewPos.z > 1.0f)
        return 0;

    // STEP 1: blocker search
    float avgBlockerDepth = 0;
    float numBlockers = 0;
    avgBlockerDepth = FindBlocker(uv, numBlockers, LightViewPos.z - bias, lightIdx);

    if (numBlockers < 1)
        return 0.0f;

    // STEP 2: penumbra size
    float penumbra = PenumbraSize(LightViewPos.z - bias, avgBlockerDepth, LIGHTS_B.light[lightIdx].LIGHT_PARAMS.z);

    // STEP 3: filtering
    shadow = PCSS_PCF(LightViewPos.z - bias, uv, penumbra, lightIdx);

    return shadow;
}

void main()
{
    //texture color
    float error = 0.0001f;
    vec3 sampledNormal = vec3(0,1,0);

    vec3 Lo = vec3(0);

    float PI = 3.14159265359;
    float NdotL = 0;

    int size = int(LIGHTS_B.LIGHT_SIZE.r);
    //to store the light position
    vec4 LightViewPos[MAX_LIGHT_NUMBER];

    for (int i = 0; i < MAX_LIGHT_NUMBER; i++)
    {
        if (i >= size)
        break;
        // Calculate the position of the vertice as viewed by the light source.
        LightViewPos[i] = (LIGHTS_B.light[i].LIGHT_VP * MODEL_CONSTANTS.World) * prevPosition;

        //Homogenizing coordinates (-1..1, -1..1)
        LightViewPos[i] = LightViewPos[i] / LightViewPos[i].w;
    }

    vec3 V = inViewDirection;

    float sumShadow = 0;
    float shadowNumber = 0;
    //future add more lights
    for (int k = 0; k < MAX_LIGHT_NUMBER; k++)
    {
        if (k >= size)
            break;

//        vec3 L = normalize(LIGHTS_B.light[k].LIGHT_POSITION.xyz - inWorldPosition.xyz);
//        vec3 H = normalize(V + L);
//
//        cos angle between normal and L
//        NdotL = max(dot(sampledNormal, L), 0.0);

        if (LIGHTS_B.light[k].LIGHT_PARAMS.y > 0)
        {
            //assuming that the shadow attenuation will be the same as the light attenuation..
            //(1 - shadow * (attenuation))
            float shadow = PCSS(LightViewPos[k], k);
            sumShadow += shadow;
            Lo += (1.0f - shadow);
            shadowNumber+=1;
        }

    }
    if (shadowNumber > 0)
        Lo = Lo / shadowNumber;

    vec3 color = Lo;
//    color = vec3(1.0f) - exp(-color * 15);
    if (color.x < 1.0f)
    {
        //exposure hdr
//        color = vec3(1.0f) - exp(-color * 15);

        //HDR
        //color = color / (color + (vec3)1.0);

        //GAMMA CORRECTION
        //    OUT_COLOR.rgb = pow(color, vec3(1.0/2.2f));
        //    OUT_COLOR.a = 1.0;
        //darken the shadow to avoid white zones..
        OUT_COLOR = vec4(color*0.5, 1-color);
    }
    else
    {
        OUT_COLOR = vec4(0,0,0,0);
    }
//    OUT_COLOR=vec4(1,1,1,0);
}
