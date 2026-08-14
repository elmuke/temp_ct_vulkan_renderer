//
// Created by Enrique on 20/01/2022.
//

#ifndef VULKAN_RENDERER_PCSS_POISSON_H
#define VULKAN_RENDERER_PCSS_POISSON_H
#include "../../Def/BufferSlots.h"

#define SAMPLE_COUNT 64
vec2 poissonDisk[SAMPLE_COUNT] =
{
        vec2(-0.613392, 0.617481),
        vec2(0.170019, -0.040254),
        vec2(-0.299417, 0.791925),
        vec2(0.645680, 0.493210),
        vec2(-0.651784, 0.717887),
        vec2(0.421003, 0.027070),
        vec2(-0.817194, -0.271096),
        vec2(-0.705374, -0.668203),
        vec2(0.977050, -0.108615),
        vec2(0.063326, 0.142369),
        vec2(0.203528, 0.214331),
        vec2(-0.667531, 0.326090),
        vec2(-0.098422, -0.295755),
        vec2(-0.885922, 0.215369),
        vec2(0.566637, 0.605213),
        vec2(0.039766, -0.396100),
        vec2(0.751946, 0.453352),
        vec2(0.078707, -0.715323),
        vec2(-0.075838, -0.529344),
        vec2(0.724479, -0.580798),
        vec2(0.222999, -0.215125),
        vec2(-0.467574, -0.405438),
        vec2(-0.248268, -0.814753),
        vec2(0.354411, -0.887570),
        vec2(0.175817, 0.382366),
        vec2(0.487472, -0.063082),
        vec2(-0.084078, 0.898312),
        vec2(0.488876, -0.783441),
        vec2(0.470016, 0.217933),
        vec2(-0.696890, -0.549791),
        vec2(-0.149693, 0.605762),
        vec2(0.034211, 0.979980),
        vec2(0.503098, -0.308878),
        vec2(-0.016205, -0.872921),
        vec2(0.385784, -0.393902),
        vec2(-0.146886, -0.859249),
        vec2(0.643361, 0.164098),
        vec2(0.634388, -0.049471),
        vec2(-0.688894, 0.007843),
        vec2(0.464034, -0.188818),
        vec2(-0.440840, 0.137486),
        vec2(0.364483, 0.511704),
        vec2(0.034028, 0.325968),
        vec2(0.099094, -0.308023),
        vec2(0.693960, -0.366253),
        vec2(0.678884, -0.204688),
        vec2(0.001801, 0.780328),
        vec2(0.145177, -0.898984),
        vec2(0.062655, -0.611866),
        vec2(0.315226, -0.604297),
        vec2(-0.780145, 0.486251),
        vec2(-0.371868, 0.882138),
        vec2(0.200476, 0.494430),
        vec2(-0.494552, -0.711051),
        vec2(0.612476, 0.705252),
        vec2(-0.578845, -0.768792),
        vec2(-0.772454, -0.090976),
        vec2(0.504440, 0.372295),
        vec2(0.155736, 0.065157),
        vec2(0.391522, 0.849605),
        vec2(-0.620106, -0.328104),
        vec2(0.789239, -0.419965),
        vec2(-0.545396, 0.538133),
        vec2(-0.178564, -0.596057)
};
vec4 lit(float NdotL, float NdotH, float m) {

    float ambient = 1.0;
    float diffuse = max(NdotL, 0.0);
    float specular = step(0.0, NdotL) * max(NdotH * m, 0.0);

    return vec4(ambient, diffuse, specular, 1.0);
}

/*START Normal distribution function (N)*/
//n -> normal
//h -> halfway vector
//a -> roughness
//NDF(n,h,a) = a*a/PI((n dot h)^2(a*a-1)+1)^2
float normalDistribution(float NdotH, float a)
{
    float PI = 3.14159265359;
    float a2 = a * a;
    float den = (NdotH * NdotH * (a2 - 1.0) + 1.0);
    return a2 / (PI * den * den);
}
/*END Normal distribution function (N)*/


/*START FRESNEL-SCHLICK (F)*/
//fresnel approximation
//h -> halfway vector (blinn half vector)
//Fschlick = (h,v,F0) = F0 + (1-F0)(1-(h dot v))^5
/*Fresnel-Schlick approximation is only really defined for dielectric
or non-metal surfaces. For conductor surfaces (metals), calculating the
base reflectivity with indices of refraction doesn't properly hold and
we need to use a different Fresnel equation for conductors altogether.
As this is inconvenient, we further approximate by pre-computing the
surface's response at normal incidence (F0) at a 0 degree angle as if
looking directly onto a surface.
We interpolate this value based on the view angle,
as per the Fresnel-Schlick approximation,
such that we can use the same equation for both metals and non-metals.*/
//HdotV -> cosTheta (normal dot halfway vector)
/*F0 -> abs((1-ior)/(1+ior));

allows us to treat conductors and dielectric with the same approximation.
we ignore the IOR value if metallic is set to 1, and we use the albedo colour instead

F0 = lerp(F0, materialColor.rgb, metallic)
*/

vec3 fresnelSchlick(vec3 F0, float HdotV)
{
    return F0 + (1 - F0) * pow(1.0 - HdotV, 5.0);
}

/*END FRESHNEL-SCHLICK (F)*/



/*START Geometry function (G)*/
//float NdotV = max(dot(N, V), 0.0); cos(n,v) = cosLi
//L -> light direction
//float NdotL = max(dot(N, L), 0.0); cos(n,l) = cosLo
//G(n,v,k) = cos(n,v)/cos(n,v)(1-k)+k
float GeometrySchlickGGX(float NdotV, float k)
{
    return NdotV / (NdotV * (1.0 - k) + k);
}

//G(n,v,l,k) = Gsub(n,v,k)*Gsub(n,l,k)
float GeometrySmith(float NdotV, float NdotL, float roughness)
{
    //microfacets roughness
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;

    float ggx1 = GeometrySchlickGGX(NdotV, k);
    float ggx2 = GeometrySchlickGGX(NdotL, k);

    return ggx1 * ggx2;
}
/*END Geometry function*/


vec3 calcSpecularComponent(vec3 F, float NDist, float G, float NdotV, float NdotL)
{
    vec3 num = NDist * G * F;
    float den = 4.0 * NdotV * NdotL;

    //avoiding 0 division
    return num / max(den, 0.001);
}

vec3 getVectorColorContribution(vec4 light, vec3 color)
{
    // Color (.rgb) * Intensity (.a)
    return light.rgb * light.a * color;
}

float calcAttenuation(vec4 lightPos, vec3 WorldPosition)
{
    float distance = length(lightPos.xyz - WorldPosition);
    float attenuation = 1.0 / (1.0 + RENDER_PARAMS.ATTENUATION_A * distance + RENDER_PARAMS.ATTENUATION_B * distance * distance);
    return attenuation;
}

vec3 calculateDiffuseAttenuation(vec4 lightColor, float attenuation, float NdotL)
{
    //	return lightColor.rgb * lightColor.a * attenuation * NdotL;
    //	return lightColor * attenuation;
    return lightColor.rgb * lightColor.a * attenuation * NdotL;
}

vec3 calculateDiffuse(float NdotL, float NdotH, vec4 lightColor)
{
    /*
    //PROPOSED for omni directional lights
    float cosTheta = max(dot(normal, lightDirection), 0.0);
    //no atenuation as there is a directional light
    //float attenuation = calculateAttenuation(fragPos, lightPos);

    return lightColor * attenuation * cosTheta;
    */

    vec4 lightCoefficients = lit(NdotL, NdotH, lights.SPECULAR_POWER);
    return (lightColor.rgb * lightColor.a * lightCoefficients.y);
}

#define _Offset RESOLUTION_B.shadowMap.z
//#define POISSON_RATIO 1
float FindBlocker(vec2 uv, out float numBlockers, float zReceiver, int smIndex)
{
    float ratio = _Offset * SHADER_B.POISSON_RATIO;
    numBlockers = 0;
    float avgDepth = 0.0;
    for (int i = 0; i < SAMPLE_COUNT; i++)
    {
        vec2 offset = poissonDisk[i] * lights.light[smIndex].LIGHT_PARAMS.z * ratio;

        //distance from blocker to light
        float shadowMapDepth = texture(sampler2D(shadowMapTexture[smIndex],shadowMapSampler), uv + offset).r;

        if (shadowMapDepth < zReceiver)
        {
            avgDepth += shadowMapDepth;
            numBlockers += 1.0;
        }
    }

    if (numBlockers < 1)
        return 0;

    avgDepth /= numBlockers;
    return avgDepth;
}


float PCSS_PCF(float zReceiver, vec2 uv, float penumbraSize, int smIndex)
{
    float ratio = _Offset * SHADER_B.POISSON_RATIO;
    float shadow = 0.0;
    float shadowSamples = 0.0;
    for (int i = 0; i < SAMPLE_COUNT; i++)
    {
        //poissonDisk[i] * penumbraSize + ratio;
        vec2 offset = poissonDisk[i] * penumbraSize;

        //distance from blocker to light
        float depthSample = texture(sampler2D(shadowMapTexture[smIndex],shadowMapSampler), uv + offset).r;

        shadow += depthSample < zReceiver ? 1.0 : 0.0;
        shadowSamples += 1.0;
    }

    if (shadowSamples < 1)
        return 0;

    return shadow / (shadowSamples);
}

float PenumbraSize(float zReceiver, float avgBlockerDepth, float lightSize) //Parallel plane estimation
{
    return max((zReceiver - avgBlockerDepth) * lightSize / avgBlockerDepth, 0.0);
}

float PCSS(float NdotL, vec4 LightViewPos, int lightIdx)
{
    /*float bias = 0.0005 * tan(acos(NdotL)); // cosTheta is dot( n,l ), clamped between 0 and 1
    bias = clamp(bias, 0, 0.001);*/

    float bias = lights.light[lightIdx].LIGHT_PARAMS.x;
    float shadow = 0;

    // Calculate the projected texture coordinates. Convert from (-1..1, -1..1) -> (0..1, 0..1)
    vec2 uv = LightViewPos.xy * 0.5f + 0.5f;

    //// Assumed to be eye-space z in this code
    //LightViewPos.z -> distance from receiver to light

    // STEP 1: blocker search
    float avgBlockerDepth = 0;
    float numBlockers = 0;
    avgBlockerDepth = FindBlocker(uv, numBlockers, LightViewPos.z - bias, lightIdx);

    if (numBlockers < 1)
        return 0.0f;

    // STEP 2: penumbra size
    float penumbra = PenumbraSize(LightViewPos.z - bias, avgBlockerDepth, lights.light[lightIdx].LIGHT_PARAMS.z);

    // STEP 3: filtering
    shadow = PCSS_PCF(LightViewPos.z - bias, uv, penumbra, lightIdx);

    return shadow;
}

#endif //VULKAN_RENDERER_PCSS_POISSON_H
