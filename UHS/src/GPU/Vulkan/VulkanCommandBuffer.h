#pragma once
#include <cstdint>
#include <vulkan/vulkan_raii.hpp>
#include "GPU/Vulkan/VulkanSwapChain.h"
#include "GPU/RHI/RHICommadBuffer.h"
// #include "VulkanCommandPool.h"

namespace UHE::RHI::VULKAN
{
class VulkanDevice;
class VulkanCommandPool;
class VulkanDescriptorManager;

class VulkanCommandBuffer final : public RHICommandBuffer
{
public:
    VulkanCommandBuffer() = default;
    ~VulkanCommandBuffer() override = default;

    VulkanCommandBuffer(const VulkanCommandBuffer&) = delete;
    VulkanCommandBuffer& operator=(const VulkanCommandBuffer&) = delete;

    VulkanCommandBuffer(VulkanCommandBuffer&&) = default;
    VulkanCommandBuffer& operator=(VulkanCommandBuffer&&) = default;

    // ─── Internal Vulkan-specific methods ───────────────────────
    void Allocate(const vk::raii::Device& device, VulkanCommandPool& pool, bool isPrimary = true);
    void Free();
    void BeginCommandBuffer(vk::CommandBufferUsageFlags flags = {});
    void Reset(vk::CommandBufferUsageFlags flags = {});
    void EndCommandBuffer();

    inline const vk::raii::CommandBuffer& GetHandle() const { return m_CommandBuffer; }
    inline vk::raii::CommandBuffer& GetHandle() { return m_CommandBuffer; }

    // ─── RHICommandBuffer overrides ─────────────────────────────
    void Begin() override;
    void End() override;

    // ─── Render Pass ───
    void BeginRenderPass(const RenderPassDesc& desc) override;
    void EndRenderPass() override;

    // ─── Pipeline & State Bindings ───
    void BindPipeline(PipelineHandle handle) override;
    void BindVertexBuffer(BufferHandle handle, uint64_t offset = 0) override;
    void BindIndexBuffer(BufferHandle handle, uint64_t offset = 0) override;
    void BindTexture(uint32_t slot, TextureHandle handle) override;

    // ─── Dynamic States ───
    void SetViewport(float x, float y, float width, float height) override;
    void SetScissor(int32_t x, int32_t y, uint32_t width, uint32_t height) override;

    // ─── Inline Data Paths ───
    void PushConstants(ShaderStage stage, const void* data, uint32_t size, uint32_t offset = 0) override;
    void UpdateBuffer(BufferHandle handle, const void* data, uint64_t size, uint64_t offset = 0) override;
    void UpdateTexture(TextureHandle handle, const void* data, uint64_t size) override;

    // ─── Action Commands ───
    void Draw(uint32_t vertexCount, uint32_t firstVertex = 0) override;
    void DrawIndexed(uint32_t indexCount, uint32_t firstIndex = 0, int32_t vertexOffset = 0) override;

    void SetContext(VulkanDevice* device, VulkanDescriptorManager* descriptorManager)
    {
        m_VulkanDevice = device;
        m_DescriptorManager = descriptorManager;
    }

private:
    VulkanDevice* m_VulkanDevice = nullptr;
    VulkanDescriptorManager* m_DescriptorManager = nullptr;
    vk::PipelineLayout m_CurrentPipelineLayout = nullptr;
    RenderPassDesc m_CurrentRenderPassDesc;
    vk::raii::CommandBuffer m_CommandBuffer{nullptr};
};
} // namespace UHE::RHI::VULKAN
