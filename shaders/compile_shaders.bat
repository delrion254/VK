dxc.exe -spirv -fspv-target-env=vulkan1.3 -T vs_6_0 -E main -Fo vert.spv vert.hlsl
dxc.exe -spirv -fspv-target-env=vulkan1.3 -T ps_6_0 -E main -Fo frag.spv frag.hlsl

