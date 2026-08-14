//
// Created by Enrique on 31/10/2021.
//

#ifndef VULKAN_RENDERER_BUFFERSLOTS_H
#define VULKAN_RENDERER_BUFFERSLOTS_H

#ifndef PUSH_CONSTANTS_SIZE
#define PUSH_CONSTANTS_SIZE 7
#endif

#ifndef MAX_LIGHT_NUMBER
#define MAX_LIGHT_NUMBER 8
#endif

/*******************************START BINDINGS*******************************/
#ifndef GLOBAL_BUFFER_BINDING
#define GLOBAL_BUFFER_BINDING 0
#endif

#ifndef FB_BINDING
#define FB_BINDING 1
#endif

#ifndef TEXTURE_LIBRARY_BUFFER_BINDING
#define TEXTURE_LIBRARY_BUFFER_BINDING 2
#endif

#ifndef PBR_TEXTURE_BUFFER_BINDING
#define PBR_TEXTURE_BUFFER_BINDING 3
#endif

#ifndef TEMPORAL_SET_BINDING
#define TEMPORAL_SET_BINDING 4
#endif

#ifndef CUBEBOX_SET_BINDING
#define CUBEBOX_SET_BINDING 5
#endif

//amount of descriptor sets (GLOBAL_BUFFER_BINDING to TEMPORAL_SET_BINDING)
#ifndef DESCRIPTOR_SETS_SIZE
#define DESCRIPTOR_SETS_SIZE 6
#endif

/*******************************END BINDINGS*******************************/
//TODO: CHANGE VALUE TO ALLOW MORE TEXTURES ON PRODUCTION
#ifndef TEXTURE_LIBRARY_SIZE
#define TEXTURE_LIBRARY_SIZE 200
#endif

#ifndef TEXTURE_LIBRARY_SET_SIZE
#define TEXTURE_LIBRARY_SET_SIZE 3
#endif

#ifndef TEXTURE_LIBRARY_SET_ALBEDO_SAMPLER_SLOT
#define TEXTURE_LIBRARY_SET_ALBEDO_SAMPLER_SLOT 0
#endif

#ifndef TEXTURE_LIBRARY_SET_NMAP_SAMPLER_SLOT
#define TEXTURE_LIBRARY_SET_NMAP_SAMPLER_SLOT 1
#endif

#ifndef TEXTURE_LIBRARY_ARRAY_SLOT
#define TEXTURE_LIBRARY_ARRAY_SLOT 2
#endif


/*******************************START GLOBALS*******************************/

#ifndef GLOBAL_CAMERA_BUFFER
#define GLOBAL_CAMERA_BUFFER 0
#endif

#ifndef GLOBAL_LIGHT_BUFFER
#define GLOBAL_LIGHT_BUFFER 1
#endif

#ifndef GLOBAL_RENDER_PARAMS_BUFFER
#define GLOBAL_RENDER_PARAMS_BUFFER 2
#endif

#ifndef GLOBAL_BUFFER_SIZE
#define GLOBAL_BUFFER_SIZE 3
#endif
/*******************************END GLOBALS*******************************/

/*******************************START FB SLOTS*******************************/
#ifndef FB_PROJECTIONS_BUFFER
#define FB_PROJECTIONS_BUFFER 0
#endif

#ifndef FB_SHADER_BUFFER
#define FB_SHADER_BUFFER 1
#endif

#ifndef FB_DOUBLESIDED_BUFFER
#define FB_DOUBLESIDED_BUFFER 2
#endif

#ifndef FB_RESOLUTION_BUFFER
#define FB_RESOLUTION_BUFFER 3
#endif

#ifndef FB_POISSON_KERNEL_BUFFER
#define FB_POISSON_KERNEL_BUFFER 4
#endif

#ifndef FB_GAUSSIAN_DISTRIBUTION_BUFFER
#define FB_GAUSSIAN_DISTRIBUTION_BUFFER 5
#endif

//buffer to setup all model parameters in each pass..
#ifndef FB_MODEL_BUFFER
#define FB_MODEL_BUFFER 6
#endif


#ifndef FB_BUFFER_SIZE
#define FB_BUFFER_SIZE 7
#endif
/*******************************END FRAME SLOTS*******************************/

/****************************START PBR SLOTS*********************************/
#ifndef PBR_SET_SM_SAMPLER_SLOT
#define PBR_SET_SM_SAMPLER_SLOT 0
#endif

#ifndef PBR_SET_AO_SAMPLER_SLOT
#define PBR_SET_AO_SAMPLER_SLOT 1
#endif

#ifndef PBR_SET_SAMPLER_SIZE
#define PBR_SET_SAMPLER_SIZE 2
#endif

#ifndef PBR_SET_TEXTURES_SLOT
#define PBR_SET_TEXTURES_SLOT 2
#endif

#ifndef PBR_SET_BIND_COUNT
#define PBR_SET_BIND_COUNT 3
#endif

#ifndef PBR_SET_AO_SLOT
#define PBR_SET_AO_SLOT 0
#endif

#ifndef PBR_SET_SM_START_SLOT
#define PBR_SET_SM_START_SLOT 1
#endif

#ifndef PBR_SET_SM_END_SLOT
#define PBR_SET_SM_END_SLOT 8
#endif

#ifndef PBR_SET_ARRAY_SIZE
#define PBR_SET_ARRAY_SIZE 9
#endif
/*******************************END PBR SLOTS*******************************/


/***********************BEGIN TEMPORAL PASS SLOTS*****************************/

#ifndef TEMPORAL_SET_SAMPLER0_SLOT
#define TEMPORAL_SET_SAMPLER0_SLOT 0
#endif

#ifndef TEMPORAL_SET_SAMPLER1_SLOT
#define TEMPORAL_SET_SAMPLER1_SLOT 1
#endif

#ifndef TEMPORAL_SET_SAMPLER_SIZE
#define TEMPORAL_SET_SAMPLER_SIZE 2
#endif

#ifndef TEMPORAL_SET_ARRAY_SLOT
#define TEMPORAL_SET_ARRAY_SLOT 2
#endif

#ifndef TEMPORAL_SET_TEXTURE_ARRAY_SIZE
#define TEMPORAL_SET_TEXTURE_ARRAY_SIZE 5
#endif

#ifndef TEMPORAL_SET_SIZE
#define TEMPORAL_SET_SIZE 3
#endif

#ifndef TEMPORAL_SET_SAMPLER_SIZE
#define TEMPORAL_SET_SAMPLER_SIZE 2
#endif

#ifndef TEMPORAL_SET_SSAO_NORMAL_NOISE
#define TEMPORAL_SET_SSAO_NORMAL_NOISE 0
#endif

#ifndef TEMPORAL_SET_BRDF_SLOT
#define TEMPORAL_SET_BRDF_SLOT 0
#endif

#ifndef TEMPORAL_SET_SPHERICAL_MAP_SLOT
#define TEMPORAL_SET_SPHERICAL_MAP_SLOT 0
#endif

#ifndef TEMPORAL_SET_IRRADIANCE_MAP_SLOT
#define TEMPORAL_SET_IRRADIANCE_MAP_SLOT 1
#endif

#ifndef TEMPORAL_SET_REFLECTION_MAP_SLOT
#define TEMPORAL_SET_REFLECTION_MAP_SLOT 2
#endif


#ifndef TEMPORAL_SET_SSAO_SM
#define TEMPORAL_SET_SSAO_SM 1
#endif

/****************************END TEMPORAL PASS SLOTS*****************************/


/****************************BEGIN CUBE MAP SLOTS ******************************/

#ifndef CUBEBOX_SET_TEXTURE_SAMPLER_SLOT
#define CUBEBOX_SET_TEXTURE_SAMPLER_SLOT 0
#endif

#ifndef CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT
#define CUBEBOX_SET_IRRADIANCE_TEXTURE_SAMPLER_SLOT 1
#endif

#ifndef CUBEBOX_SET_REFLECTION_TEXTURE_SAMPLER_SLOT
#define CUBEBOX_SET_REFLECTION_TEXTURE_SAMPLER_SLOT 2
#endif

#ifndef CUBEBOX_SET_TEXTURE_SIZE
#define CUBEBOX_SET_TEXTURE_SIZE 3
#endif


#endif //VULKAN_RENDERER_BUFFERSLOTS_H
