project(UHE)

add_subdirectory(vendor/volk)
add_subdirectory(vendor/VulkanMemoryAllocator)
add_subdirectory(vendor/GLFW)
add_subdirectory(vendor/imgui)
add_subdirectory(vendor/imGuizmo)

# Dependencies will be linked manually from vendor/
add_subdirectory(src/GPU)

file(GLOB_RECURSE UHE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/stb_image/*.cpp"
)

list(FILTER UHE_SOURCES EXCLUDE REGEX "src/GPU/.*")

if(UNIX)
    list(FILTER UHE_SOURCES EXCLUDE REGEX "WindowPlatformUtils\\.cpp")
endif()

add_library(UHE SHARED ${UHE_SOURCES})

target_precompile_headers(UHE PRIVATE src/uhepch.h)

target_include_directories(UHE PUBLIC
    "src"
    "vendor/include"
    "vendor/spdlog/include"
    "vendor/glm"
    "vendor/volk"
    "vendor/VulkanMemoryAllocator/include"
    "vendor/GLFW/include"
    "vendor/imgui"
    "vendor/imGuizmo"
    "vendor/stb_image"
    "vendor/Vulkan-Headers/include"
    "vendor/Qt6/6.8.0/gcc_64/include"
    "vendor/Qt6/6.8.0/gcc_64/include/QtCore"
    "vendor/Qt6/6.8.0/gcc_64/include/QtGui"
    "vendor/Qt6/6.8.0/gcc_64/include/QtWidgets"
)

target_link_directories(UHE PRIVATE
    "vendor/Qt6/6.8.0/gcc_64/lib"
)

target_compile_definitions(UHE PUBLIC
    GLM_FORCE_DEPTH_ZERO_TO_ONE
    VK_NO_PROTOTYPES
)

if(WIN32)
    target_compile_definitions(UHE PUBLIC UHE_PLATFORM_WINDOWS UHE_DYNAMIC_LINK WINDLL)
    target_compile_definitions(UHE PRIVATE UHE_BUILD_DLL)
elseif(UNIX)
    target_compile_definitions(UHE PUBLIC UHE_PLATFORM_LINUX)
endif()

target_link_libraries(UHE PUBLIC
    Qt6Core
    Qt6Gui
    Qt6Widgets
    glfw
    ImGui
    ImGuizmo
    UHE_GPU
PRIVATE
    VulkanMemoryAllocator volk
)

if(UNIX)
    target_link_libraries(UHE PRIVATE dl X11)
endif()
