#version 450 core
#include "../Def/BufferSlots.h"
#include "includes/ModelConstants.h"
#include "includes/RenderParamsBuffer.h"
#include "includes/LightBuffer.h"
#include "includes/ShaderBuffer.h"
#include "includes/ResolutionBuffer.h"
#include "includes/PoissonDisk64.h"

//textures
layout(set = TEXTURE_LIBRARY_BUFFER_BINDING, binding = 0) uniform sampler albedoSampler;
layout(set = TEXTURE_LIBRARY_BUFFER_BINDING, binding = 1) uniform sampler nmapSampler;
layout(set = TEXTURE_LIBRARY_BUFFER_BINDING, binding = TEXTURE_LIBRARY_ARRAY_SLOT) uniform texture2D textures[TEXTURE_LIBRARY_SIZE];

//textures
layout(set = PBR_TEXTURE_BUFFER_BINDING, binding = PBR_SET_SM_SAMPLER_SLOT) uniform sampler shadowMapSampler;
layout(set = PBR_TEXTURE_BUFFER_BINDING, binding = PBR_SET_AO_SAMPLER_SLOT) uniform sampler aoSampler;
layout(set = PBR_TEXTURE_BUFFER_BINDING, binding = PBR_SET_TEXTURES_SLOT) uniform texture2D shadowMapTexture[PBR_SET_ARRAY_SIZE];

//CubeBox
layout(set = CUBEBOX_SET_BINDING, binding = CUBEBOX_SET_TEXTURE_SAMPLER_SLOT) uniform samplerCube cubeMap;
layout(set = CUBEBOX_SET_BINDING, binding = CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT) uniform samplerCube irradianceMap;
layout(set = CUBEBOX_SET_BINDING, binding = CUBEBOX_SET_REFLECTION_TEXTURE_SAMPLER_SLOT) uniform samplerCube reflectionMap;

//BDRF texture
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_SAMPLER0_SLOT) uniform sampler brdfSampler;
layout(set = TEMPORAL_SET_BINDING, binding = TEMPORAL_SET_ARRAY_SLOT) uniform texture2D brdfTextures[TEMPORAL_SET_TEXTURE_ARRAY_SIZE];

layout (location = 0) in vec4 inPosition;
layout (location = 1) in vec4 inPrevPosition;
layout (location = 2) in vec3 inNormal;
layout (location = 3) in vec3 inTangent;
layout (location = 4) in vec3 inBinormal;
layout (location = 5) in vec2 inTexture;
layout (location = 6) in vec3 inViewDirection;
layout (location = 7) in vec3 inWorldPosition;
layout (location = 8) in mat4 inWVP;

//output write
layout (location = 0) out vec4 OUT_COLOR;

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
float normalDistribution(float NdotH, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float PI = 3.14159265359;
    float den = (NdotH * NdotH * (a2 - 1.0) + 1.0);
    return (a2 / (PI * den * den));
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
    return F0 + (1.0 - F0) * pow(clamp(1.0 - HdotV, 0.0, 1.0), 5.0);
}

vec3 fresnelSchlickRoughness(float cosTheta, vec3 F0, float roughness)
{
    return F0 + (max(vec3(1.0 - roughness), F0) - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

/*END FRESHNEL-SCHLICK (F)*/



/*START Geometry function (G)*/
//float NdotV = max(dot(N, V), 0.0); cos(n,v) = cosLi
//L -> light direction
//float NdotL = max(dot(N, L), 0.0); cos(n,l) = cosLo
//G(n,v,k) = cos(n,v)/cos(n,v)(1-k)+k
float GeometrySchlickGGX(float NdotV, float k)
{
    return (NdotV / (NdotV * (1.0 - k) + k));
}

//G(n,v,l,k) = Gsub(n,v,k)*Gsub(n,l,k)
float GeometrySmith(float NdotV, float NdotL, float roughness)
{
    //microfacets roughness
    float r = roughness + 1;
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

    if (den == 0)
        return vec3(0);
    else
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

    vec4 lightCoefficients = lit(NdotL, NdotH, LIGHTS_B.SPECULAR_POWER);
    return (lightColor.rgb * lightColor.a * lightCoefficients.y);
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
        float shadowMapDepth = texture(sampler2D(shadowMapTexture[PBR_SET_SM_START_SLOT + lightIdx],shadowMapSampler), uv + offset).r;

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

float PCSS(float NdotL, vec4 LightViewPos, int lightIdx)
{
    /*float bias = 0.0005 * tan(acos(NdotL)); // cosTheta is dot( n,l ), clamped between 0 and 1
    bias = clamp(bias, 0, 0.001);*/

    float bias = LIGHTS_B.light[lightIdx].LIGHT_PARAMS.x;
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
    float penumbra = PenumbraSize(LightViewPos.z - bias, avgBlockerDepth, LIGHTS_B.light[lightIdx].LIGHT_PARAMS.z);

    // STEP 3: filtering
    shadow = PCSS_PCF(LightViewPos.z - bias, uv, penumbra, lightIdx);

    return shadow;
}

void main()
{

    //texture color
    vec4 albedo = texture(sampler2D(textures[MODEL_CONSTANTS.Albedo],albedoSampler), inTexture);
    float error = 0.0001f;
    //texture normal
    vec3 sampledNormal = texture(sampler2D(textures[MODEL_CONSTANTS.Nmap],nmapSampler), inTexture).rgb;
    //	 = (2 * normalMapTexture.Sample(normalMapSampler, input.Texture).xyz) - 1.0; // Map normal from [0..1] to [-1..1]
    //TODO: CHECK IF THIS IS OK!!!!
    if ((sampledNormal.x - 0 <= error && sampledNormal.y - 0 <= error && sampledNormal.z - 0 <= error))
    {
        sampledNormal.x = inNormal.x;
        sampledNormal.y = inNormal.y;
        sampledNormal.z = inNormal.z;
    }
    else
    {
        sampledNormal.y = 1 - sampledNormal.y;
        sampledNormal = (2.0f * sampledNormal) - 1.0f; // Map normal from [0..1] to [-1..1]

        //ANOTHER WAY TO CALC TANGENTS
        //Make sure tangent is completely orthogonal to normal
        /*input.Tangent = normalize(input.Tangent - dot(input.Tangent, input.Normal) * input.Normal);
        //Create the biTangent
        input.Binormal = cross(input.Normal, input.Tangent);*/

        //creating matrix
        //					Tangent
        //					Binormal
        //					Normal
        mat3x3 tbn = mat3x3(inTangent, inBinormal, inNormal);


        //convert tangent space to world space
        sampledNormal = normalize(tbn * sampledNormal); // Transform normal from normal map to	world space
    }

    float metallic = texture(sampler2D(textures[MODEL_CONSTANTS.Metalness],albedoSampler), inTexture).r;
    float roughness = texture(sampler2D(textures[MODEL_CONSTANTS.Roughness],albedoSampler), inTexture).r;

    //In the PBR metallic workflow we make the simplifying assumption that
    //most dielectric surfaces look visually correct with a constant F0 of 0.04,
    //while we do specify F0 for metallic surfaces as then given by the albedo
    //value
    vec3 F0 = vec3(0.04);
    F0 = mix(F0, albedo.rgb, metallic);

//    vec3 R = reflect(-V, N);

    vec3 Lo = vec3(0.0);

    vec3 V = inViewDirection;
    float PI = 3.14159265359;
    float NdotL = 0;

    int size = int(LIGHTS_B.LIGHT_SIZE.r);
    //to store the light position
    vec4 LightViewPos[MAX_LIGHT_NUMBER];

    vec4 prevPosition = inPrevPosition / inPrevPosition.w;
    for (int i = 0; i < MAX_LIGHT_NUMBER; i++)
    {
        if (i >= size)
            break;
        // Calculate the position of the vertice as viewed by the light source.
        LightViewPos[i] = (LIGHTS_B.light[i].LIGHT_VP * MODEL_CONSTANTS.World) * prevPosition;

        //Homogenizing coordinates (-1..1, -1..1)
        LightViewPos[i] = LightViewPos[i] / LightViewPos[i].w;
    }

    vec3 R = reflect(-V, sampledNormal);
    vec3 N = sampledNormal;
    //future add more lights
    for (int k = 0; k < MAX_LIGHT_NUMBER; k++)
    {
        if (k >= size)
            break;

        vec3 L = normalize(LIGHTS_B.light[k].LIGHT_POSITION.xyz - inWorldPosition.xyz);
        vec3 H = normalize(V + L);

        //cos angle between normal and L
        NdotL = max(dot(N, L), 0.0);

        /*if (NdotL > 0)
        {*/
        float NdotH = max(dot(N, H), 0.0);

        //cos angle between normal and view
        float NdotV = max(dot(N, V), 0.0);

        //calculating fresnel (F)
        vec3 F = fresnelSchlick(F0, max(dot(H, V), 0.0));

        //Normal distribution (D)
        float NDist = normalDistribution(NdotH, roughness);

        //calculating geometry (G)
        float G = GeometrySmith(NdotV, NdotL, roughness);

        //light conservation energy..
        vec3 kS = F;
        vec3 kD = vec3(1.0) - kS;
        kD *= 1.0 - metallic;

        //calculate SPECULAR component
        vec3 specular = calcSpecularComponent(F, NDist, G, NdotV, NdotL);

        //calculate attenuation of the light
        float attenuation = calcAttenuation(LIGHTS_B.light[k].LIGHT_POSITION, inWorldPosition);

        //adding the attenuation to the light color
        vec3 diffuse = calculateDiffuseAttenuation(LIGHTS_B.light[k].LIGHT_COLOR, attenuation, NdotL);

        if (LIGHTS_B.light[k].LIGHT_PARAMS.y > 0)
        {
            //assuming that the shadow attenuation will be the same as the light attenuation..
            //(1 - shadow * (attenuation))
            float shadow = PCSS(NdotL, LightViewPos[k], k);
            Lo += (kD * albedo.rgb / PI + specular) * diffuse * (1 - shadow * 0.98) * NdotL;
        }
        else
            Lo += (kD * albedo.rgb / PI + specular) * diffuse * NdotL;

    }

    vec4 uv =  inWVP * prevPosition;
    uv = uv / uv.w;
    uv.xy = uv.xy * 0.5f + 0.5f;

    vec4 AO = texture(sampler2D(shadowMapTexture[PBR_SET_AO_SLOT],aoSampler), uv.xy);

    // ambient lighting (we now use IBL as the ambient term)
    vec3 F = fresnelSchlickRoughness(max(dot(N, V), 0.0), F0, roughness);

    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - metallic;

    vec3 irradiance = texture(irradianceMap, N).rgb;
    vec3 diffuse    = irradiance * albedo.rgb;

    // sample both the pre-filter map and the BRDF lut and combine them together as per the Split-Sum approximation to get the IBL specular part.
    const float MAX_REFLECTION_LOD = 4.0;
    vec3 prefilteredColor = textureLod(reflectionMap, R,  roughness * MAX_REFLECTION_LOD).rgb;
    vec2 brdf = texture(sampler2D(brdfTextures[TEMPORAL_SET_BRDF_SLOT],brdfSampler), vec2(max(dot(N, V), 0.0), roughness)).rg;
    vec3 specular = prefilteredColor * (F * brdf.x + brdf.y);

    vec3 ambient    = (kD * diffuse + specular) * AO.rgb;
    //    vec4 ambient = RENDER_PARAMS.AMBIENT_INTENSITY * albedo * AO;
    vec3 color = (ambient.xyz + Lo);

    //exposure hdr
    color = vec3(1.0f) - exp(-color * MODEL_CONSTANTS.Exposure);

    //HDR
//    color = color / (color + vec3(1.0));

    //GAMMA CORRECTION
    //    OUT_COLOR.rgb = pow(color, vec3(1.0/2.2f));
    //    OUT_COLOR.a = 1.0;
    OUT_COLOR = vec4(color, 1.0);

}
