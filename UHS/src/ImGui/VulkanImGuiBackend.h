#pragma once
#include <memory>
#include <vulkan/vulkan_raii.hpp>
#include "ImGui/ImGuiLayer.h"
namespace UHE::RHI::VULKAN
{
class VulkanDevice;

class VulkanImGuiLayer final : public ImGuiLayer
{
public:
    VulkanImGuiLayer(VulkanDevice* device, void* windowHandle);
    ~VulkanImGuiLayer() override = default;

    void OnAttach() override;
    void OnDetach() override;
    void Begin() override;
    void End() override;

private:
    VulkanDevice* m_Device;
    void* m_WindowHandle;
    std::unique_ptr<vk::raii::DescriptorPool> m_DescriptorPool;
};
} // namespace UHE::RHI::VULKAN
