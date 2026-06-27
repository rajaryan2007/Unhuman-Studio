project(sandbox)

file(GLOB_RECURSE SANDBOX_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(sandbox ${SANDBOX_SOURCES})

target_include_directories(sandbox PUBLIC
    "src"
    "../UHE/src"
)

target_link_libraries(sandbox PRIVATE
    UHE
)
