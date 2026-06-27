project(UHE_GPU)

file(GLOB_RECURSE GPU_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_library(UHE_GPU STATIC ${GPU_SOURCES})

target_include_directories(UHE_GPU PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/spdlog/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/glm
    ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/volk
    ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/imgui
    ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/VulkanMemoryAllocator/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../vendor/Vulkan-Headers/include
)

target_compile_definitions(UHE_GPU PUBLIC
    VK_NO_PROTOTYPES
    GLM_FORCE_DEPTH_ZERO_TO_ONE
)

target_link_libraries(UHE_GPU PRIVATE
    VulkanMemoryAllocator volk
)
