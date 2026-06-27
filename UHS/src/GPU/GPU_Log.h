#pragma once
#include <spdlog/spdlog.h>

#ifdef UHE_PLATFORM_WINDOWS
#define GPU_DEBUGBREAK() __debugbreak()
#else
#define GPU_DEBUGBREAK() __builtin_trap()
#endif

#ifndef UHE_CORE_INFO
#define UHE_CORE_INFO(...)     spdlog::info(__VA_ARGS__)
#define UHE_CORE_WARN(...)     spdlog::warn(__VA_ARGS__)
#define UHE_CORE_ERROR(...)    spdlog::error(__VA_ARGS__)
#define UHE_CORE_CRITICAL(...) spdlog::critical(__VA_ARGS__)
#define UHE_CORE_ASSERT(x, ...) { if(!(x)) { spdlog::error("Assertion Failed: {0}", __VA_ARGS__); GPU_DEBUGBREAK(); } }

#define UHE_PROFILE_FUNCTION()
#endif
