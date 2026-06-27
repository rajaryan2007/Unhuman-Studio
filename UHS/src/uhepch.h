#pragma once

#define ENTT_STANDARD_CPP 1
#ifndef GLM_FORCE_DEPTH_ZERO_TO_ONE
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#endif

#include "Core/Log.h"
#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

// GUI and Windowing
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <imgui.h>

// Dummy Profiling Macros
#define UHE_PROFILE_FUNCTION()
#define UHE_PROFILE_SCOPE(...)
#define UHE_PROFILE_FRAMEMARK
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#ifdef UHE_PLATFORM_WINDOWS
    #include <Windows.h>
#endif // UHE_PLATFORM_WINDOWS
