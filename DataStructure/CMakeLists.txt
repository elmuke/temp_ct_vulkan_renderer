cmake_minimum_required(VERSION 3.19)
project(DataStructure)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_DEBUG_POSTFIX d)

add_library( # Specifies the name of the library.
        ${PROJECT_NAME}

        # Sets the library as a shared library.
        STATIC

        # Provides a relative path to your source file(s).
        Data/Data.h Data/Data.cpp
        Mesh/mesh_enums.h
        Mesh/Mesh.h Mesh/Mesh.cpp
        Mesh/MeshElement.h Mesh/MeshElement.cpp
        Mesh/MeshManager.h Mesh/MeshManager.cpp
        Mesh/MeshTriangle.h Mesh/MeshTriangle.cpp
        Mesh/MultiElementMesh.h Mesh/MultiElementMesh.cpp
        Mesh/Normal.h Mesh/Normal.cpp
        Mesh/TextureVertex.h Mesh/TextureVertex.cpp
        Mesh/Vertex3D.h Mesh/Vertex3D.cpp
        Texture/Material.h Texture/Material.cpp
        Texture/MaterialManager.h Texture/MaterialManager.cpp
        Texture/SlotManager.h Texture/SlotManager.cpp
        Texture/TextureHolder.h Texture/TextureHolder.cpp
        Texture/TextureSlot.h Texture/TextureSlot.cpp
        )

target_include_directories(${PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
        )

install(TARGETS ${PROJECT_NAME} DESTINATION lib EXPORT VulkanRenderTargets)
install(DIRECTORY Data Mesh Texture DESTINATION include/${PROJECT_NAME})