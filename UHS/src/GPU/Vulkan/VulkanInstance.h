#pragma once

#include <vulkan/vulkan_raii.hpp>
#include <vector>

namespace UHE::RHI::VULKAN
{
class VulkanInstance
{
public:
    VulkanInstance();
    VulkanInstance(const VulkanInstance&) = delete;
    VulkanInstance& operator=(const VulkanInstance&) = delete;

    void initialize(const std::vector<const char*>& requiredSurfaceExtensions);

    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity,
                                                          VkDebugUtilsMessageTypeFlagsEXT type,
                                                          const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                                                          void*);

    void cleanup();
    [[nodiscard]] inline vk::raii::Instance& getInstance() { return m_instance; }

private:
    vk::raii::Context m_context;
    vk::raii::Instance m_instance = nullptr;
    vk::raii::DebugUtilsMessengerEXT m_debugMessenger = nullptr;
};
} // namespace UHE::RHI::VULKAN
