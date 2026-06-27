#include <cstdint>
#include "VulkanTexture2D.h"
#include "GPU/Vulkan/VulkanTexture.h"
#include "Renderer/Renderer.h"
#include "GPU/Vulkan/VulkanDevice.h"
#include "Core/Log.h"

#include <stb_image.h>

namespace UHE {

    VulkanTexture2D::VulkanTexture2D(const std::string& path)
    {
        int width, height, channels;
        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = stbi_load(path.c_str(), &width, &height, &channels, 4);

        if (data)
        {
            m_Width = width;
            m_Height = height;

            m_VulkanTexture = std::make_shared<RHI::VULKAN::VulkanTexture>();
            auto& rhiDevice = Renderer::GetDevice();
            auto* vulkanDevice = static_cast<RHI::VULKAN::VulkanDevice*>(&rhiDevice);

            size_t dataSize = m_Width * m_Height * 4;
            m_VulkanTexture->CreateTexture(*vulkanDevice, data, m_Width, m_Height, dataSize);

            stbi_image_free(data);
        }
        else
        {
            UHE_CORE_ERROR("Failed to load image: {0}", path);
        }
    }

    VulkanTexture2D::VulkanTexture2D(const void* inData, size_t size)
    {
        int width, height, channels;
        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = stbi_load_from_memory(static_cast<const stbi_uc*>(inData), size, &width, &height, &channels, 4);

        if (data)
        {
            m_Width = width;
            m_Height = height;

            m_VulkanTexture = std::make_shared<RHI::VULKAN::VulkanTexture>();
            auto& rhiDevice = Renderer::GetDevice();
            auto* vulkanDevice = static_cast<RHI::VULKAN::VulkanDevice*>(&rhiDevice);

            size_t dataSize = m_Width * m_Height * 4;
            m_VulkanTexture->CreateTexture(*vulkanDevice, data, m_Width, m_Height, dataSize);

            stbi_image_free(data);
        }
        else
        {
            UHE_CORE_ERROR("Failed to load image from memory!");
        }
    }

    VulkanTexture2D::VulkanTexture2D(uint32_t width, uint32_t height)
        : m_Width(width), m_Height(height)
    {
        m_VulkanTexture = std::make_shared<RHI::VULKAN::VulkanTexture>();
        auto& rhiDevice = Renderer::GetDevice();
        auto* vulkanDevice = static_cast<RHI::VULKAN::VulkanDevice*>(&rhiDevice);

        size_t dataSize = m_Width * m_Height * 4;
        
        // For blank textures, allocate white pixel data
        uint32_t* whiteData = new uint32_t[m_Width * m_Height];
        for (uint32_t i = 0; i < m_Width * m_Height; i++) whiteData[i] = 0xffffffff;

        m_VulkanTexture->CreateTexture(*vulkanDevice, whiteData, m_Width, m_Height, dataSize);
        delete[] whiteData;
    }

    VulkanTexture2D::~VulkanTexture2D()
    {
        // VulkanTexture destructor or cleanup will handle resources
    }

    void* VulkanTexture2D::GetImGuiTextureID()
    {
        if (m_VulkanTexture)
            return m_VulkanTexture->GetImGuiTextureID();
        return nullptr;
    }

}
