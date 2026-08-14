cmake_minimum_required(VERSION 3.19)
project(SHGMTFileReader)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_DEBUG_POSTFIX d)

add_library( # Specifies the name of the library.
        ${PROJECT_NAME}

        # Sets the library as a shared library.
        STATIC

        # Provides a relative path to your source file(s).
        File/BinaryFileReader.h File/BinaryFileReader.cpp
        File/BinaryMeshReader.h File/BinaryMeshReader.cpp
        File/FileBuffer.h File/FileBuffer.cpp
        File/FileReader.h File/FileReader.cpp
        File/InfTextureReader.h File/InfTextureReader.cpp
        File/Section.h File/Section.cpp
        File/SectionReader.h File/SectionReader.cpp
        File/TextureSectionReader.h File/TextureSectionReader.cpp
        Utils/StrConverter.h Utils/StrConverter.cpp)

### DataStructure
target_link_libraries(${PROJECT_NAME} PUBLIC DataStructure)
target_include_directories(${PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
        )

install(TARGETS ${PROJECT_NAME} DESTINATION lib EXPORT VulkanRenderTargets)
INSTALL(
        DIRECTORY File Utils
        DESTINATION include/${PROJECT_NAME}
        FILES_MATCHING PATTERN "*.h*")
