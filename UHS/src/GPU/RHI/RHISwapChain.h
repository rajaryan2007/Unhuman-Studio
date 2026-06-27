#pragma once
#include <cstdint>
#include "RHITypes.h"


namespace UHE::RHI {
	class  RHISwapChain {
    public:
          virtual ~RHISwapChain() = default;

          // ─── Frame Sync & Presentation ───
          virtual void AcquireNextImage() = 0;
          virtual void Present() = 0;

          // ─── Window Manipulation ───
          virtual void ResizeSwapchain(uint32_t width, uint32_t height) = 0;

          // ─── Lookups ───
          virtual TextureHandle GetSwapchainImage() = 0;
          virtual TextureFormat GetSwapchainFormat() = 0;

	private:
    };
}
