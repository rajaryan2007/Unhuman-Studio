#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include "GPU/Vulkan/VulkanTexture.h"
#include "Renderer/Texture.h"

namespace UHE
{
class VulkanTexture2D final : public Texture2D
{
public:
    VulkanTexture2D(const std::string& path);
    VulkanTexture2D(uint32_t width, uint32_t height);
    VulkanTexture2D(const void* data, size_t size);
    ~VulkanTexture2D() override;

    uint32_t GetWidth() const override { return m_Width; }
    uint32_t GetHeight() const override { return m_Height; }

    void Bind(uint32_t slot = 0) const override {}
    void* GetImGuiTextureID() override;
    RHI::TextureHandle GetTextureHandle() const override
    {
        return reinterpret_cast<RHI::TextureHandle>(m_VulkanTexture.get());
    }
    uint32_t GetTextureIndex() const override { return m_VulkanTexture ? m_VulkanTexture->GetTextureIndex() : 0; }

    bool operator==(const Texture& other) const override { return this == &other; }

private:
    uint32_t m_Width = 0;
    uint32_t m_Height = 0;
    std::shared_ptr<RHI::VULKAN::VulkanTexture> m_VulkanTexture;
};
} // namespace UHE
