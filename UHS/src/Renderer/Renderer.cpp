#include "uhepch.h"
#include "Renderer.h"
#include "Core/Application.h"

namespace UHE {

std::unique_ptr<RHI::RHIDevice> Renderer::s_Device = nullptr;

void Renderer::Init() {
    auto& window = Application::Get().GetWindow();

    RHI::SwapchainDesc swapDesc{};
    swapDesc.nativeWindow = window.GetNativeWindow();
    swapDesc.customSurfaceCreateCallback = window.GetSurfaceCreateCallback();
    swapDesc.requiredInstanceExtensions = window.GetRequiredVulkanInstanceExtensions();
    swapDesc.width = window.GetWidth();
    swapDesc.height = window.GetHeight();
    swapDesc.vsync = false;

    s_Device = RHI::RHIDevice::Create(RHI::Backend::Vulkan, swapDesc);
    UHE_CORE_INFO("Renderer initialized with Vulkan backend");
}

void Renderer::Shutdown() {
    s_Device.reset();
    UHE_CORE_INFO("Renderer shut down");
}

void Renderer::OnWindowResize(u32 width, u32 height) {
    if (s_Device) {
        s_Device->OnWindowResize(width, height);
    }
}

RHI::RHIDevice& Renderer::GetDevice() {
    UHE_CORE_ASSERT(s_Device, "Renderer not initialized!");
    return *s_Device;
}

} // namespace UHE
