cmake_minimum_required(VERSION 3.19)
project(Tests)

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


add_executable(${PROJECT_NAME}
        IBLRenderTest.cpp
        FactoryTest.cpp
        DataStructureTest.cpp
        CameraTest.cpp
        IniReaderTest.cpp
        LightTest.cpp
        ModelTest.cpp
        GlobalTest.cpp
        VKBufferTrackerTest.cpp
        VKDescriptorTrackerTest.cpp
        InterpolatedModelTest.cpp
        FakeFactory.h
        ModelCreatorTest.cpp
        SMGTFileReaderTest.cpp
        ResourcesLoaderTest.cpp
        ImageCompareTest.cpp
        MultiRenderTest.cpp
        TestConst.h)

add_test(${PROJECT_NAME} DataStructureTest.cpp
        CameraTest.cpp
        IniReaderTest.cpp
        LightTest.cpp
        ModelTest.cpp
        GlobalTest.cpp
        VKBufferTrackerTest.cpp
        VKDescriptorTrackerTest.cpp
        InterpolatedModelTest.cpp
        FakeFactory.h
        ModelCreatorTest.cpp
        SMGTFileReaderTest.cpp
        ResourcesLoaderTest.cpp
        ImageCompareTest.cpp)
### GTest
ADD_SUBDIRECTORY(third_party/googletest)
enable_testing()

# Link test executable against gtest & gtest_main
target_link_libraries(${PROJECT_NAME} PUBLIC gtest gtest_main)

### DataStructure - SHGMTFileReader
target_link_libraries(${PROJECT_NAME} PUBLIC DataStructure SHGMTFileReader vulkan_renderer)

if (LINUX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17 -fopenmp")

    ### OpenCV
    set(OpenCV_DIR "${CMAKE_SOURCE_DIR}/Tests/lib/opencv/lib/cmake/opencv4")
    find_package(OpenCV QUIET)
    if(NOT OpenCV_FOUND AND NOT TARGET opencv_core)
        message(STATUS "OpenCV not found locally. Falling back to third_party submodule.")
        set(BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(BUILD_PERF_TESTS OFF CACHE BOOL "" FORCE)
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_apps OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_python2 OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_python3 OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_java OFF CACHE BOOL "" FORCE)
        add_subdirectory(${CMAKE_SOURCE_DIR}/Renderer/third_party/opencv ${CMAKE_CURRENT_BINARY_DIR}/opencv)
    elseif(OpenCV_FOUND)
        message(STATUS "Found OpenCV locally.")
    endif()
    MESSAGE(STATUS "OpenCV_INCLUDE_DIRS ${OpenCV_INCLUDE_DIRS}")
    include_directories(${OpenCV_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PUBLIC ${OpenCV_LIBS})

#    ### VMA
#    set(VulkanMemoryAllocator_DIR "${CMAKE_SOURCE_DIR}/../Renderer/lib/VulkanMemoryAllocator/lib/cmake/VulkanMemoryAllocator")
#    find_package(VulkanMemoryAllocator REQUIRED)
#    target_link_libraries(${PROJECT_NAME} PUBLIC VulkanMemoryAllocator)
#
#    ###vk-bootstrap
#    set(VKB_DIR "${CMAKE_SOURCE_DIR}/../Renderer/lib/vk-bootstrap")
#    include_directories("${VKB_DIR}/include")
#    target_link_libraries(${PROJECT_NAME} debug "${VKB_DIR}/lib/libvk-bootstrap.a")
#
#    ### GLFW
#    set(glfw3_DIR "${CMAKE_SOURCE_DIR}/../Renderer/lib/glfw")
#    include_directories("${glfw3_DIR}/include")
#    target_link_libraries(${PROJECT_NAME} debug "${glfw3_DIR}/lib/libglfw3.a")
#    #    find_package(glfw3 REQUIRED)
#    #    target_link_libraries(${PROJECT_NAME} glfw3)
#
#    ###SDL2
#    find_package(SDL2 REQUIRED)
#    include_directories(${SDL2_INCLUDE_DIRS})
#    #    add_executable(SDL2Test Main.cpp)
#    target_link_libraries(${PROJECT_NAME} SDL2::SDL2 SDL2::SDL2main SDL2::SDL2-static)
#
#    ####Vulkan
#    find_package(Vulkan REQUIRED)
#    target_include_directories(${PROJECT_NAME} PUBLIC ${Vulkan_INCLUDE_DIRS})
#    target_link_libraries(${PROJECT_NAME} Vulkan::Vulkan)
endif ()

if (WINDOWS)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /openmp")

    ### OPENCV
#    set(OpenCV_DIR "${CMAKE_SOURCE_DIR}/Tests/third_party/windows/opencv/build")
    set(OpenCV_DIR "${VCPKG_INSTALLED_DIR}/x64-windows/share/opencv4")
    message(STATUS "${OPENCV_DIR}")
    find_package(OpenCV QUIET)
    if(NOT OpenCV_FOUND AND NOT TARGET opencv_core)
        message(STATUS "OpenCV not found locally. Falling back to third_party submodule.")
        set(BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(BUILD_PERF_TESTS OFF CACHE BOOL "" FORCE)
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_apps OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_python2 OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_python3 OFF CACHE BOOL "" FORCE)
        set(BUILD_opencv_java OFF CACHE BOOL "" FORCE)
        add_subdirectory(${CMAKE_SOURCE_DIR}/Renderer/third_party/opencv ${CMAKE_CURRENT_BINARY_DIR}/opencv)
    elseif(OpenCV_FOUND)
        message(STATUS "Found OpenCV locally.")
    endif()
    target_link_libraries(${PROJECT_NAME} PRIVATE ${OpenCV_LIBS})

    add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            "${CMAKE_SOURCE_DIR}/Renderer/lib/libjpeg/bin/jpeg62.dll"
            ${CMAKE_CURRENT_BINARY_DIR})

#    add_custom_command(
#            TARGET ${PROJECT_NAME} POST_BUILD
#            COMMAND ${CMAKE_COMMAND} -E copy
#            "${CMAKE_SOURCE_DIR}/Tests/third_party/windows/opencv/build/x64/vc14/bin/opencv_world460d.dll"
#            ${CMAKE_CURRENT_BINARY_DIR})

#    add_custom_command(
#            TARGET ${PROJECT_NAME} POST_BUILD
#            COMMAND ${CMAKE_COMMAND} -E copy
#            C:/VulkanSDK/SDL2/bin/SDL2.dll
#            ${CMAKE_CURRENT_BINARY_DIR})
endif ()

#copy shaders
add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/Renderer/Shaders/
        ${CMAKE_CURRENT_SOURCE_DIR}/Shaders/)

#copy render.ini
add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/render.ini
        ${CMAKE_CURRENT_SOURCE_DIR})
