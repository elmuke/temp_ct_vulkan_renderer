for /f "delims=|" %%f in ('dir /b .\*.frag') do "%VULKAN_SDK%\\Bin\\glslc.exe" %%f -o %%f.spv
	
for /f "delims=|" %%f in ('dir /b .\*.vert') do "%VULKAN_SDK%\\Bin\\glslc.exe" %%f -o %%f.spv
	
