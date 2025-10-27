#pragma once

#define GLFW_INCLUDE_VULKAN
#define GLM_FORCE_RADIANS
#include <array>
#include <optional>
#include <vector>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <chrono>


class HelloTriangle {
public:
    HelloTriangle();
    ~HelloTriangle();

    void run();
    void initWindow();
    void initVulkan();
    void createInstance();
    void createSurface();
    void pickPhysicalDevice();
    void selectQueueFamilies();
    void createLogicalDevice();
    void getSwapChainSupport();
    void createSwapChain();
    void createImageViews();
    void createRenderPass();
    void createDescriptorSetLayout();
    void createGraphicsPipeline();
    void createFramebuffers();
    void createCommandPools();
    void createBuffer(VkDeviceSize deviceSize, VkBufferUsageFlags buffer_usage_flags,
        VkMemoryPropertyFlags memory_property_flags, VkBuffer& stagingBuffer, VkDeviceMemory& stagingBufferMemory);
    void createVertexBuffer();
    void createIndexBuffer();
    void createUniformBuffers();
    void createDescriptorPool();
    void createDescriptorSets();
    void createCommandBuffers();
    void createSyncObjects();

    void recreateSwapChain();
    void cleanupSwapChain() const;


    //helpers
    VkSurfaceFormatKHR swapSurfaceFormat() const;
    VkPresentModeKHR swapPresentMode() const;
    VkExtent2D chooseSwapExtent() const;
    VkShaderModule createShaderModule(const std::vector<char> &code) const;
    void recordCommandBuffers(uint32_t currentFrame, uint32_t imageIndex) const;
    void updateUniformBuffer(uint32_t currentImage);
    void drawFrame();
    uint32_t findMemoryType(uint32_t typeBits, VkMemoryPropertyFlags propertyFlgs) const;
    void copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);

    bool isMinimized() const;
    void mainLoop();
    static void frameBufferResized(GLFWwindow* window, int width, int height);
    void cleanup() const;

private:
    //glfw
    GLFWwindow *window_ = nullptr;
    uint32_t glfwExtensionCount_ = 0;
    const char **glfwExtensions_ = nullptr;
    int32_t WIDTH = 800;
    int32_t HEIGHT = 600;


    //vulkan
    VkInstance instance_ = nullptr;
    VkSurfaceKHR surface_ = nullptr;
    VkPhysicalDevice physicalDevice_ = nullptr;
    VkDevice logicalDevice_ = nullptr;
    uint32_t validationLayerCount_ = 0;
    const char **validationLayers_ = nullptr;
    uint32_t extensionCount_ = 0;

    struct QueueFamilyIndices {
        std::optional<uint32_t> graphicsFamily_;
        std::optional<uint32_t> presentFamily_;

        [[nodiscard]] bool isComplete() const {
            return graphicsFamily_.has_value() && presentFamily_.has_value();
        }
    };

    QueueFamilyIndices queueIndices_;

    struct SwapChainSupportDetails {
        VkSurfaceCapabilitiesKHR capabilities;
        std::vector<VkSurfaceFormatKHR> formats;
        std::vector<VkPresentModeKHR> presentModes;
    };

    SwapChainSupportDetails swapChainSupportDetails_;

    mutable VkExtent2D vkExtent2D_{};

    uint32_t imageCount_ = 0;
    VkQueue graphicsQueue_ = nullptr;
    VkQueue presentQueue_ = nullptr;
    VkSwapchainKHR swapChain_ = nullptr;
    VkFormat swapChainImageFormat_{};
    VkExtent2D swapChainExtent_{};
    std::vector<VkImage> swapChainImages_;
    std::vector<VkImageView> swapChainImageViews_;

    VkRenderPass renderPass_ = nullptr;
    VkDescriptorSetLayout descriptorSetLayout_{};
    VkPipelineLayout pipelineLayout_ = nullptr;
    VkPipeline graphicsPipeline_ = nullptr;

    std::vector<VkFramebuffer> swapChainFramebuffers_= {};
    VkCommandPool commandPool_{};
    std::vector<VkCommandBuffer> commandBuffers_{};

    std::vector<VkSemaphore> imageAvailableSemaphores_{};
    std::vector<VkSemaphore> renderFinishedSemaphores_{};
    std::vector<VkFence> inFlightFences_{};
    std::vector<VkFence> imagesInFlight_{};

    const int MAX_FRAMES_IN_FLIGHT = 2;

    uint32_t currentFrame_ = 0;
    bool frameBufferResized_ = false;

    //vertex buffers
    struct Vertex {
        glm::vec2 pos;
        glm::vec3 color;

        static VkVertexInputBindingDescription getBindingDescription() {
            VkVertexInputBindingDescription bindingDescription = {};
            bindingDescription.binding = 0;
            bindingDescription.stride = sizeof(Vertex);
            bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

            return bindingDescription;
        }

        static std::array<VkVertexInputAttributeDescription, 2> getAttributeDescriptions() {
            std::array<VkVertexInputAttributeDescription, 2> attributeDescriptions = {};
            attributeDescriptions[0].binding = 0;
            attributeDescriptions[0].location = 0;
            attributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT;
            attributeDescriptions[0].offset = offsetof(Vertex, pos);

            attributeDescriptions[1].binding = 0;
            attributeDescriptions[1].location = 1;
            attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
            attributeDescriptions[1].offset = offsetof(Vertex, color);

            return attributeDescriptions;
        }
    };

    Vertex vertex_{};

    std::vector<Vertex> vertices_ = {
        {{-0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},
    {{0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
    {{0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}},
    {{-0.5f, 0.5f}, {1.0f, 1.0f, 1.0f}}
    };

    std::vector<uint16_t> indices_ = {
        0, 1, 2, 2, 3, 0
    };

    VkBuffer vertexBuffer_{};
    VkBuffer indexBuffer_{};

    VkDeviceMemory vertexBufferMemory_ = nullptr;
    VkDeviceMemory indexBufferMemory_ = nullptr;

    struct UniformBufferObject {
        glm::mat4 model;
        glm::mat4 view;
        glm::mat4 proj;
    };


    std::vector<VkBuffer> uniformBuffers_{};
    std::vector<VkDeviceMemory> uniformBufferMemory_{};
    std::vector<void*> uniformBufferMapped_{};

    VkDescriptorPool descriptorPool_{};
    std::vector<VkDescriptorSet> descriptorSets_{};
};


