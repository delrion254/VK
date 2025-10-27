cmake_minimum_required(VERSION 3.31)
project(VK)

set(CMAKE_CXX_STANDARD 20)

include_directories(
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/Triangle
)

# Paths
set(GLFW_INCLUDE_DIR "C:/VulkanSDK/GLFW/glfw-3.4.bin.WIN64/include")
set(GLFW_LIBRARY "C:/VulkanSDK/GLFW/glfw-3.4.bin.WIN64/lib-vc2022/glfw3.lib")
set(GLM_INCLUDE_DIR "C:/VulkanSDK/glm")

# Executable
add_executable(VK
        main.cpp
        Triangle/HelloTriangle.cpp
        Triangle/HelloTriangle.h
)

# Vulkan
find_package(Vulkan REQUIRED)

if (NOT Vulkan_FOUND)
message(FATAL_ERROR "Vulkan not found! Please ensure VULKAN_SDK environment variable is set correctly.")
endif()

# Includes
target_include_directories(VK PRIVATE
        ${Vulkan_INCLUDE_DIRS}
        ${GLFW_INCLUDE_DIR}
        ${GLM_INCLUDE_DIR}
)

# Link
if (TARGET Vulkan::Vulkan)
target_link_libraries(VK PRIVATE Vulkan::Vulkan)
else()
target_link_libraries(VK PRIVATE ${Vulkan_LIBRARIES})
endif()

# Add GLFW and system libs (for static GLFW)
target_link_libraries(VK PRIVATE
        ${GLFW_LIBRARY}
        d3d11
        d3dcompiler
        dxguid
        gdi32
        user32
        shell32
        advapi32
)

