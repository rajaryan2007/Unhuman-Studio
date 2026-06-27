#pragma once
#include <cstdint>
#include "RHITypes.h"

namespace UHE::RHI {
  class RHITexture {
  public:
    virtual ~RHITexture() = default;
    virtual const TextureDesc &GetDesc() const = 0;
    virtual void* GetImGuiTextureID() = 0;
    virtual uint32_t GetTextureIndex() const { return 0; }
  private:

  };
}