## GLF
git clone https://github.com/glfw/glfw.git
cd glfw
mkdir build
cd build
cmake  ..
cmake --build .
cmake --install . --prefix ../../../lib/glfw
cd ../../

## STB
git clone https://github.com/nothings/stb.git
cd stb
mkdir ../../lib/stb
cp stb_image.h ../../lib/stb/stb_image.h
cd ..

## VulkanMemoryAllocator
git clone https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator
cd VulkanMemoryAllocator
mkdir build
cd build
cmake  ..
cmake --build . --config Release
cmake --install . --prefix ../../../lib/VulkanMemoryAllocator/Release
cmake --build . --config Debug
cmake --install . --prefix ../../../lib/VulkanMemoryAllocator/Debug
cd ../../
pwd

## libjpeg-turbo
git clone https://github.com/libjpeg-turbo/libjpeg-turbo
cd libjpeg-turbo
mkdir build
cd build
cmake  ..
cmake --build .
cmake --install . --prefix ../../../lib/libjpeg
cd ../../
pwd

## GLM
git clone https://github.com/g-truc/glm
cd glm
mkdir build
cd build
cmake  ..
cmake --build .
cmake --install . --prefix ../../../lib/glm
cd ../../
pwd

#git clone https://github.com/libsdl-org/SDL
#git clone https://github.com/stohrendorf/libjpeg-cmake
#ren libjpeg-cmake libjpeg