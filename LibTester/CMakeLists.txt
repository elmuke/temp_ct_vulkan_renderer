cmake_minimum_required(VERSION 3.19)
project(LibTester)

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

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} PUBLIC vulkan_renderer DataStructure SHGMTFileReader)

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
        ${CMAKE_CURRENT_BINARY_DIR})

#copy renderIBL.ini
add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_SOURCE_DIR}/render IBL.ini"
        ${CMAKE_CURRENT_BINARY_DIR})

# Both are now installed with vcpkg
#if (WINDOWS)
#    add_custom_command(
#            TARGET ${PROJECT_NAME} POST_BUILD
#            COMMAND ${CMAKE_COMMAND} -E copy
#            "${CMAKE_SOURCE_DIR}/Renderer/lib/libjpeg/bin/jpeg62.dll"
#            ${CMAKE_CURRENT_BINARY_DIR})
#
#    add_custom_command(
#            TARGET ${PROJECT_NAME} POST_BUILD
#            COMMAND ${CMAKE_COMMAND} -E copy
#            C:/VulkanSDK/SDL2/bin/SDL2.dll
#            ${CMAKE_CURRENT_BINARY_DIR})
#endif ()

set_target_properties(${PROJECT_NAME} PROPERTIES CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
set_target_properties(${PROJECT_NAME} PROPERTIES CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib")

# Install
install(TARGETS ${PROJECT_NAME} DESTINATION bin EXPORT VulkanRenderTargets)
#    export(EXPORT VulkanRenderTargets FILE "${CMAKE_CURRENT_BINARY_DIR}/VulkanRenderTargets.cmake") #
