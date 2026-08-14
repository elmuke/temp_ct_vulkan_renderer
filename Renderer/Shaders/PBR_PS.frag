#version 450 core

#define MAX_LIGHT_NUMBER 8
#define GLOBAL_BUFFER_SET 0
#define GLOBAL_CAMERA_BUFFER 0
#define GLOBAL_LIGHT_BUFFER 1
#define GLOBAL_RENDER_PARAMS_BUFFER 2

#define FRAME_BUFFER_SET 1
#define FB_PROJECTIONS_BUFFER 0
#define FB_SHADER_BUFFER 1
#define FB_DOUBLESIDED_BUFFER 2
#define FB_RESOLUTION_BUFFER 3
#define FB_POISSON_KERNEL_BUFFER 4
#define FB_GAUSSIAN_DISTRIBUTION_BUFFER 5
#define FB_MODEL_BUFFER 6


#define TEXTURE_LIBRARY_SET 2
#define TEXTURE_LIBRARY_ALBEDO_SAMPLER 0
#define TEXTURE_LIBRARY_NORMAL_MAP_SAMPLER 1
#define TEXTURE_LIBRARY 2

#define TEXTURE_SET_SIZE 50

layout(set = GLOBAL_BUFFER_SET, binding = GLOBAL_RENDER_PARAMS_BUFFER) uniform render_params
{
	float ATTENUATION_A;
	float ATTENUATION_B;
	float EXPOSURE;
	float AMBIENT_INTENSITY;
} RENDER_PARAMS;

struct SingleLightBufferType
{
	vec4 SPECULAR_COLOR;
	vec4 LIGHT_POSITION;
	mat4 LIGHT_WVP;
	vec4 LIGHT_COLOR;
	vec4 LIGHT_PARAMS;
};

//for the array of lights
layout(set = GLOBAL_BUFFER_SET, binding = GLOBAL_LIGHT_BUFFER) uniform LIGHTS
{
	SingleLightBufferType light[MAX_LIGHT_NUMBER];

	float LIGHT_SIZE;
	float SPECULAR_POWER;
	float A;
	float B;

} lights;

//textures
layout(set = TEXTURE_LIBRARY_SET, binding = TEXTURE_LIBRARY_ALBEDO_SAMPLER) uniform sampler albedoSampler;
layout(set = TEXTURE_LIBRARY_SET, binding = TEXTURE_LIBRARY_NORMAL_MAP_SAMPLER) uniform sampler nmapSampler;
layout(set = TEXTURE_LIBRARY_SET, binding = TEXTURE_LIBRARY) uniform texture2D textures[TEXTURE_SET_SIZE];

layout(push_constant) uniform PER_OBJECT
{
	mat4 World;

	int Albedo;
	int Nmap;
	int Metalness;
	int Roughness;
	int Mixing;
	int Solid;
	int AO;
} modelConstants;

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

vec4 lit(float NdotL, float NdotH, float m) {

	float ambient = 1.0;
	float diffuse = max(NdotL, 0.0);
	float specular = step(0.0, NdotL) * max(NdotH * m, 0.0);

	return vec4(ambient, diffuse, specular, 1.0);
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

float calcAttenuation(vec4 lightPos, vec3 WorldPosition)
{
	float distance = length(lightPos.xyz - WorldPosition);
	float attenuation = 1.0 / (1.0 + RENDER_PARAMS.ATTENUATION_A * distance + RENDER_PARAMS.ATTENUATION_B * distance * distance);
	return attenuation;
}

vec3 calculateDiffuseAttenuation(vec4 lightColor, float attenuation, float NdotL)
{
	return lightColor.rgb * lightColor.a * attenuation * NdotL;
}

void main()
{
	//texture color
	vec4 albedo = texture(sampler2D(textures[modelConstants.Albedo],albedoSampler), inTexture);
	float error = 0.00000001f;
	//texture normal
	vec3 sampledNormal = texture(sampler2D(textures[modelConstants.Nmap],nmapSampler), inTexture).xyz;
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
		sampledNormal = normalize(sampledNormal * tbn); // Transform normal from normal map to	world space
	}

	float metallic = texture(sampler2D(textures[modelConstants.Metalness],albedoSampler), inTexture).r;
	float roughness = texture(sampler2D(textures[modelConstants.Roughness],albedoSampler), inTexture).r;

	//In the PBR metallic workflow we make the simplifying assumption that
	//most dielectric surfaces look visually correct with a constant F0 of 0.04,
	//while we do specify F0 for metallic surfaces as then given by the albedo
	//value
	vec3 F0 = vec3(0.04);
	F0 = mix(F0, albedo.rgb, metallic);

	vec3 Lo = vec3(0);

	vec3 V = inViewDirection;
	float PI = 3.14159265359;
	float NdotL = 0;

	int size = int(lights.LIGHT_SIZE.r);
	//to store the light position
	vec4 LightViewPos[MAX_LIGHT_NUMBER];

	vec4 prevPosition = inPrevPosition;
	prevPosition.w = 1.0f;
	for (int i = 0; i < MAX_LIGHT_NUMBER; i++)
	{
		if (i >= size)
			break;
		// Calculate the position of the vertice as viewed by the light source.
		LightViewPos[i] = lights.light[i].LIGHT_WVP * prevPosition;

		//Homogenizing coordinates (-1..1, -1..1)
		LightViewPos[i] = LightViewPos[i] / LightViewPos[i].w;
	}

	//future add more lights
	for (int k = 0; k < MAX_LIGHT_NUMBER; k++)
	{
		if (k >= size)
		break;
		//vec3 L = normalize(-LIGHT_DIR[i].xyz);
		vec3 L = normalize(lights.light[k].LIGHT_POSITION.xyz - inWorldPosition.xyz);
		vec3 H = normalize(V + L);

		//cos angle between normal and L
		NdotL = max(dot(sampledNormal, L), 0.0);

		/*if (NdotL > 0)
		{*/
		//cos angle between normal and H(halfway vector)
		float NdotH = max(dot(sampledNormal, H), 0.0);

		//cos angle between normal and view
		float NdotV = max(dot(sampledNormal, V), 0.0);

		//calculating fresnel (F)
		vec3 F = fresnelSchlick(F0, max(dot(H, V), 0.0));

		//Normal distribution (D)
		float NDist = normalDistribution(NdotH, roughness);

		//calculating geometry (G)
		float G = GeometrySmith(NdotV, NdotL, roughness);

		//calculate SPECULAR component
		vec3 specular = calcSpecularComponent(F, NDist, G, NdotV, NdotL);

		//calculate attenuation of the light
		float attenuation = calcAttenuation(lights.light[k].LIGHT_POSITION, inWorldPosition);

		//adding the attenuation to the light color
		vec3 diffuse = calculateDiffuseAttenuation(lights.light[k].LIGHT_COLOR, attenuation, NdotL);

		//light conservation energy..
		vec3 kS = specular;
		vec3 kD = vec3(1.0) - kS;
		kD *= 1.0 - metallic;

		//assuming that the shadow attenuation will be the same as the light attenuation..
		//(1 - shadow * (attenuation))
		Lo += (kD * albedo.rgb / PI + specular) * diffuse * NdotL;
	//}
	}

	// Calculate the projected texture coordinates. Convert from (-1..1, -1..1) -> (0..1, 0..1)
//	vec4 uv = prevPosition * inWVP;
//	uv = uv / uv.w;
//	uv.x = uv.x * 0.5f + 0.5f;
//	uv.y = -uv.y * 0.5f + 0.5f;
//
//	float AO = texture(sampler2D(textures[modelConstants.AO],albedoSampler), uv.xy).r;
//	aoTexture.Sample(normalMapSampler, uv.xy).r;

	vec4 ambient = RENDER_PARAMS.AMBIENT_INTENSITY * albedo/* * AO*/;
	vec3 color = (ambient.xyz + Lo);

	//exposure hdr
	color = vec3(1.0f) - exp(-color * RENDER_PARAMS.EXPOSURE);

	//HDR
	//color = color / (color + (vec3)1.0);

	//GAMMA CORRECTION
	//color = pow(abs(color), (vec3)(1.0f / 2.2f));

	OUT_COLOR.rgb = color;
	OUT_COLOR.a = 1.0f;

//	outColor = texture(sampler2D(textures[modelConstants.Albedo],albedoSampler), inTexture);
}