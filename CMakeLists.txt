cmake_minimum_required(VERSION 3.19)
project(VulkanRender VERSION 1.0)

# Auto-Initialize Submodules
if(EXISTS "${CMAKE_SOURCE_DIR}/.gitmodules" AND NOT EXISTS "${CMAKE_SOURCE_DIR}/Renderer/third_party/spdlog/CMakeLists.txt")
    find_package(Git QUIET)
    if(GIT_FOUND)
        message(STATUS "Submodule CMakeLists.txt not found. Initializing Git submodules...")
        execute_process(
            COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            RESULT_VARIABLE GIT_SUBMOD_RESULT
        )
        if(NOT GIT_SUBMOD_RESULT EQUAL "0")
            message(FATAL_ERROR "git submodule update --init --recursive failed with ${GIT_SUBMOD_RESULT}, please checkout submodules")
        endif()
    else()
        message(WARNING "Git not found! Cannot auto-initialize submodules. Please ensure dependencies are available.")
    endif()
endif()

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

if (CMAKE_COMPILER_GNU)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17 -fopenmp")
elseif (CMAKE_COMPILER_MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /openmp")
endif ()


add_subdirectory(DataStructure)
add_subdirectory(SHGMTFileReader)
add_subdirectory(Renderer)
add_subdirectory(LibTester)
#add_subdirectory(Tests)

# Header for Solver version
configure_file(VulkanRenderConfig.h.in VulkanRenderConfig.h)
install(FILES "${PROJECT_BINARY_DIR}/VulkanRenderConfig.h" DESTINATION include)

install(EXPORT VulkanRenderTargets FILE VulkanRenderTargets.cmake DESTINATION cmake)
export(EXPORT VulkanRenderTargets FILE "${CMAKE_CURRENT_BINARY_DIR}/VulkanRenderTargets.cmake")

include(CMakePackageConfigHelpers)
# generate the config file that is includes the exports
configure_package_config_file(${CMAKE_SOURCE_DIR}/Config.cmake.in
        "${CMAKE_CURRENT_BINARY_DIR}/VulkanRenderConfig.cmake"
        INSTALL_DESTINATION cmake
        NO_SET_AND_CHECK_MACRO
        NO_CHECK_REQUIRED_COMPONENTS_MACRO
        )
# generate the version file for the config file
write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/VulkanRenderConfigVersion.cmake"
        VERSION "${CoutureSolver_VERSION_MAJOR}.${CoutureSolver_VERSION_MINOR}"
        COMPATIBILITY AnyNewerVersion
)

# install the configuration file
install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/VulkanRenderConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/VulkanRenderConfigVersion.cmake
        DESTINATION cmake
        )

