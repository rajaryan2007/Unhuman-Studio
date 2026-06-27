cmake_minimum_required(VERSION 3.16)

project(ImGuizmo)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build ImGuizmo as a STATIC library
add_library(ImGuizmo STATIC
    ImGuizmo.cpp
    ImGuizmo.h
    ImCurveEdit.cpp
    ImCurveEdit.h
    ImGradient.cpp
    ImGradient.h
    ImSequencer.cpp
    ImSequencer.h
    ImZoomSlider.h
    GraphEditor.cpp
    GraphEditor.h
)

set_target_properties(ImGuizmo PROPERTIES POSITION_INDEPENDENT_CODE ON)

# Crucial: ImGuizmo is a static library included in UHE's shared library.
# Export symbols with the platform's ABI.
if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_compile_definitions(ImGuizmo PRIVATE IMGUI_API=__declspec\(dllexport\))
elseif(UNIX)
    target_compile_definitions(ImGuizmo PRIVATE IMGUI_API=__attribute__\(\(visibility\(\"default\"\)\)\))
endif()

target_include_directories(ImGuizmo PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../imgui
)

target_link_libraries(ImGuizmo PUBLIC ImGui)

# Windows runtime /MT in Release (matching ImGui)
if(CMAKE_SYSTEM_NAME STREQUAL "Windows" AND CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    target_compile_options(ImGuizmo PRIVATE
        $<$<CONFIG:Release>:/MT>
        /utf-8
    )
endif()

# Debug symbols (MSVC only)
if(CMAKE_SYSTEM_NAME STREQUAL "Windows" AND CMAKE_CXX_COMPILER_ID MATCHES "MSVC")
    target_compile_options(ImGuizmo PRIVATE
        $<$<CONFIG:Debug>:/Zi>
    )

    # Release optimization
    target_compile_options(ImGuizmo PRIVATE
        $<$<CONFIG:Release>:/O2>
    )
endif()

# Output ImGuizmo.lib alongside UHE/ImGui
set_target_properties(ImGuizmo PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${OUTPUT_DIR}/UHE
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${OUTPUT_DIR}/UHE
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/${OUTPUT_DIR}/UHE
)
