project(UnHumanStudioApp)

file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(UnHumanStudioApp ${APP_SOURCES})

target_include_directories(UnHumanStudioApp PUBLIC
    "src"
    "../UHE/src"
    "${CMAKE_SOURCE_DIR}/UHE/vendor/Vulkan-Headers/include"
    "${CMAKE_SOURCE_DIR}/UHE/vendor/Qt6/6.8.0/gcc_64/include"
    "${CMAKE_SOURCE_DIR}/UHE/vendor/Qt6/6.8.0/gcc_64/include/QtCore"
    "${CMAKE_SOURCE_DIR}/UHE/vendor/Qt6/6.8.0/gcc_64/include/QtGui"
    "${CMAKE_SOURCE_DIR}/UHE/vendor/Qt6/6.8.0/gcc_64/include/QtWidgets"
)

target_link_directories(UnHumanStudioApp PRIVATE
    "${CMAKE_SOURCE_DIR}/UHE/vendor/Qt6/6.8.0/gcc_64/lib"
)

target_link_libraries(UnHumanStudioApp PRIVATE
    UHE
    Qt6Core
    Qt6Gui
    Qt6Widgets
)

# GCC 16+ uses stricter protected-symbol handling that conflicts with
# Qt6 shared libs compiled by older GCC.  -fno-direct-extern-access
# stops the compiler from emitting copy relocations for those symbols.
target_compile_options(UnHumanStudioApp PRIVATE -mno-direct-extern-access)
