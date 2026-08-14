git clone https://github.com/nothings/stb.git
cd stb
mkdir ../../lib/stb
copy stb_image.h ../../lib/stb/stb_image.h
cd ..

git clone https://github.com/glfw/glfw.git
cd glfw
mkdir build
cd build
cmake  ..
cmake --build . --config Release
cmake --install . --prefix ../../../lib/glfw
cd ../../

git clone https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator
cd VulkanMemoryAllocator
mkdir debug
cd debug
cmake  ..
cmake --build . --config Debug
cmake --install . --prefix ../../../lib/VulkanMemoryAllocator/Debug --config Debug
cd ..
mkdir release
cd release
cmake  ..
cmake --build . --config Release
cmake --install . --prefix ../../../lib/VulkanMemoryAllocator/Release --config Release
cd ../../

git clone https://github.com/libjpeg-turbo/libjpeg-turbo
cd libjpeg-turbo
mkdir build
cd build
cmake  ..
cmake --build . --config Release
cmake --install . --prefix ../../../lib/libjpeg
cd ../../

git clone https://github.com/g-truc/glm
cd glm
mkdir build
cd build
cmake  ..
cmake --build . --config Release
cmake --install . --prefix ../../../lib/glm
cd ../../


git clone https://github.com/gabime/spdlog.git
cd spdlog
mkdir debug
cd debug
cmake  ..
cmake --build . --config Debug
cmake --install . --prefix ../../../lib/spdlog/Debug --config Debug
cd ..
mkdir release
cd release
cmake  ..
cmake --build . --config Release
cmake --install . --prefix ../../../lib/spdlog/Release --config Release
cd ../../
