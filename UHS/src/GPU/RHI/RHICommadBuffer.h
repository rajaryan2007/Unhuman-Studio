#pragma once
#include <cstdint>
#include "RHITypes.h"

namespace UHE::RHI {
class RHICommandBuffer {
public:
  RHICommandBuffer() = default;
  virtual ~RHICommandBuffer() = default;

  virtual void Begin() = 0;
  virtual void End() = 0;



  // ─── Render Pass ───
  virtual void BeginRenderPass(const RenderPassDesc &desc) = 0;
  virtual void EndRenderPass() = 0;

  // ─── Pipeline & State Bindings ───
  virtual void BindPipeline(PipelineHandle handle) = 0;
  virtual void BindVertexBuffer(BufferHandle handle, uint64_t offset = 0) = 0;
  virtual void BindIndexBuffer(BufferHandle handle, uint64_t offset = 0) = 0;
  virtual void BindTexture(uint32_t slot, TextureHandle handle) = 0;

  // ─── Dynamic States ───
  virtual void SetViewport(float x, float y, float width, float height) = 0;
  virtual void SetScissor(int32_t x, int32_t y, uint32_t width, uint32_t height) = 0;

  // ─── Inline Data Paths ───
  virtual void PushConstants(ShaderStage stage, const void *data, uint32_t size,
                             uint32_t offset = 0) = 0;
  virtual void UpdateBuffer(BufferHandle handle, const void *data, uint64_t size,
                            uint64_t offset = 0) = 0;
  virtual void UpdateTexture(TextureHandle handle, const void *data,
                             uint64_t size) = 0;

  // ─── Action Commands ───
  virtual void Draw(uint32_t vertexCount, uint32_t firstVertex = 0) = 0;
  virtual void DrawIndexed(uint32_t indexCount, uint32_t firstIndex = 0,
                           int32_t vertexOffset = 0) = 0;

private: 
	
};
} // namespace UHE::RHI