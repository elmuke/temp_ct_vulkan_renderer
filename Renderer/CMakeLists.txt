cmake_minimum_required(VERSION 3.19)
project(vulkan_renderer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_DEBUG_POSTFIX d)
add_compile_definitions(LOG VERBOSE_LOG)

# Get OS information
if (CMAKE_HOST_WIN32)
    set(WINDOWS 1)
elseif (CMAKE_HOST_APPLE)
    set(MACOS 2)
elseif (CMAKE_HOST_UNIX)
    set(LINUX 3)
endif ()

if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    set (CMAKE_COMPILER_CLANG 1)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set (CMAKE_COMPILER_GNU 2)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Intel")
    set (CMAKE_COMPILER_INTEL 3)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set (CMAKE_COMPILER_MSVC 4)
endif()

if (WINDOWS)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ./lib)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ./lib)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ./bin)
endif ()

add_library(
        ${PROJECT_NAME}
        STATIC
        ResourcesManager/VKSamplerManager.cpp ResourcesManager/VKSamplerManager.h
        MainWindow/Window.cpp MainWindow/Window.h
        Factory/VKFactory.cpp Factory/VKFactory.h
        Utils/ShadersReader.cpp Utils/ShadersReader.h
        Vertex/InterpolatedColorVertex.cpp Vertex/InterpolatedColorVertex.h
        Vertex/Vertex.cpp Vertex/Vertex.h
        Vertex/VertexInterface.cpp Vertex/VertexInterface.h
        #        Vertex/FlatVertex.cpp Vertex/FlatVertex.h
        #        Renderer/Core/VKUniformBufferManager.cpp Renderer/Core/VKUniformBufferManager.h
        Interface/RenderInterface.cpp Interface/RenderInterface.h
        #RENDERER
        Renderer/BoundingBox.h
        Renderer/Camera.h Renderer/Camera.cpp
        Renderer/Core/VKRender.cpp Renderer/Core/VKRender.h
        Renderer/Core/Extensions.h
        Renderer/Color/ColorInterpolation.h Renderer/Color/ColorInterpolation.cpp
        Renderer/Core/VKSwapChainBuilder.cpp Renderer/Core/VKSwapChainBuilder.h
        Renderer/Core/SwapChain.h
        Renderer/IRenderer.cpp Renderer/IRenderer.h
        Renderer/Core/VKPipelineBuilder.cpp
        Renderer/Core/VKPipelineBuilder.h
        Renderer/Core/FrameData.h
        Renderer/Renderer.cpp Renderer/Renderer.h
        Renderer/Filters/Pipeline.cpp Renderer/Filters/Pipeline.h
        Renderer/Scene.cpp Renderer/Scene.h
        Renderer/Core/VKCommand.cpp Renderer/Core/VKCommand.h
        Renderer/Light.cpp Renderer/Light.h
        #SETTINGS
        Settings/AOSettings.h Settings/AOSettings.cpp
        Settings/CameraSettings.h Settings/CameraSettings.cpp
        Settings/ColorInterpolationSettings.h Settings/ColorInterpolationSettings.cpp
        Settings/LightsSettings.h Settings/LightsSettings.cpp

        Settings/Settings.h Settings/Settings.cpp
        Settings/SystemSettings.h Settings/SystemSettings.cpp
        #INI
        IniReader/ini.h IniReader/ini.c
        IniReader/INIReader.h IniReader/INIReader.cpp
        #EXPORT
        Export/IRender.h
        Export/TextureDescription.h Export/TextureDescription.cpp
        Export/VKRenderBuilder.cpp Export/VKRenderBuilder.h
        #DEF
        Def/SSAO_TYPE.h
        Def/AXES_HAND.h
        Def/MEDIAN_FILTER_TYPE_DEFS.h
        Def/RENDERER_TYPE.h
        Def/MODEL_CREATOR_OUTPUT_MESH_TYPE.h
        Def/const.h
        #CORE
        Core/Globals.h Core/Globals.cpp
        Core/VKCore.cpp Core/VKCore.h
        #UTILS
        Utils/BoundingBoxHelper.h Utils/BoundingBoxHelper.cpp
        Utils/CameraUtils.h Utils/CameraUtils.cpp
        Utils/ColorConversion.h Utils/ColorConversion.cpp
        Utils/PathHelper.h Utils/PathHelper.cpp
        Utils/StringUtils.h Utils/StringUtils.cpp
        #MATH
        Math/PoissonGenerator.h Math/PoissonGenerator.cpp
        Math/RGBInterpolation.h Math/RGBInterpolation.cpp
        #MODEL
        Model/IModel.h Model/IModel.cpp
        Model/VKModel.cpp Model/VKModel.h
        Model/TextureModelBase.h Model/TextureModelBase.cpp
        Model/ModelCreator.cpp Model/ModelCreator.h
        Model/ModelTextures.h
        Model/InterpolatedColorModel.cpp Model/InterpolatedColorModel.h
        #MEMORY
        Memory/MemoryStreamExport.h Memory/MemoryStreamExport.cpp
        Factory/IResourceFactory.h
        #VKBOOTSTRAP
        #        VulkanHelpers/VkBootstrap.h VulkanHelpers/VkBootstrap.cpp
        #DEF
        Def/RENDER_MODEL_TYPE.h
        Def/AllocatedStructs.h
        Def/BufferType.h
        Def/VK_CHECK_MACRO.h
        Def/UploadContext.h
        Def/VS_INPUT_DATA.h
        Def/Face.h
        Def/SHADER_TYPE.h
        #MATH
        Math/TangentCalculator.cpp
        Math/TangentCalculator.h
        #RESOURCES
        ResourcesManager/VKResources.cpp ResourcesManager/VKResources.h
        ResourcesManager/VKTextureManager.cpp ResourcesManager/VKTextureManager.h
        ResourcesManager/VKShaderManager.cpp ResourcesManager/VKShaderManager.h
        Export/RenderBuilder.cpp Export/RenderBuilder.h
        Math/Ticks.h
        Renderer/Passes/IScreenRenderPass.h Renderer/Passes/IScreenRenderPass.cpp
        Renderer/Passes/IRenderPass.cpp Renderer/Passes/IRenderPass.h
        Renderer/Filters/FilterOutput.cpp Renderer/Filters/FilterOutput.h
        Renderer/Passes/ShadowMapPass.cpp Renderer/Passes/ShadowMapPass.h
        Renderer/Passes/PBRPass.cpp Renderer/Passes/PBRPass.h
        Renderer/Core/DescriptorManager.cpp Renderer/Core/DescriptorManager.h
        Renderer/Core/BufferManager.cpp Renderer/Core/BufferManager.h
        Renderer/Core/Buffer.h Renderer/Core/BufferImplementation.h
        Core/VKBufferTracker.cpp Core/VKBufferTracker.h
        Def/BufferConfiguration.h
        Def/BufferSlots.h
        Utils/VKBufferPaddingHelper.h
        Def/BufferSlotInit.h
        Def/BufferSlotInit.cpp
        Renderer/Passes/SSAOPass.cpp Renderer/Passes/SSAOPass.h
        Def/SM_SAMPLING_TYPE.h
        Renderer/Passes/InterpolatedColorPass.cpp Renderer/Passes/InterpolatedColorPass.h
        Renderer/Passes/GaussianBlurPass.cpp Renderer/Passes/GaussianBlurPass.h
        Def/GAUSSIAN_DIRECTION.h
        Renderer/Core/DescriptorPoolManager.cpp Renderer/Core/DescriptorPoolManager.h
        Def/DescriptorsConfiguration.h
        Renderer/Core/Descriptors/IDescriptorSet.h
        Renderer/Core/Descriptors/ITextureDescriptorSet.h Renderer/Core/Descriptors/PBRTextureDescriptorSet.cpp
        Renderer/Core/Descriptors/PBRTextureDescriptorSet.h Renderer/Core/Descriptors/ITextureDescriptorSet.cpp
        Renderer/Core/Descriptors/TemporalTextureDescriptorSet.h Renderer/Core/Descriptors/TemporalTextureDescriptorSet.cpp
        Renderer/Core/Descriptors/IBufferDescriptorSet.h Renderer/Core/Descriptors/IBufferDescriptorSet.cpp
        Renderer/Core/Descriptors/GlobalBuffer.h Renderer/Core/Descriptors/GlobalBuffer.cpp
        Renderer/Core/Descriptors/FrameBuffer.h Renderer/Core/Descriptors/FrameBuffer.cpp
        Core/VKDescriptorTracker.cpp Core/VKDescriptorTracker.h
        Renderer/Core/Descriptors/TextureLibraryDescriptorSet.cpp Renderer/Core/Descriptors/TextureLibraryDescriptorSet.h
        Renderer/Passes/MedianDirectionPass.cpp Renderer/Passes/MedianDirectionPass.h
        Renderer/Passes/MedianPoissonPass.cpp Renderer/Passes/MedianPoissonPass.h
        Renderer/Passes/HighContrastPass.cpp Renderer/Passes/HighContrastPass.h
        Renderer/Passes/OverlayBlendingPass.cpp Renderer/Passes/OverlayBlendingPass.h
        Renderer/Passes/AdditiveBlendingPass.cpp Renderer/Passes/AdditiveBlendingPass.h
        Renderer/Passes/DiffusePBRPass.cpp Renderer/Passes/DiffusePBRPass.h
        Renderer/Passes/OnScreenRenderPass.cpp Renderer/Passes/OnScreenRenderPass.h
        Renderer/Passes/OffScreenAuxRenderPass.cpp Renderer/Passes/OffScreenAuxRenderPass.h
        Renderer/RenderPassDesc.h
        Renderer/Passes/SimpleBlurPass.cpp Renderer/Passes/SimpleBlurPass.h
        Def/SIMPLE_BLUR_DIRECTION.h
        Image/VKToJPGMemoryExport.cpp Image/VKToJPGMemoryExport.h
        Image/ImageExport.cpp Image/ImageExport.h
        Image/ImageExportEnums.h
        Image/RecordedImageExport.cpp Image/RecordedImageExport.h
        Renderer/Passes/OffScreenMainRenderPass.cpp Renderer/Passes/OffScreenMainRenderPass.h
        Def/SCREEN_RENDER_TYPE.h
        Renderer/Passes/OffScreenDepthRenderPass.cpp Renderer/Passes/OffScreenDepthRenderPass.h
        Renderer/Passes/HybridPBRPass.cpp
        Renderer/Passes/HybridPBRPass.h
        Def/DESCRIPTOR_SETTINGS.h
        ResourcesManager/ResourcesLoader.cpp
        ResourcesManager/ResourcesLoader.h
        ResourcesManager/TextureConfigLoader.cpp
        ResourcesManager/TextureConfigLoader.h
        Renderer/Passes/SimpleBlurDirWithSMPass.cpp Renderer/Passes/SimpleBlurDirWithSMPass.h
        Renderer/Core/ObjectManagement/DeletorQueue.cpp Renderer/Core/ObjectManagement/DeletorQueue.h
        Renderer/Core/ObjectManagement/VmaDestroyerBase.cpp Renderer/Core/ObjectManagement/VmaDestroyerBase.h
        Def/VKObjectManagement.h
        Renderer/Core/ObjectManagement/VmaImageDestroyer.cpp Renderer/Core/ObjectManagement/VmaImageDestroyer.h
        Renderer/Core/ObjectManagement/VmaBufferDestroyer.cpp Renderer/Core/ObjectManagement/VmaBufferDestroyer.h
        Renderer/Core/ObjectManagement/VmaAllocatorDestroyer.cpp Renderer/Core/ObjectManagement/VmaAllocatorDestroyer.h
        Renderer/Core/ObjectManagement/ObjectDestroyerBase.h Renderer/Core/ObjectManagement/VKObjectDestroyerBase.h
        Renderer/Core/ObjectManagement/VKDeviceChildDestroyerImpl.h Renderer/Core/ObjectManagement/VKDeviceChildDestroyer.h
        Renderer/Core/ObjectManagement/VKDeviceDestroyer.h
        Renderer/Core/ObjectManagement/VmaUsage.cpp
        Core/VKRenderCore.cpp Core/VKRenderCore.h ResourcesManager/TextureLibraryCreator.cpp ResourcesManager/TextureLibraryCreator.h Renderer/Passes/SkyBoxPass.cpp Renderer/Passes/SkyBoxPass.h Renderer/Core/Descriptors/CubeBoxDescriptorSet.cpp Renderer/Core/Descriptors/CubeBoxDescriptorSet.h Def/SKY_BOX_POSITIONS.h Renderer/Passes/PBRIBLPass.cpp Renderer/Passes/PBRIBLPass.h Def/IBLPath.h
        VK-bootstrap/VkBootstrap.cpp
        Renderer/Passes/ShadowCatcherPass.cpp
        Renderer/Passes/ShadowCatcherPass.h
        Def/SHADOW_CATCHER_POSITIONS.h
        Renderer/Passes/BackgroundPass.cpp
        Renderer/Passes/BackgroundPass.h
        Def/BACKGROUND_POSITIONS.h
        Vertex/BackgroundVertex.cpp
        Vertex/BackgroundVertex.h
)

#Spdlog
# Try to find the package on the local machine without throwing an error
find_package(spdlog QUIET)
# If it wasn't found locally, build it from the included source code
if(NOT spdlog_FOUND)
    message(STATUS "spdlog not found locally. Falling back to third_party submodule.")
    add_subdirectory(third_party/spdlog)
else()
    message(STATUS "Found spdlog installed locally. Using system package.")
endif()
target_link_libraries(${PROJECT_NAME} PUBLIC spdlog::spdlog)


### DataStructure - SHGMTFileReader
target_link_libraries(${PROJECT_NAME} PUBLIC DataStructure SHGMTFileReader)

### VMA
#set(VulkanMemoryAllocator_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/VulkanMemoryAllocator/${CMAKE_SYSTEM_NAME}/${CMAKE_BUILD_TYPE}/share/cmake/VulkanMemoryAllocator/")
find_package(VulkanMemoryAllocator QUIET)
if(NOT VulkanMemoryAllocator_FOUND)
    message(STATUS "VulkanMemoryAllocator not found locally. Falling back to third_party submodule.")
    add_subdirectory(third_party/VulkanMemoryAllocator)
else()
    message(STATUS "Found VulkanMemoryAllocator locally.")
endif()
target_link_libraries(${PROJECT_NAME} PUBLIC GPUOpen::VulkanMemoryAllocator)

### GLM (headers only)
target_include_directories(${PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/glm/include>
        $<INSTALL_INTERFACE:include/glm>
        )

### GLFW
#set(glfw3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/glfw/lib/cmake/glfw3")
#No need for GLFW when use SDL
#find_package(glfw3 REQUIRED)
#target_link_libraries(${PROJECT_NAME} PUBLIC glfw)

###  STB (headers only)
target_include_directories(${PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/lib/stb>
        #            $<INSTALL_INTERFACE:include/stb>
        )

### RENDERER
target_include_directories(${PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/Renderer>
        $<INSTALL_INTERFACE:include/>
        )

####Vulkan
find_package(Vulkan REQUIRED)
target_include_directories(${PROJECT_NAME} PUBLIC ${Vulkan_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PUBLIC Vulkan::Vulkan)

### LIBJPEG
#set(libjpeg-turbo_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/libjpeg/lib/cmake/libjpeg-turbo")
find_package(libjpeg-turbo CONFIG QUIET)
if(NOT libjpeg-turbo_FOUND)
    message(STATUS "libjpeg-turbo not found locally. Falling back to third_party submodule.")
    add_subdirectory(third_party/libjpeg-turbo)
else()
    message(STATUS "Found libjpeg-turbo locally.")
endif()
target_link_libraries(${PROJECT_NAME} PUBLIC $<IF:$<TARGET_EXISTS:libjpeg-turbo::jpeg>,libjpeg-turbo::jpeg,libjpeg-turbo::jpeg-static>)

### build fragment shaders
file(GLOB shaders "Shaders/*.frag")
foreach (file ${shaders})
    message(STATUS "Building: ${file}")
    string(REGEX MATCH "^(.*)\\.[^.]*$" dummy ${file})
    set(MYFILE_WITHOUT_EXT "${CMAKE_MATCH_1}.frag")
    set(spv_arg "${file}")
    #message(STATUS "${MYFILE_WITHOUT_EXT}")
    execute_process(COMMAND glslc ${spv_arg} -o ${MYFILE_WITHOUT_EXT}.spv
            RESULT_VARIABLE spv_result
            OUTPUT_VARIABLE spv_ver)

    message(STATUS "Result:${spv_result} ${spv_ver}")
endforeach ()

#build vertex shaders
file(GLOB shaders "Shaders/*.vert")
foreach (file ${shaders})
    message(STATUS "Building: ${file}")
    string(REGEX MATCH "^(.*)\\.[^.]*$" dummy ${file})
    set(MYFILE_WITHOUT_EXT "${CMAKE_MATCH_1}.vert")
    set(spv_arg "${file}")
    #message(STATUS "${MYFILE_WITHOUT_EXT}")
    execute_process(COMMAND glslc ${spv_arg} -o ${MYFILE_WITHOUT_EXT}.spv
            RESULT_VARIABLE spv_result
            OUTPUT_VARIABLE spv_ver)

    message(STATUS "Result:${spv_result} ${spv_ver}")
endforeach ()

if (LINUX)
    set_target_properties(${PROJECT_NAME} PROPERTIES
            POSITION_INDEPENDENT_CODE True
            )



    target_link_libraries(${PROJECT_NAME} PRIVATE X11 Xext Xxf86vm ${CMAKE_DL_LIBS})

    ###SDL2
    find_package(SDL2 QUIET)
    if(NOT SDL2_FOUND AND NOT TARGET SDL2::SDL2)
        message(STATUS "SDL2 not found locally. Falling back to third_party submodule.")
        add_subdirectory(third_party/SDL2)
    elseif(SDL2_FOUND)
        message(STATUS "Found SDL2 locally.")
    endif()
    include_directories(${SDL2_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PUBLIC SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)

endif ()

find_package(SDL2 QUIET)
if(NOT SDL2_FOUND AND NOT TARGET SDL2::SDL2)
    message(STATUS "SDL2 not found locally. Falling back to third_party submodule.")
    add_subdirectory(third_party/SDL2)
elseif(SDL2_FOUND)
    message(STATUS "Found SDL2 locally.")
endif()
target_link_libraries(${PROJECT_NAME} PUBLIC SDL2::SDL2 SDL2::SDL2main)

if (WINDOWS)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /openmp")

    ##SDL2
    set(SDL2_DIR "C:/VulkanSDK/SDL2/cmake")


    ### VMA
    # Set the IMPORTED_LOCATION property for the imported target
#    set_target_properties(VulkanMemoryAllocator::VulkanMemoryAllocator
#            PROPERTIES
#            IMPORTED_LOCATION_MINSIZEREL  "${CMAKE_CURRENT_SOURCE_DIR}/lib/VulkanMemoryAllocator/${CMAKE_SYSTEM_NAME}/Release/lib/VulkanMemoryAllocator.lib"
#            IMPORTED_LOCATION_RELWITHDEBINFO "${CMAKE_CURRENT_SOURCE_DIR}/lib/VulkanMemoryAllocator/${CMAKE_SYSTEM_NAME}/Release/lib/VulkanMemoryAllocator.lib"
#            )
endif ()

install(TARGETS ${PROJECT_NAME} DESTINATION lib EXPORT VulkanRenderTargets
        #            RUNTIME_DEPENDENCIES RUNTIME
        #            RUNTIME DESTINATION bin
        #            LIBRARY DESTINATION bin
        #            ARCHIVE DESTINATION lib
        #            FRAMEWORK DESTINATION bin
        #            INCLUDES DESTINATION include
        )

# Check if libjpeg dll target exists
if(TARGET libjpeg-turbo::turbojpeg)
    install(IMPORTED_RUNTIME_ARTIFACTS libjpeg-turbo::turbojpeg)
endif ()

install(DIRECTORY lib/glm/include/glm DESTINATION include)
install(DIRECTORY Shaders DESTINATION include)

## Render headers
INSTALL(
        DIRECTORY Core Def Export Factory Image IniReader Interface MainWindow Math Memory Model Renderer VK-bootstrap
        ResourcesManager Settings Utils Vertex
        DESTINATION include/Renderer
        FILES_MATCHING PATTERN "*.h*")

## Render dependencies
#INSTALL(
#        DIRECTORY lib/glfw lib/libjpeg
#        DESTINATION Dependencies)

#INSTALL(
#        DIRECTORY "lib/VulkanMemoryAllocator/${CMAKE_SYSTEM_NAME}/${CMAKE_BUILD_TYPE}"
#        DESTINATION Dependencies/VulkanMemoryAllocator)
## Render shaders
INSTALL(
        DIRECTORY Shaders
        DESTINATION .)


#get_cmake_property(_variableNames VARIABLES)
#list (SORT _variableNames)
#foreach (_variableName ${_variableNames})
#    message(STATUS "${_variableName}=${${_variableName}}")
#endforeach()