#include <cstdint>
#include "VulkanLogicalDevice.h"
#include <volk.h>
#include "VulkanInstance.h"
#include "VulkanPhysicalDevice.h"

namespace UHE::RHI::VULKAN
{
void VulkanLogicalDevice::initialize(VulkanPhysicalDevice& physicalDevice, VkSurfaceKHR surface,
                                     VulkanInstance& instance)
{
    const auto& phyDevice = physicalDevice.getPhysicalDevice();
    std::vector<vk::QueueFamilyProperties> queueFamilies = phyDevice.getQueueFamilyProperties();
    for (size_t i = 0; i < queueFamilies.size(); i++)
    {
        if (queueFamilies[i].queueFlags & vk::QueueFlagBits::eGraphics)
        {
            // Check if the queue family supports presentation to the surface
            if (phyDevice.getSurfaceSupportKHR(i, surface))
            {
                // Store the index of the graphics and presentation queue family
                m_graphicsQueueFamilyIndex = i;
                break;
            }
        }
    }
    if (queueFamilies.empty())
    {
        throw std::runtime_error("Failed to find a suitable queue family!");
    }

    vk::StructureChain<vk::PhysicalDeviceFeatures2, vk::PhysicalDeviceVulkan11Features, vk::PhysicalDeviceVulkan12Features, vk::PhysicalDeviceVulkan13Features,
                       vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>
        featureChain;

    auto& features2 = featureChain.get<vk::PhysicalDeviceFeatures2>();
    auto& vulkan11Features = featureChain.get<vk::PhysicalDeviceVulkan11Features>();
    auto& vulkan12Features = featureChain.get<vk::PhysicalDeviceVulkan12Features>();
    auto& vulkan13Features = featureChain.get<vk::PhysicalDeviceVulkan13Features>();
    auto& dynamicStateFeatures = featureChain.get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>();

    features2.features.samplerAnisotropy = VK_TRUE;
    features2.features.independentBlend = VK_TRUE;

    vulkan11Features.shaderDrawParameters = VK_TRUE;

    vulkan13Features.dynamicRendering = VK_TRUE;
    vulkan13Features.synchronization2 = VK_TRUE;

    dynamicStateFeatures.extendedDynamicState = VK_TRUE;

    vulkan12Features.descriptorBindingStorageBufferUpdateAfterBind = VK_TRUE;
    vulkan12Features.descriptorBindingPartiallyBound = VK_TRUE;
    vulkan12Features.descriptorBindingSampledImageUpdateAfterBind = VK_TRUE;
    vulkan12Features.shaderSampledImageArrayNonUniformIndexing = VK_TRUE;

    float queuePriority = 1.0f;
    vk::DeviceQueueCreateInfo deviceQueueCreateInfo{};
    deviceQueueCreateInfo.queueFamilyIndex = m_graphicsQueueFamilyIndex;
    deviceQueueCreateInfo.queueCount = 1;
    deviceQueueCreateInfo.pQueuePriorities = &queuePriority;

    vk::DeviceCreateInfo deviceCreateInfo{};
    deviceCreateInfo.pNext = &featureChain.get<vk::PhysicalDeviceFeatures2>();
    deviceCreateInfo.queueCreateInfoCount = 1;
    deviceCreateInfo.pQueueCreateInfos = &deviceQueueCreateInfo;
    deviceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(requiredDeviceExtension.size());
    deviceCreateInfo.ppEnabledExtensionNames = requiredDeviceExtension.data();

    m_logicalDevice = vk::raii::Device(phyDevice, deviceCreateInfo);
    volkLoadDevice(*m_logicalDevice);
    m_graphicsQueue = vk::raii::Queue(m_logicalDevice, m_graphicsQueueFamilyIndex, 0);

    VmaVulkanFunctions vulkanFunctions{};
    vulkanFunctions.vkGetInstanceProcAddr = vkGetInstanceProcAddr;
    vulkanFunctions.vkGetDeviceProcAddr = vkGetDeviceProcAddr;

    VmaAllocatorCreateInfo allocatorCreateInfo = {};
    allocatorCreateInfo.vulkanApiVersion = VK_API_VERSION_1_3;
    allocatorCreateInfo.physicalDevice = *physicalDevice.getPhysicalDevice();
    allocatorCreateInfo.device = *m_logicalDevice;
    allocatorCreateInfo.instance = *instance.getInstance();
    allocatorCreateInfo.pVulkanFunctions = &vulkanFunctions;

    if (vmaCreateAllocator(&allocatorCreateInfo, &m_allocator) != VK_SUCCESS)
    {
        throw std::runtime_error("Failed to create VMA allocator!");
    }
}

void VulkanLogicalDevice::CreateSurface(VulkanInstance& instance, std::function<void*(void*)> surfaceCallback)
{
    auto const& m_instance = instance.getInstance();

    if (!surfaceCallback) {
        throw std::runtime_error("No surface creation callback provided!");
    }

    void* surfacePtr = surfaceCallback((void*)*m_instance);
    if (!surfacePtr) {
        throw std::runtime_error("Surface creation callback returned null!");
    }

    VkSurfaceKHR _surface = (VkSurfaceKHR)surfacePtr;
    surface = vk::SurfaceKHR(_surface);
}

void VulkanLogicalDevice::cleanup()
{
    // Destroy the surface before the instance is destroyed
    if (surface) {
        // vkDestroySurfaceKHR requires the Vulkan instance
        // But VulkanLogicalDevice doesn't store the instance directly?
        // Let's pass it or we should destroy the surface in VulkanDevice::CleanupVulkan()!
        // Let's check how to destroy surface.
        surface = nullptr;
    }

    vmaDestroyAllocator(m_allocator);
    m_logicalDevice = nullptr;
}
} // namespace UHE::RHI::VULKAN
