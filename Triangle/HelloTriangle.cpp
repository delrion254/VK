#include "HelloTriangle.h"

#include <algorithm>
#include <iostream>
#include <set>
#include <fstream>

#ifdef N_DEBUG
const bool enableValidationLayers = false;
#else
constexpr bool enableValidationLayers = true;
#endif

#define NEW_LINE "\n"

std::vector validationLayers = {
    "VK_LAYER_KHRONOS_validation"
};

const std::vector deviceExtensions = {
    VK_KHR_SWAPCHAIN_EXTENSION_NAME
};

std::vector extensions_ = {
    "VK_KHR_surface",
    "VK_KHR_win32_surface",
    "VK_KHR_external_memory_capabilities",
    "VK_KHR_external_semaphore_capabilities",
    "VK_KHR_external_fence_capabilities",
    "VK_KHR_get_physical_device_properties2",
    "VK_KHR_get_surface_capabilities2",
    "VK_KHR_device_group_creation",
    "VK_EXT_swapchain_colorspace",
    "VK_EXT_debug_utils"
};

constexpr int MAX_FRAMES_IN_FLIGHT = 2;


HelloTriangle::HelloTriangle() = default;
HelloTriangle::~HelloTriangle() = default;


void HelloTriangle::run() {
    initWindow();
    initVulkan();
    mainLoop();
    cleanup();
}

void HelloTriangle::initWindow() {
    glfwInit();

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window_ = glfwCreateWindow(WIDTH, HEIGHT, "Hello Triangle", nullptr, nullptr);
    glfwSetWindowUserPointer(window_, this);
    glfwSetFramebufferSizeCallback(window_, frameBufferResized);
}

void HelloTriangle::frameBufferResized(GLFWwindow *window, int width, int height) {
    auto app = static_cast<HelloTriangle*>(glfwGetWindowUserPointer(window));
    app->frameBufferResized_ = true;
}


void HelloTriangle::initVulkan() {
    createInstance();
    std::cout<<"Creating instance succeeded"<<std::endl;
    createSurface();
    std::cout<<"Creating  surface succeeded"<<std::endl;
    pickPhysicalDevice();
    std::cout<<"Creating physical device"<<std::endl;
    selectQueueFamilies();
    std::cout<<"Selecting families succeeded"<<std::endl;
    createLogicalDevice();
    std::cout<<"Creating logical device"<<std::endl;
    getSwapChainSupport();
    std::cout<<"Creating get swapchain support succeeded"<<std::endl;
    createSwapChain();
    std::cout<<"Creating swapchain support succeeded"<<std::endl;
    createImageViews();
    std::cout<<"Creating image views succeeded"<<std::endl;
    createRenderPass();
    std::cout<<"Creating render pass succeeded"<<std::endl;
    createDescriptorSetLayout();
    std::cout<<"Creating descriptor sets succeeded"<<std::endl;
    createGraphicsPipeline();
    std::cout<<"Creating graphics pipeline succeeded"<<std::endl;
    createFramebuffers();
    std::cout<<"Creating framebuffers succeeded"<<std::endl;
    createCommandPools();
    std::cout<<"Creating command pools succeeded"<<std::endl;
    createVertexBuffer();
    std::cout<<"Creating vertex buffer succeeded"<<std::endl;
    createIndexBuffer();
    std::cout<<"Creating index buffer succeeded"<<std::endl;
    createUniformBuffers();
    std::cout<<"Creating uniform buffer succeeded"<<std::endl;
    createDescriptorPool();
    std::cout<<"Creating descriptor pool succeeded"<<std::endl;
    createDescriptorSets();
    std::cout<<"Creating descriptor sets succeeded"<<std::endl;
    createCommandBuffers();
    std::cout<<"Creating command buffers succeeded"<<std::endl;
    createSyncObjects();
    std::cout<<"Creating sync objects succeeded"<<std::endl;
}

void HelloTriangle::createInstance() {
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Hello Triangle";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    uint32_t highestApiVersion = 0;
    VkResult res = vkEnumerateInstanceVersion(&highestApiVersion);
    if (res != VK_SUCCESS) {
        throw std::runtime_error("failed to enumerate instance-version");
    }
    appInfo.apiVersion = highestApiVersion;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    glfwExtensions_ = glfwGetRequiredInstanceExtensions(&glfwExtensionCount_);

    std::vector extensions(glfwExtensions_, glfwExtensions_ + glfwExtensionCount_);
    for (uint32_t i = 0; i < glfwExtensionCount_; i++) {
        const char* glfwExt = extensions[i];

        auto it = std::ranges::find_if(extensions_
                                       ,
                                       [&](const char* ext) { return std::strcmp(ext, glfwExt) == 0; }
        );

        if (it == extensions_.end()) {
            extensions_.push_back(glfwExt);
        }
    }


    createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions_.size());
    createInfo.ppEnabledExtensionNames = extensions_.data();

    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount_, nullptr);
    std::vector<VkExtensionProperties> availableExtensions(extensionCount_);
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount_, availableExtensions.data());


    vkEnumerateInstanceLayerProperties(&validationLayerCount_, nullptr);
    std::vector<VkLayerProperties> availableLayers(validationLayerCount_);
    vkEnumerateInstanceLayerProperties(&validationLayerCount_, availableLayers.data());


    if (enableValidationLayers) {
        createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
        createInfo.ppEnabledLayerNames = validationLayers.data();
    }

    if (vkCreateInstance(&createInfo, nullptr, &instance_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create instance!");
    }
    //std::cout<<"instance created"<<std::endl;
}

void HelloTriangle::createSurface() {
    if (glfwCreateWindowSurface(instance_, window_, nullptr, &surface_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create window surface!");
    }
    //std::cout<<"surface created"<<std::endl;
}


void HelloTriangle::pickPhysicalDevice() {
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instance_, &deviceCount, nullptr);
    if (deviceCount == 0) {
        throw std::runtime_error("failed to find GPUs with Vulkan support!");
    }
    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance_, &deviceCount, devices.data());
    VkPhysicalDeviceProperties deviceProperties;
    for (const auto &device : devices) {
        vkGetPhysicalDeviceProperties(device, &deviceProperties);
        if (deviceProperties.deviceType & VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU) {
            physicalDevice_ = device;
            break;
        }
    }
    //std::cout<<"physical device: "<<deviceProperties.deviceName<<std::endl;
}

void HelloTriangle::selectQueueFamilies() {
    queueIndices_ = {};

    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice_, &queueFamilyCount, nullptr);
    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice_, &queueFamilyCount, queueFamilies.data());

    int i = 0;
    for (const auto &queueFamily : queueFamilies) {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            queueIndices_.graphicsFamily_ = i;
        }

        VkBool32 presentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice_, i, surface_, &presentSupport);
        if (presentSupport) {
            queueIndices_.presentFamily_ = i;
        }

        if (queueIndices_.isComplete()) {
            break;
        }
        ++i;
    }

    //std::cout << "graphics family: " << queueIndices_.graphicsFamily_.value() << std::endl;
    //std::cout << "present family: " << queueIndices_.presentFamily_.value() << std::endl;
}


void HelloTriangle::createLogicalDevice() {
    std::set uniqueQueueFamilies = {
        queueIndices_.graphicsFamily_.value(),
        queueIndices_.presentFamily_.value()
    };

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
    float queuePriority = 1.0f;

    for (auto queueFamily : uniqueQueueFamilies) {
        VkDeviceQueueCreateInfo queueCreateInfo{};
        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = queueFamily;
        queueCreateInfo.queueCount = 1;
        queueCreateInfo.pQueuePriorities = &queuePriority;
        queueCreateInfos.push_back(queueCreateInfo);
    }

    VkDeviceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
    createInfo.pQueueCreateInfos = queueCreateInfos.data();

    createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
    createInfo.ppEnabledExtensionNames = deviceExtensions.data();

    uint32_t deviceExtensionCount = 0;
    vkEnumerateDeviceExtensionProperties(physicalDevice_, nullptr, &deviceExtensionCount, nullptr);
    std::vector<VkExtensionProperties> availableExtensions(deviceExtensionCount);
    vkEnumerateDeviceExtensionProperties(physicalDevice_, nullptr, &deviceExtensionCount, availableExtensions.data());

    //std::cout<<"available device extensions:"<<NEW_LINE;
    for (const auto &extension : availableExtensions) {
        //std::cout<<extension.extensionName<<std::endl;
    }

    if (enableValidationLayers) {
        createInfo.enabledLayerCount = static_cast<uint32_t>(validationLayers.size());
        createInfo.ppEnabledLayerNames = validationLayers.data();
    } else {
        createInfo.enabledLayerCount = 0;
    }

    if (vkCreateDevice(physicalDevice_, &createInfo, nullptr, &logicalDevice_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create logical device!");
    }
    vkGetDeviceQueue(logicalDevice_, queueIndices_.graphicsFamily_.value(), 0, &graphicsQueue_);
    vkGetDeviceQueue(logicalDevice_, queueIndices_.presentFamily_.value(), 0, &presentQueue_);
    //std::cout << "logical device created" << std::endl;
}

void HelloTriangle::getSwapChainSupport() {
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice_, surface_, &swapChainSupportDetails_.capabilities);

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice_, surface_, &formatCount, nullptr);
    if (formatCount != 0) {
        swapChainSupportDetails_.formats.resize(formatCount);
        vkGetPhysicalDeviceSurfaceFormatsKHR(physicalDevice_, surface_, &formatCount, swapChainSupportDetails_.formats.data());
    }
    uint32_t presentModeCount;
    vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice_, surface_, &presentModeCount, nullptr);
    if (presentModeCount != 0) {
        swapChainSupportDetails_.presentModes.resize(presentModeCount);
        vkGetPhysicalDeviceSurfacePresentModesKHR(physicalDevice_, surface_, &presentModeCount, swapChainSupportDetails_.presentModes.data());
    }
    //std::cout<<"swap chain support details retrieved"<<std::endl;
}

VkSurfaceFormatKHR HelloTriangle::swapSurfaceFormat() const {
    for (const auto &surfaceFormat : swapChainSupportDetails_.formats) {
        if (surfaceFormat.format == VK_FORMAT_B8G8R8A8_SRGB && surfaceFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            //std::cout<<"surface format: "<<surfaceFormat.format<<NEW_LINE;
            return surfaceFormat;
        }
    }
    return swapChainSupportDetails_.formats[0];
}

VkPresentModeKHR HelloTriangle::swapPresentMode() const {
    VkPresentModeKHR choosenPresentMode = {};
    for (const auto &presentMode : swapChainSupportDetails_.presentModes) {
        if (presentMode == VK_PRESENT_MODE_MAILBOX_KHR) {
            choosenPresentMode = presentMode;
            std::cout<<"mailbox present mode chosen: "<<choosenPresentMode<<NEW_LINE<<std::endl;
            return choosenPresentMode;
        }
        if (presentMode == VK_PRESENT_MODE_FIFO_KHR) {
            choosenPresentMode = presentMode;
            //std::cout<<"fifo present mode chosen: "<<choosenPresentMode<<NEW_LINE<<std::endl;
        }
    }
    return choosenPresentMode;
}


VkExtent2D HelloTriangle::chooseSwapExtent() const {
    if (swapChainSupportDetails_.capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
        return swapChainSupportDetails_.capabilities.currentExtent;
    }
    int width, height;
    glfwGetFramebufferSize(window_, &width, &height);

    VkExtent2D actualExtent = {
        static_cast<uint32_t>(width),
        static_cast<uint32_t>(height)
    };

    actualExtent.width = std::clamp(actualExtent.width,
                                    swapChainSupportDetails_.capabilities.minImageExtent.width,
                                    swapChainSupportDetails_.capabilities.maxImageExtent.width);
    actualExtent.height = std::clamp(actualExtent.height,
                                     swapChainSupportDetails_.capabilities.minImageExtent.height,
                                     swapChainSupportDetails_.capabilities.maxImageExtent.height);

    vkExtent2D_ = actualExtent;

    return actualExtent;
}


void HelloTriangle::createSwapChain() {
    VkSurfaceFormatKHR surfaceFormat = swapSurfaceFormat();
    VkPresentModeKHR presentMode = swapPresentMode();
    VkExtent2D extent = chooseSwapExtent();
    imageCount_ = swapChainSupportDetails_.capabilities.minImageCount + 1;

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = surface_;
    createInfo.minImageCount = imageCount_;
    createInfo.imageFormat = surfaceFormat.format;
    createInfo.imageColorSpace = surfaceFormat.colorSpace;
    createInfo.imageExtent = extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    uint32_t queueFamilyIndices[] = {queueIndices_.graphicsFamily_.value(), queueIndices_.presentFamily_.value()};
    if (queueIndices_.graphicsFamily_ != queueIndices_.presentFamily_) {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices = queueFamilyIndices;
    }else {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        createInfo.queueFamilyIndexCount = 0;
        createInfo.pQueueFamilyIndices = nullptr;
    }
    createInfo.preTransform = swapChainSupportDetails_.capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = presentMode;
    createInfo.clipped = VK_TRUE;
    createInfo.oldSwapchain = VK_NULL_HANDLE;

    if (vkCreateSwapchainKHR(logicalDevice_, &createInfo, nullptr, &swapChain_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create swap chain!");
    }
    //std::cout<<"swap chain created"<<std::endl;
    uint32_t swapChainImageCount;
    vkGetSwapchainImagesKHR(logicalDevice_, swapChain_, &swapChainImageCount, nullptr);
    swapChainImages_.resize(swapChainImageCount);
    vkGetSwapchainImagesKHR(logicalDevice_, swapChain_, &swapChainImageCount, swapChainImages_.data());
    swapChainImageFormat_ = surfaceFormat.format;
    swapChainExtent_ = extent;
}


void HelloTriangle::createImageViews() {
    swapChainImageViews_.resize(swapChainImages_.size());
    for (size_t i = 0; i < swapChainImageViews_.size(); i++) {
        VkImageViewCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        createInfo.image = swapChainImages_[i];
        createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        createInfo.format = swapChainImageFormat_;
        createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;

        createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        createInfo.subresourceRange.baseMipLevel = 0;
        createInfo.subresourceRange.levelCount = 1;
        createInfo.subresourceRange.baseArrayLayer = 0;
        createInfo.subresourceRange.layerCount = 1;

        if (vkCreateImageView(logicalDevice_, &createInfo, nullptr, &swapChainImageViews_[i]) != VK_SUCCESS) {
            throw std::runtime_error("failed to create image views!");
        }
        //std::cout<<"image view created"<<std::endl;
    }
}

static std::vector<char> readFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("failed to open file!");
    }
    size_t fileSize = file.tellg();
    std::vector<char> buffer(fileSize);

    file.seekg(0);
    file.read(buffer.data(), static_cast<long long>(fileSize));
    file.close();
    return buffer;
}

VkShaderModule HelloTriangle::createShaderModule(const std::vector<char> &code) const {
    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = code.size();
    createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());
    VkShaderModule shaderModule;
    if (vkCreateShaderModule(logicalDevice_, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
        throw std::runtime_error("failed to create shader module!");
    }
    return shaderModule;
}


void HelloTriangle::createRenderPass() {
    VkAttachmentDescription colorAttachments{};
    colorAttachments.format = swapChainImageFormat_;
    colorAttachments.samples = VK_SAMPLE_COUNT_1_BIT;
    colorAttachments.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colorAttachments.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colorAttachments.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    colorAttachments.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    colorAttachments.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    colorAttachments.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference colorAttachmentRef{};
    colorAttachmentRef.attachment = 0;
    colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorAttachmentRef;

    VkRenderPassCreateInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    renderPassInfo.attachmentCount = 1;
    renderPassInfo.pAttachments = &colorAttachments;
    renderPassInfo.subpassCount = 1;
    renderPassInfo.pSubpasses = &subpass;

    VkSubpassDependency dependency{};
    dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    dependency.dstSubpass = 0;
    dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.srcAccessMask = 0;
    dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    renderPassInfo.dependencyCount = 1;
    renderPassInfo.pDependencies = &dependency;

    if (vkCreateRenderPass(logicalDevice_, &renderPassInfo, nullptr, &renderPass_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create render pass!");
    }
}


void HelloTriangle::createDescriptorSetLayout() {
    VkDescriptorSetLayoutBinding ubBinding{};
    ubBinding.binding = 0;
    ubBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    ubBinding.descriptorCount = 1;
    ubBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    ubBinding.pImmutableSamplers = nullptr;

    VkDescriptorSetLayoutCreateInfo descriptorSetLayoutInfo{};
    descriptorSetLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    descriptorSetLayoutInfo.bindingCount = 1;
    descriptorSetLayoutInfo.pBindings = &ubBinding;

    VkResult result = vkCreateDescriptorSetLayout(logicalDevice_, &descriptorSetLayoutInfo, nullptr, &descriptorSetLayout_);
    if (result != VK_SUCCESS) {
        throw std::runtime_error("failed to create descriptor set layout!");
    }

}


void HelloTriangle::createGraphicsPipeline() {
    auto vertShaderCode = readFile("C:/Users/delrion/CLionProjects/VK/shaders/vert.spv");
    auto fragShaderCode = readFile("C:/Users/delrion/CLionProjects/VK/shaders/frag.spv");

    VkShaderModule vertShaderModule = createShaderModule(vertShaderCode);
    VkShaderModule fragShaderModule = createShaderModule(fragShaderCode);

    VkPipelineShaderStageCreateInfo vertShaderStageCreateInfo{};
    vertShaderStageCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertShaderStageCreateInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
    vertShaderStageCreateInfo.pName = "main";
    vertShaderStageCreateInfo.module = vertShaderModule;

    VkPipelineShaderStageCreateInfo fragShaderStageCreateInfo{};
    fragShaderStageCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragShaderStageCreateInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    fragShaderStageCreateInfo.module = fragShaderModule;
    fragShaderStageCreateInfo.pName = "main";


    VkPipelineShaderStageCreateInfo shaderStages[] = {vertShaderStageCreateInfo, fragShaderStageCreateInfo};


    std::vector dynamicState{
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR
    };
    VkPipelineDynamicStateCreateInfo dynamicStateCreateInfo{};
    dynamicStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicStateCreateInfo.dynamicStateCount = static_cast<uint32_t>(dynamicState.size());
    dynamicStateCreateInfo.pDynamicStates = dynamicState.data();

    auto bindingDescription = Vertex::getBindingDescription();
    auto attributeDescriptions = Vertex::getAttributeDescriptions();

    VkPipelineVertexInputStateCreateInfo vertexInputStateCreateInfo{};
    vertexInputStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertexInputStateCreateInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size());
    vertexInputStateCreateInfo.pVertexAttributeDescriptions = attributeDescriptions.data();
    vertexInputStateCreateInfo.vertexBindingDescriptionCount = 1;
    vertexInputStateCreateInfo.pVertexBindingDescriptions = &bindingDescription;

    VkPipelineInputAssemblyStateCreateInfo inputAssemblyStateCreateInfo{};
    inputAssemblyStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssemblyStateCreateInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssemblyStateCreateInfo.primitiveRestartEnable = VK_FALSE;

    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(swapChainExtent_.width);
    viewport.height = static_cast<float>(swapChainExtent_.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    VkRect2D scissor{};
    scissor.offset = {0, 0};
    scissor.extent = swapChainExtent_;

    VkPipelineViewportStateCreateInfo viewportStateCreateInfo{};
    viewportStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportStateCreateInfo.viewportCount = 1;
    viewportStateCreateInfo.pViewports = &viewport;
    viewportStateCreateInfo.scissorCount = 1;
    viewportStateCreateInfo.pScissors = &scissor;

    VkPipelineRasterizationStateCreateInfo rasterizerStateCreateInfo{};
    rasterizerStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizerStateCreateInfo.depthClampEnable = VK_FALSE;
    rasterizerStateCreateInfo.lineWidth = 1.0f;
    rasterizerStateCreateInfo.rasterizerDiscardEnable = VK_FALSE;
    rasterizerStateCreateInfo.polygonMode = VK_POLYGON_MODE_FILL;
    rasterizerStateCreateInfo.cullMode = VK_CULL_MODE_BACK_BIT;
    rasterizerStateCreateInfo.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterizerStateCreateInfo.depthBiasEnable = VK_FALSE;
    rasterizerStateCreateInfo.depthBiasConstantFactor = 0.0f;
    rasterizerStateCreateInfo.depthBiasClamp = 0.0f;
    rasterizerStateCreateInfo.depthBiasSlopeFactor = 0.0f;


    VkPipelineMultisampleStateCreateInfo multisampleStateCreateInfo{};
    multisampleStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampleStateCreateInfo.sampleShadingEnable = VK_FALSE;
    multisampleStateCreateInfo.alphaToCoverageEnable = VK_FALSE;
    multisampleStateCreateInfo.alphaToOneEnable = VK_FALSE;
    multisampleStateCreateInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    multisampleStateCreateInfo.minSampleShading = 1.0f;
    multisampleStateCreateInfo.pSampleMask = nullptr;



    VkPipelineColorBlendAttachmentState colorBlendAttachment{};
    colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    colorBlendAttachment.blendEnable = VK_FALSE;
    colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE; // Optional
    colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO; // Optional
    colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD; // Optional
    colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE; // Optional
    colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO; // Optional
    colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD; // Optional
    colorBlendAttachment.blendEnable = VK_TRUE;
    colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;

    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable = VK_FALSE;
    colorBlending.logicOp = VK_LOGIC_OP_COPY;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &colorBlendAttachment;
    colorBlending.blendConstants[0] = 0.0f;
    colorBlending.blendConstants[1] = 0.0f;
    colorBlending.blendConstants[2] = 0.0f;
    colorBlending.blendConstants[3] = 0.0f;

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 1;
    pipelineLayoutInfo.pSetLayouts = &descriptorSetLayout_;
    pipelineLayoutInfo.pushConstantRangeCount = 0;
    pipelineLayoutInfo.pPushConstantRanges = nullptr;

    if (vkCreatePipelineLayout(logicalDevice_, &pipelineLayoutInfo, nullptr, &pipelineLayout_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create pipeline layout!");
    }

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = shaderStages;
    pipelineInfo.pVertexInputState = &vertexInputStateCreateInfo;
    pipelineInfo.pInputAssemblyState = &inputAssemblyStateCreateInfo;
    pipelineInfo.pViewportState = &viewportStateCreateInfo;
    pipelineInfo.pRasterizationState = &rasterizerStateCreateInfo;
    pipelineInfo.pMultisampleState = &multisampleStateCreateInfo;
    pipelineInfo.pDepthStencilState = nullptr; // Optional
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.pDynamicState = &dynamicStateCreateInfo;
    pipelineInfo.layout = pipelineLayout_;
    pipelineInfo.renderPass = renderPass_;
    pipelineInfo.subpass = 0;
    pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
    pipelineInfo.basePipelineIndex = -1;

    if (vkCreateGraphicsPipelines(logicalDevice_, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &graphicsPipeline_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create graphics pipeline!");
    }

    vkDestroyShaderModule(logicalDevice_, vertShaderModule, nullptr);
    vkDestroyShaderModule(logicalDevice_, fragShaderModule, nullptr);
}

void HelloTriangle::createFramebuffers() {
    swapChainFramebuffers_.resize(swapChainImageViews_.size());
    for (size_t i = 0; i < swapChainImageViews_.size(); i++) {
        VkImageView attachments[] = {
            swapChainImageViews_[i]
        };

        VkFramebufferCreateInfo framebufferInfo{};
        framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebufferInfo.renderPass = renderPass_;
        framebufferInfo.attachmentCount = 1;
        framebufferInfo.pAttachments = attachments;
        framebufferInfo.width = swapChainExtent_.width;
        framebufferInfo.height = swapChainExtent_.height;
        framebufferInfo.layers = 1;

        if (vkCreateFramebuffer(logicalDevice_, &framebufferInfo, nullptr, &swapChainFramebuffers_[i]) != VK_SUCCESS) {
            throw std::runtime_error("failed to create framebuffer!");
        }
    }
}


void HelloTriangle::createCommandPools() {
    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = queueIndices_.graphicsFamily_.value();

    if (vkCreateCommandPool(logicalDevice_, &poolInfo, nullptr, &commandPool_) != VK_SUCCESS) {
        throw std::runtime_error("failed to create command pool!");
    }
}

void HelloTriangle::createBuffer(VkDeviceSize deviceSize, VkBufferUsageFlags buffer_usage,
        VkMemoryPropertyFlags memory_property_flags, VkBuffer& buffer, VkDeviceMemory& bufferMemory) {
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.usage = buffer_usage;
    bufferInfo.size = deviceSize;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    VkResult result = vkCreateBuffer(logicalDevice_, &bufferInfo, nullptr, &buffer);
    if (result != VK_SUCCESS) {
        throw std::runtime_error("failed to create vertex buffer!");
    }

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(logicalDevice_, buffer, &memRequirements);
    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = findMemoryType(memRequirements.memoryTypeBits, memory_property_flags);

    if (vkAllocateMemory(logicalDevice_, &allocInfo, nullptr, &bufferMemory) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate vertex buffer memory!");
    }
    vkBindBufferMemory(logicalDevice_, buffer, bufferMemory, 0);
}


uint32_t HelloTriangle::findMemoryType(uint32_t typeBits, VkMemoryPropertyFlags propertyFlags) const {
    VkPhysicalDeviceMemoryProperties memoryProperties;
    vkGetPhysicalDeviceMemoryProperties(physicalDevice_, &memoryProperties);
    for (uint32_t i = 0; i < memoryProperties.memoryTypeCount; i++) {
        if (typeBits & 1 << i && (memoryProperties.memoryTypes[i].propertyFlags & propertyFlags) == propertyFlags) {
            return i;
        }
    }
    throw std::runtime_error("failed to find a suitable memory type!");
}


void HelloTriangle::createVertexBuffer() {
    VkDeviceSize deviceSize = sizeof(vertices_[0]) * vertices_.size();

    VkBuffer stagingBuffer{};
    VkDeviceMemory stagingBufferMemory{};
    createBuffer(deviceSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
        | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

    void* data;
    vkMapMemory(logicalDevice_, stagingBufferMemory, 0, deviceSize, 0, &data);
    memcpy(data, vertices_.data(), deviceSize);
    vkUnmapMemory(logicalDevice_, stagingBufferMemory);

    createBuffer(deviceSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, vertexBuffer_, vertexBufferMemory_);

    copyBuffer(stagingBuffer, vertexBuffer_, deviceSize);
    vkDestroyBuffer(logicalDevice_, stagingBuffer, nullptr);
    vkFreeMemory(logicalDevice_, stagingBufferMemory, nullptr);
}

void HelloTriangle::createIndexBuffer() {
    VkDeviceSize deviceSize = sizeof(indices_[0]) * indices_.size();
    VkBuffer stagingBuffer{};
    VkDeviceMemory stagingBufferMemory{};
    createBuffer(deviceSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
        | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, stagingBuffer, stagingBufferMemory);

    void* data;
    vkMapMemory(logicalDevice_, stagingBufferMemory, 0, deviceSize, 0, &data);
    memcpy(data, indices_.data(), deviceSize);
    vkUnmapMemory(logicalDevice_, stagingBufferMemory);

    createBuffer(deviceSize, VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        indexBuffer_, indexBufferMemory_);

    copyBuffer(stagingBuffer, indexBuffer_, deviceSize);
    vkDestroyBuffer(logicalDevice_, stagingBuffer, nullptr);
    vkFreeMemory(logicalDevice_, stagingBufferMemory, nullptr);
}


void HelloTriangle::createUniformBuffers() {
    VkDeviceSize deviceSize = sizeof(vertices_[0]) * vertices_.size();

    uniformBuffers_.resize(MAX_FRAMES_IN_FLIGHT);
    uniformBufferMemory_.resize(MAX_FRAMES_IN_FLIGHT);
    uniformBufferMapped_.resize(MAX_FRAMES_IN_FLIGHT);
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        createBuffer(deviceSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT
            | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, uniformBuffers_[i], uniformBufferMemory_[i]);

        vkMapMemory(logicalDevice_, uniformBufferMemory_[i], 0, deviceSize, 0, &uniformBufferMapped_[i]);
    }
}


void HelloTriangle::updateUniformBuffer(uint32_t currentImage) {
    static auto startTime = std::chrono::high_resolution_clock::now();
    auto currentTime = std::chrono::high_resolution_clock::now();

    float time = std::chrono::duration<float>(currentTime - startTime).count();

    UniformBufferObject uniform_buffer_object{};
    uniform_buffer_object.model = glm::rotate(glm::mat4(1.0f), time*glm::radians(90.0f    ), glm::vec3(0.0f, 0.0f, 1.0f));
    uniform_buffer_object.view = glm::lookAt(glm::vec3(2.0f, 2.0f, 2.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    uniform_buffer_object.proj = glm::perspective(glm::radians(45.0f), static_cast<float>(swapChainExtent_.width)/static_cast<float>(swapChainExtent_.height), 0.1f, 10.0f);
    uniform_buffer_object.proj[1][1] *= -1;

    memcpy(uniformBufferMapped_[currentImage], &uniform_buffer_object, sizeof(uniform_buffer_object));
}


void HelloTriangle::createDescriptorPool() {
    VkDescriptorPoolSize descriptorPoolSize{};
    descriptorPoolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    descriptorPoolSize.descriptorCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);

    VkDescriptorPoolCreateInfo descriptorPoolInfo{};
    descriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    descriptorPoolInfo.flags = 0;
    descriptorPoolInfo.poolSizeCount = 1;
    descriptorPoolInfo.pPoolSizes = &descriptorPoolSize;
    descriptorPoolInfo.maxSets = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);

    VkResult result = vkCreateDescriptorPool(logicalDevice_, &descriptorPoolInfo, nullptr, &descriptorPool_);
    if (result != VK_SUCCESS) {
        throw std::runtime_error("failed to create descriptor pool!");
    }

}


void HelloTriangle::createDescriptorSets() {
    std::vector descriptorSetLayouts(MAX_FRAMES_IN_FLIGHT, descriptorSetLayout_);

    VkDescriptorSetAllocateInfo descriptorSetAllocateInfo{};
    descriptorSetAllocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    descriptorSetAllocateInfo.descriptorPool = descriptorPool_;
    descriptorSetAllocateInfo.descriptorSetCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);
    descriptorSetAllocateInfo.pSetLayouts = descriptorSetLayouts.data();

    descriptorSets_.resize(MAX_FRAMES_IN_FLIGHT);
    VkResult result = vkAllocateDescriptorSets(logicalDevice_, &descriptorSetAllocateInfo, descriptorSets_.data());
    if (result != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate descriptor sets!");
    }

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        VkDescriptorBufferInfo descriptorBufferInfo{};
        descriptorBufferInfo.buffer = uniformBuffers_[i];
        descriptorBufferInfo.range = sizeof(uniformBufferMapped_[i]);
        descriptorBufferInfo.offset = 0;

        VkWriteDescriptorSet descriptorWrite{};
        descriptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptorWrite.dstSet = descriptorSets_[i];
        descriptorWrite.dstBinding = 0;
        descriptorWrite.dstArrayElement = 0;
        descriptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        descriptorWrite.descriptorCount = 1;
        descriptorWrite.pBufferInfo = &descriptorBufferInfo;
        descriptorWrite.pImageInfo = nullptr;
        descriptorWrite.pTexelBufferView = nullptr;

        vkUpdateDescriptorSets(logicalDevice_, 1, &descriptorWrite, 0, nullptr);
    }
}


void HelloTriangle::copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size) {
    VkCommandBufferAllocateInfo cmdBufferAllocateInfo{};
    cmdBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    cmdBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cmdBufferAllocateInfo.commandPool = commandPool_;
    cmdBufferAllocateInfo.commandBufferCount=1;

    VkCommandBuffer commandBuffer;
    vkAllocateCommandBuffers(logicalDevice_, &cmdBufferAllocateInfo, &commandBuffer);

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(commandBuffer, &beginInfo);

    VkBufferCopy copyRegion{};
    copyRegion.srcOffset = 0;
    copyRegion.dstOffset = 0;
    copyRegion.size = size;
    vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

    vkEndCommandBuffer(commandBuffer);

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &commandBuffer;

    vkQueueSubmit(graphicsQueue_, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(graphicsQueue_);
    vkFreeCommandBuffers(logicalDevice_, commandPool_, 1, &commandBuffer);
}



void HelloTriangle::createCommandBuffers() {
    commandBuffers_.resize(MAX_FRAMES_IN_FLIGHT);
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool = commandPool_;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers_.size());

    if (vkAllocateCommandBuffers(logicalDevice_, &allocInfo, commandBuffers_.data()) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate command buffers!");
    }
}


void HelloTriangle::recordCommandBuffers(uint32_t currentFrame, uint32_t imageIndex) const {
    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    beginInfo.pInheritanceInfo = nullptr; // Optional

    if (vkBeginCommandBuffer(commandBuffers_[currentFrame], &beginInfo) != VK_SUCCESS) {
        throw std::runtime_error("failed to begin recording command buffer!");
    }

    VkRenderPassBeginInfo renderPassInfo{};
    renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    renderPassInfo.renderPass = renderPass_;
    renderPassInfo.framebuffer = swapChainFramebuffers_[imageIndex];
    renderPassInfo.renderArea.offset = {0, 0};
    renderPassInfo.renderArea.extent = swapChainExtent_;

    VkClearValue clearColor = {{{0.0f, 0.0f, 0.0f, 1.0f}}};
    renderPassInfo.clearValueCount = 1;
    renderPassInfo.pClearValues = &clearColor;

    vkCmdBeginRenderPass(commandBuffers_[currentFrame], &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
    vkCmdBindPipeline(commandBuffers_[currentFrame], VK_PIPELINE_BIND_POINT_GRAPHICS, graphicsPipeline_);

    VkBuffer vertexBuffer[] = {vertexBuffer_};
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(commandBuffers_[currentFrame], 0, 1, vertexBuffer, offsets);
    vkCmdBindIndexBuffer(commandBuffers_[currentFrame], indexBuffer_, 0, VK_INDEX_TYPE_UINT16);

    VkViewport viewport{};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(swapChainExtent_.width);
    viewport.height = static_cast<float>(swapChainExtent_.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    vkCmdSetViewport(commandBuffers_[currentFrame], 0, 1, &viewport);

    VkRect2D scissor{};
    scissor.offset = {0, 0};
    scissor.extent = swapChainExtent_;
    vkCmdSetScissor(commandBuffers_[currentFrame], 0, 1, &scissor);

    vkCmdBindDescriptorSets(commandBuffers_[currentFrame], VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout_, 0, 1, &descriptorSets_[currentFrame], 0, nullptr);

    vkCmdDrawIndexed(commandBuffers_[currentFrame], static_cast<uint32_t>(indices_.size()), 1, 0, 0, 0);

    vkCmdEndRenderPass(commandBuffers_[currentFrame]);

    if (vkEndCommandBuffer(commandBuffers_[currentFrame]) != VK_SUCCESS) {
        throw std::runtime_error("failed to record command buffer!");
    }
}




void HelloTriangle::drawFrame() {
    // 1) Wait + reset the fence for this frame
    vkWaitForFences(logicalDevice_, 1, &inFlightFences_[currentFrame_], VK_TRUE, UINT64_MAX);

    // 2) Acquire image -> imageIndex, signaling the per-frame acquire semaphore
    uint32_t imageIndex = 0;
    VkResult acq = vkAcquireNextImageKHR(
        logicalDevice_, swapChain_, UINT64_MAX,
        imageAvailableSemaphores_[currentFrame_], VK_NULL_HANDLE, &imageIndex);
    if (acq == VK_ERROR_OUT_OF_DATE_KHR) {
        recreateSwapChain();
        return;
    }
    if (acq != VK_SUCCESS && acq != VK_SUBOPTIMAL_KHR) {
        throw std::runtime_error("failed to acquire swap chain image!");
    }
    vkResetFences(logicalDevice_, 1, &inFlightFences_[currentFrame_]);

    if (imagesInFlight_[imageIndex] != VK_NULL_HANDLE) {
        vkWaitForFences(logicalDevice_, 1, &imagesInFlight_[imageIndex], VK_TRUE, UINT64_MAX);
    }

    imagesInFlight_[imageIndex] = inFlightFences_[currentFrame_];

    vkResetCommandBuffer(commandBuffers_[currentFrame_], 0);
    recordCommandBuffers(currentFrame_, imageIndex);

    VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
    VkSemaphore waitSemaphores[]   = { imageAvailableSemaphores_[currentFrame_] };
    VkSemaphore signalSemaphores[] = { renderFinishedSemaphores_[imageIndex] }; // <-- per-image

    updateUniformBuffer(currentFrame_);

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.waitSemaphoreCount   = 1;
    submitInfo.pWaitSemaphores      = waitSemaphores;
    submitInfo.pWaitDstStageMask    = waitStages;
    submitInfo.commandBufferCount   = 1;
    submitInfo.pCommandBuffers      = &commandBuffers_[currentFrame_];
    submitInfo.signalSemaphoreCount = 1;
    submitInfo.pSignalSemaphores    = signalSemaphores;

    if (vkQueueSubmit(graphicsQueue_, 1, &submitInfo, inFlightFences_[currentFrame_]) != VK_SUCCESS) {
        throw std::runtime_error("failed to submit draw command buffer!");
    }

    // 6) Present: wait on **the same per-image** semaphore we signaled
    VkPresentInfoKHR presentInfo{};
    presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentInfo.waitSemaphoreCount = 1;
    presentInfo.pWaitSemaphores    = &renderFinishedSemaphores_[imageIndex]; // <-- match submit
    VkSwapchainKHR swapChains[] = { swapChain_ };
    presentInfo.swapchainCount  = 1;
    presentInfo.pSwapchains     = swapChains;
    presentInfo.pImageIndices   = &imageIndex;

    VkResult pres = vkQueuePresentKHR(presentQueue_, &presentInfo);
    if (pres == VK_ERROR_OUT_OF_DATE_KHR || pres == VK_SUBOPTIMAL_KHR) {
        frameBufferResized_=false;
        recreateSwapChain();
    }else if (pres != VK_SUCCESS){
        throw std::runtime_error("failed to present swap chain!");
    }


    currentFrame_ = (currentFrame_ + 1) % MAX_FRAMES_IN_FLIGHT;
}



void HelloTriangle::createSyncObjects() {
    imageAvailableSemaphores_.resize(MAX_FRAMES_IN_FLIGHT);
    inFlightFences_.resize(MAX_FRAMES_IN_FLIGHT);

    // Size renderFinished **to the number of swapchain images**, not frames-in-flight
    const auto imageCount = static_cast<uint32_t>(swapChainImageViews_.size());
    renderFinishedSemaphores_.resize(imageCount);

    VkSemaphoreCreateInfo semaphoreInfo{};
    semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo fenceInfo{};
    fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        if (vkCreateSemaphore(logicalDevice_, &semaphoreInfo, nullptr, &imageAvailableSemaphores_[i]) != VK_SUCCESS ||
            vkCreateFence    (logicalDevice_, &fenceInfo,     nullptr, &inFlightFences_[i])            != VK_SUCCESS) {
            throw std::runtime_error("failed to create per-frame sync objects!");
            }
    }

    for (uint32_t i = 0; i < imageCount; ++i) {
        if (vkCreateSemaphore(logicalDevice_, &semaphoreInfo, nullptr, &renderFinishedSemaphores_[i]) != VK_SUCCESS) {
            throw std::runtime_error("failed to create per-image renderFinished semaphore!");
        }
    }

    imagesInFlight_.assign(imageCount, VK_NULL_HANDLE);
}


bool HelloTriangle::isMinimized() const {
    int w, h;
    glfwGetFramebufferSize(window_, &w, &h);
    return (w == 0 || h == 0) ||
           glfwGetWindowAttrib(window_, GLFW_ICONIFIED) ||
           !glfwGetWindowAttrib(window_, GLFW_VISIBLE);
}


void HelloTriangle::mainLoop() {
    while (!glfwWindowShouldClose(window_)) {

        if (isMinimized()) {

            glfwWaitEvents();
            continue;
        }

        glfwPollEvents();

        if (frameBufferResized_) {
            vkDeviceWaitIdle(logicalDevice_);
            recreateSwapChain();
            frameBufferResized_ = false;
        }

        drawFrame();
    }

    vkDeviceWaitIdle(logicalDevice_);
}



void HelloTriangle::recreateSwapChain() {
    int width =0, height=0;
    glfwGetFramebufferSize(window_, &width, &height);
    if (width == 0 || height == 0) {
        glfwGetWindowSize(window_, &width, &height);
        std::cout << "Window size is "<<width<<" x "<<height<<" entering glfwWaitEvents"<<std::endl;
        glfwWaitEvents();
        std::cout<<"glfwWaitEvents exited"<<std::endl;
    }
    //std::cout<<"swapchain recreated"<<std::endl;
    vkDeviceWaitIdle(logicalDevice_);
    cleanupSwapChain();

    createSwapChain();
    createImageViews();
    createFramebuffers();
}


void HelloTriangle::cleanupSwapChain() const{
    for (const auto frameBuffer : swapChainFramebuffers_) {
        vkDestroyFramebuffer(logicalDevice_, frameBuffer, nullptr);
    }

    for (auto &imageView : swapChainImageViews_) {
        vkDestroyImageView(logicalDevice_, imageView, nullptr);
    }

    vkDestroySwapchainKHR(logicalDevice_, swapChain_, nullptr);
}

void HelloTriangle::cleanup() const {
    cleanupSwapChain();
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; ++i) {
        vkDestroyBuffer(logicalDevice_, uniformBuffers_[i], nullptr);
        vkFreeMemory(logicalDevice_, uniformBufferMemory_[i], nullptr);
    }
    vkDestroyDescriptorPool(logicalDevice_, descriptorPool_, nullptr);
    vkDestroyDescriptorSetLayout(logicalDevice_, descriptorSetLayout_, nullptr);
    vkDestroyBuffer(logicalDevice_, indexBuffer_, nullptr);
    vkFreeMemory(logicalDevice_, indexBufferMemory_, nullptr);
    vkDestroyBuffer(logicalDevice_, vertexBuffer_, nullptr);
    vkFreeMemory(logicalDevice_, vertexBufferMemory_, nullptr);
    for (VkSemaphore s : renderFinishedSemaphores_) {
        if (s) vkDestroySemaphore(logicalDevice_, s, nullptr);
    }

    for (VkSemaphore s : imageAvailableSemaphores_) {
        if (s) vkDestroySemaphore(logicalDevice_, s, nullptr);
    }
    for (VkFence f : inFlightFences_) {
        if (f) vkDestroyFence(logicalDevice_, f, nullptr);
    }


    vkDestroyCommandPool(logicalDevice_, commandPool_, nullptr);

    vkDestroyPipeline(logicalDevice_, graphicsPipeline_, nullptr);

    vkDestroyPipelineLayout(logicalDevice_, pipelineLayout_, nullptr);

    vkDestroyRenderPass(logicalDevice_, renderPass_, nullptr);

    vkDestroyDevice(logicalDevice_, nullptr);

    vkDestroySurfaceKHR(instance_, surface_, nullptr);

    vkDestroyInstance(instance_, nullptr);

    glfwDestroyWindow(window_);

    glfwTerminate();
}
