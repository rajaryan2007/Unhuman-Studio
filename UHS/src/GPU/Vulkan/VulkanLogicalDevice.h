#pragma once
#include <cstdint>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan_raii.hpp>
#include <functional>

namespace UHE::RHI::VULKAN
{
class VulkanPhysicalDevice;
class VulkanInstance;

class VulkanLogicalDevice
{
public:
    VulkanLogicalDevice() = default;
    VulkanLogicalDevice(const VulkanLogicalDevice&) = delete;
    VulkanLogicalDevice& operator=(const VulkanLogicalDevice&) = delete;

    void initialize(VulkanPhysicalDevice& physicalDevice, VkSurfaceKHR surface, VulkanInstance& instance);
    void CreateSurface(VulkanInstance& instance, std::function<void*(void*)> surfaceCallback);

    void cleanup();

    VmaAllocator& getAllocator() { return m_allocator; };

    [[nodiscard]] inline vk::raii::Device& getLogicalDevice() { return m_logicalDevice; }
    [[nodiscard]] uint32_t getGraphicsQueueFamilyIndex() const { return m_graphicsQueueFamilyIndex; }
    [[nodiscard]] inline vk::raii::Queue& getGraphicsQueue() { return m_graphicsQueue; }
    [[nodiscard]] inline vk::SurfaceKHR& getSurface() { return surface; }

private:
    uint32_t m_graphicsQueueFamilyIndex{0};
    vk::raii::Device m_logicalDevice = nullptr;
    vk::raii::Queue m_graphicsQueue = nullptr;
    vk::SurfaceKHR surface = nullptr;
    VmaAllocator m_allocator = nullptr;

    std::vector<const char*> requiredDeviceExtension = {
        vk::KHRSwapchainExtensionName,           vk::KHRSpirv14ExtensionName,
        vk::KHRSynchronization2ExtensionName,    vk::KHRCreateRenderpass2ExtensionName,
        vk::KHRShaderFloatControlsExtensionName, vk::KHRDynamicRenderingExtensionName};
};
} // namespace UHE::RHI::VULKAN
