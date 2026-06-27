#pragma once
#include "Core/Core.h"
#include "GPU/RHI/RHIDevice.h"

namespace UHE {

class UHE_API Renderer {
public:
    static void Init();
    static void Shutdown();
    static void OnWindowResize(u32 width, u32 height);

    static RHI::RHIDevice& GetDevice();

private:
    static std::unique_ptr<RHI::RHIDevice> s_Device;
};

} // namespace UHE
