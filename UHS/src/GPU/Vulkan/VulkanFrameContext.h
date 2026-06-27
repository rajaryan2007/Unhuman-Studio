#pragma once
#include <cstdint>
#include <vulkan/vulkan_raii.hpp>
#include "GPU/Vulkan/VulkanCommandBuffer.h"
#include "GPU/Vulkan/VulkanCommandPool.h"
#include "GPU/RHI/DeletionQueue.h"

namespace UHE::RHI::VULKAN
{

class VulkanFrameContext
{
public:
    VulkanFrameContext() = default;

    void Init(vk::raii::Device& device, uint32_t queueFamilyIndex);

    void Cleanup();

    inline VulkanCommandBuffer& GetCommandBuffer() { return commandBuffer; }
    inline vk::raii::Semaphore& GetimageAvailableSemaphore() { return imageAvailableSemaphore; }
    inline vk::raii::Fence& GetInFlightFence() { return inFlightFence; }
    inline DeletionQueue& GetDeletionQueue() { return deletionQueue; }

private:
    VulkanCommandPool commandPool;
    VulkanCommandBuffer commandBuffer;
    vk::raii::Semaphore imageAvailableSemaphore = nullptr;
    vk::raii::Fence inFlightFence = nullptr;

    // Deferred resource destruction queue per-frame
    DeletionQueue deletionQueue;
};

} // namespace UHE::RHI::VULKAN
