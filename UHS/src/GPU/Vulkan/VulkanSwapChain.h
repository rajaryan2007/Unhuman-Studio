#pragma once
#include <cstdint>
#include <vulkan/vulkan_raii.hpp>
#include "GPU/RHI/RHISwapChain.h"

namespace UHE::RHI::VULKAN
{
class  VulkanSwapChain final : RHISwapChain
{
public:
    VulkanSwapChain() = default;
    VulkanSwapChain(const VulkanSwapChain&) = delete;
    VulkanSwapChain& operator=(const VulkanSwapChain&) = delete;
    void createSwapChain(vk::raii::Device& device, vk::raii::PhysicalDevice& physicalDevice,
                         vk::SurfaceKHR& surface, uint32_t width, uint32_t height);

    void cleanupSwapChain();

    void AcquireNextImage() override;
    void Present() override;
    void ResizeSwapchain(uint32_t width, uint32_t height) override;
    TextureHandle GetSwapchainImage() override;
    TextureFormat GetSwapchainFormat() override;

    inline vk::raii::SwapchainKHR& GetSwapchain() { return swapChain; }
    inline const std::vector<vk::Image>& GetImages() const { return swapChainImages; }

    inline vk::raii::ImageView& GetImageView(uint32_t index) { return swapChainImageViews[index]; }
    inline const vk::Extent2D& GetExtent() const { return swapChainExtent; }
    inline vk::SurfaceFormatKHR& GetSurfaceFormat() { return swapChainSurfaceFormat; }

private:
    vk::Extent2D chooseSwapExtent(const vk::SurfaceCapabilitiesKHR& capabilities, uint32_t width, uint32_t height);

    uint32_t chooseSwapMinImageCount(vk::SurfaceCapabilitiesKHR const& surfaceCapablities);

    vk::SurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<vk::SurfaceFormatKHR>& availableFormats);

    vk::PresentModeKHR chooseSwapPresentMode(const std::vector<vk::PresentModeKHR>& availablePresentModes);
private:
    vk::raii::SwapchainKHR swapChain = nullptr;
    std::vector<vk::Image> swapChainImages;
    vk::SurfaceFormatKHR swapChainSurfaceFormat;
    vk::Extent2D swapChainExtent;
    std::vector<vk::raii::ImageView> swapChainImageViews;
    vk::raii::Sampler textureSampler = nullptr;
    vk::raii::ImageView textureImageView = nullptr;
};

} // namespace UHE::RHI::VULKAN
