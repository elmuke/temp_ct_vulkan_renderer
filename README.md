VulkanRender
A Vulkan based Render..

Will use for windows management:
GLFW  which is an Open Source, multi-platform library provides a simple API for creating windows, contexts and surfaces, receiving input and events.
GLFW is written in C and supports Windows, macOS, X11 and Wayland.
GLFW is licensed under the zlib/libpng license.

For graphical math:
GLM
OpenGL Mathematics (GLM) is a header only C++ mathematics library for graphics software based on the OpenGL Shading Language (GLSL) specifications.
GLM provides classes and functions designed and implemented with the same naming conventions and functionality than GLSL so that anyone who knows GLSL, can use GLM as well in C++.
The source code and the documentation are licensed under either the Happy Bunny License (Modified MIT) or the MIT License.

To render: Vulkan(3D graphics and compute API)
Operating system: Android, Linux, Fuchsia, BSD Unix, QNX, Windows, Nintendo Switch, Stadia, Tizen, macOS, IOS, Raspberry Pi
License	Apache License 2.0

For SPIRV-Shader building: glslc

For Vulkan Memory Management:
Vulkan® Memory Allocator - GPUOpen -> The industry-leading, open source, memory allocation library for the Vulkan® API

For _image loading:
STB library:
License: These libraries are in the public domain. You can do anything you want with them. You have no legal obligation	to do anything else, although I appreciate attribution.	They are also licensed under the MIT open source license, if you have lawyers who are unhappy with public domain. Every source file includes an explicit dual-license for you to choose from.

For Tangent, Normal calculations and others:
DirectXMesh: DirectXMesh, a shared source library for performing various geometry content processing operations including generating normals and tangent frames, triangle adjacency computations, vertex cache optimization, and meshlet generation.
Now is Open Source Under MIT License and PORTABLE TO LINUX!!!
https://walbourn.github.io/directxtex-directxmesh-and-uvatlas-now-support-linux/


Linux dependencies:
- Vulkan-Headers -> https://github.com/KhronosGroup/Vulkan-Headers
    build-> https://github.com/KhronosGroup/Vulkan-Headers/blob/main/BUILD.md

- SLD2 -> https://github.com/libsdl-org/SDL

In Folder `Renderer/third_party` will be other needed libraries:
- glm -> https://github.com/g-truc/glm
- STB -> git clone https://github.com/nothings/stb.git
- glfw -> git clone https://github.com/glfw/glfw.git
- VulkanMemoryAllocator -> git clone https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator

[Vk-bootstrap](https://github.com/charles-lunarg/vk-bootstrap) is also a dependency but is used as embedded source code and placed at `Renderer/VK-bootstrap`. 

To Build shaders
- shaderc (SPIR-V compiler) -> https://github.com/google/shaderc.git

Additional dependencies:
- vulkanRenderer/SHGMTFileReader
- vulkanRenderer/DataStructure


## Setup Enviroment

- Install Vulkan SDK version >= 1.3.224.1

## Setup Enviroment

- Install Vulkan sdk 
  - Linux [Vulkan SDK](https://vulkan.lunarg.com/doc/view/1.3.224.1/linux/getting_started.html)
  - Windows standalone executable
- Download and install **vcpkg**
- Set **-DCMAKE_TOOLCHAIN_FILE="<vcpkg root folder>/scripts/buildsystems/vcpkg.cmake"**
- Install vcpkg packages:
  - vulkan
  - sdl2[vulkan] v2.24.0. *Note: If you are installing vcpkg packages through CLion you must necessarily open a terminal 
    and run `vcpkg install sdl2[vulkan]:x64-windows`, otherwise it won't get properly installed.*
  - spdlog v1.10.0#1
- Execute Tests/third_party/download_extern_dependencies.{bat/sh}
- Execute Renderer/third_party/download_extern_dependencies.{bat/sh}
  - On Linux:
    - install *GLFW* dependencies `sudo apt install xorg-dev`
  - On Windows Build & Install *Vulkan Allocator Memory*
      - Instructios are in .bat file, copy all lines and paste in the cmd with path in _third party_ folder
      - In case of execution error *Vulkan Allocator Memory*: Edit `CMmakeList.txt` in src folder set `CXX_STANDARD 17`
      
## Setup unit test
Previous steps must be completed before.

### Linux
- Build & Install *Opencv* 
  - open the terminal in **~/Test/third_party/opencv/**
```
mkdir build
cd build
cmake ..
cmake --build .
cmake --install . --prefix ../../../lib/opencv
```

### Windows
Download _open cv_ binaries and extract in **Tests/third_party/windows/opencv**

# Installation Instructions

- install to `-DCMAKE_INSTALL_PREFIX="<scrapahat folder\>/Render"`