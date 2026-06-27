#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <initializer_list>
#include <glm/glm.hpp>
#include <vector>

namespace UHE::RHI {

// ─── Backend Selection ───────────────────────────────────────────
enum class Backend : uint8_t { None = 0, Vulkan, DX12, Metal };

// ─── Opaque Handles ─────────────────────────────────────────────


using BufferHandle     = struct BufferHandle_T*;
using TextureHandle    = struct TextureHandle_T*;
using PipelineHandle   = struct PipelineHandle_T*;
using ShaderHandle     = struct ShaderHandle_T*;
using DescriptorHandle = struct DescriptorHandle_T*;

// ─── Enums ──────────────────────────────────────────────────────

enum class BufferUsage : uint8_t {
    Vertex,
    Index,
    Uniform,
    Storage,
    Staging
};

enum class TextureFormat : uint8_t {
    Undefined = 0,
    RGBA8_UNORM,
    RGBA8_SRGB,
    BGRA8_UNORM,
    BGRA8_SRGB,
    R8_UNORM,
    RG8_UNORM,
    RGBA16F,
    RGBA32F,
    R32_SINT,        // for entity ID / pick buffer
    D24_UNORM_S8,    // depth-stencil
    D32_FLOAT,       // depth only
};

enum class TextureUsage : uint32_t {
    Sampled      = 1 << 0,
    ColorAttach  = 1 << 1,
    DepthAttach  = 1 << 2,
    Storage      = 1 << 3,
    TransferSrc  = 1 << 4,
    TransferDst  = 1 << 5,
};
inline TextureUsage operator|(TextureUsage a, TextureUsage b) {
    return static_cast<TextureUsage>(static_cast<uint32_t>(a) | static_cast<uint32_t>(b));
}
inline bool operator&(TextureUsage a, TextureUsage b) {
    return (static_cast<uint32_t>(a) & static_cast<uint32_t>(b)) != 0;
}

enum class ShaderStage : uint8_t {
    Vertex,
    Fragment,
    Compute,
    AllGraphics
};

enum class LoadOp : uint8_t  { Load, Clear, DontCare };
enum class StoreOp : uint8_t { Store, DontCare };

enum class PrimitiveTopology : uint8_t {
    TriangleList,
    TriangleStrip,
    LineList,
    PointList
};

enum class BlendMode : uint8_t {
    None,
    Alpha,
    Additive
};

// ─── Descriptors ────────────────────────────────────────────────

struct BufferDesc {
    uint64_t         size          = 0;
    BufferUsage usage         = BufferUsage::Vertex;
    bool        hostVisible   = false;  // CPU-mappable (staging / uniform)
    const char* debugName     = nullptr;
};

struct TextureDesc {
    uint32_t           width     = 1;
    uint32_t           height    = 1;
    uint32_t           depth     = 1;
    uint32_t           mipLevels = 1;
    TextureFormat format    = TextureFormat::RGBA8_SRGB;
    TextureUsage  usage     = TextureUsage::Sampled;
    const char*   debugName = nullptr;
};

// ─── Buffer Layout ──────────────────────────────────────────────

enum class ShaderDataType {
    None = 0, Float, Float2, Float3, Float4, Mat3, Mat4, Int, Int2, Int3, Int4, Bool
};

inline uint32_t ShaderDataTypeSize(ShaderDataType type) {
    switch (type) {
        case ShaderDataType::Float:    return 4;
        case ShaderDataType::Float2:   return 4 * 2;
        case ShaderDataType::Float3:   return 4 * 3;
        case ShaderDataType::Float4:   return 4 * 4;
        case ShaderDataType::Mat3:     return 4 * 3 * 3;
        case ShaderDataType::Mat4:     return 4 * 4 * 4;
        case ShaderDataType::Int:      return 4;
        case ShaderDataType::Int2:     return 4 * 2;
        case ShaderDataType::Int3:     return 4 * 3;
        case ShaderDataType::Int4:     return 4 * 4;
        case ShaderDataType::Bool:     return 1;
    }
    return 0;
}

struct BufferElement {
    std::string Name;
    ShaderDataType Type = ShaderDataType::None;
    uint32_t Size = 0;
    uint32_t Offset = 0;
    bool Normalized = false;

    BufferElement() = default;
    BufferElement(ShaderDataType type, const std::string& name, bool normalized = false)
        : Name(name), Type(type), Size(ShaderDataTypeSize(type)), Offset(0), Normalized(normalized) {}

    uint32_t GetComponentCount() const {
        switch (Type) {
            case ShaderDataType::Float:   return 1;
            case ShaderDataType::Float2:  return 2;
            case ShaderDataType::Float3:  return 3;
            case ShaderDataType::Float4:  return 4;
            case ShaderDataType::Mat3:    return 3 * 3;
            case ShaderDataType::Mat4:    return 4 * 4;
            case ShaderDataType::Int:     return 1;
            case ShaderDataType::Int2:    return 2;
            case ShaderDataType::Int3:    return 3;
            case ShaderDataType::Int4:    return 4;
            case ShaderDataType::Bool:    return 1;
        }
        return 0;
    }
};

class BufferLayout {
public:
    BufferLayout() = default;
    BufferLayout(const std::initializer_list<BufferElement>& elements)
        : m_Elements(elements) {
        CalculateOffsetsAndStride();
    }
    inline uint32_t GetStride() const { return m_Stride; }
    inline const std::vector<BufferElement>& GetElements() const { return m_Elements; }

    std::vector<BufferElement>::iterator begin() { return m_Elements.begin(); }
    std::vector<BufferElement>::iterator end() { return m_Elements.end(); }
    std::vector<BufferElement>::const_iterator begin() const { return m_Elements.begin(); }
    std::vector<BufferElement>::const_iterator end() const { return m_Elements.end(); }

private:
    void CalculateOffsetsAndStride() {
        uint32_t offset = 0;
        m_Stride = 0;
        for (auto& element : m_Elements) {
            element.Offset = offset;
            offset += element.Size;
            m_Stride += element.Size;
        }
    }
private:
    std::vector<BufferElement> m_Elements;
    uint32_t m_Stride = 0;
};

// ─── Descriptors ────────────────────────────────────────────────

struct ShaderDesc {
    ShaderStage stage      = ShaderStage::Vertex;
    const uint8_t*   spirvData  = nullptr;
    uint64_t         spirvSize  = 0;
    const char* entryPoint = "main";
    const char* debugName  = nullptr;
};

struct GraphicsPipelineDesc {
    ShaderHandle      vertexShader   = nullptr;
    ShaderHandle      fragmentShader = nullptr;
    BufferLayout      vertexLayout;           // reuse existing engine type
    PrimitiveTopology topology       = PrimitiveTopology::TriangleList;
    TextureFormat     colorFormats[8] = {TextureFormat::BGRA8_SRGB};
    uint32_t               colorAttachmentCount = 1;
    TextureFormat     depthFormat    = TextureFormat::D24_UNORM_S8;
    BlendMode         blendMode      = BlendMode::None;
    bool              depthTest      = true;
    bool              depthWrite     = true;
    uint32_t               pushConstantSize = 0;
    const char*       debugName      = nullptr;
};

struct ColorAttachment {
    TextureHandle texture   = nullptr;
    LoadOp        loadOp    = LoadOp::Clear;
    StoreOp       storeOp   = StoreOp::Store;
    glm::vec4     clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
};

struct DepthAttachment {
    TextureHandle texture    = nullptr;
    LoadOp        loadOp     = LoadOp::Clear;
    StoreOp       storeOp    = StoreOp::Store;
    float         clearDepth = 1.0f;
    uint8_t            clearStencil = 0;
};

struct RenderPassDesc {
    ColorAttachment  colorAttachments[8] = {};
    uint32_t              colorAttachmentCount = 0;
    DepthAttachment  depthAttachment     = {};
    bool             hasDepth            = false;
    uint32_t              renderWidth         = 0;
    uint32_t              renderHeight        = 0;
};

// ─── Swapchain Info ─────────────────────────────────────────────

#include <functional>

struct SwapchainDesc {
    void* nativeWindow   = nullptr;
    std::function<void*(void*)> customSurfaceCreateCallback = nullptr;
    std::vector<const char*> requiredInstanceExtensions;  // provided by Window layer
    uint32_t   width          = 1920;
    uint32_t   height         = 1080;
    bool  vsync          = true;
};

} // namespace UHE::RHI
