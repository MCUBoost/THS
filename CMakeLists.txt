cmake_minimum_required(VERSION 3.20)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(app VERSION 0.1.0 LANGUAGES C)


list(APPEND CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)
include(compiler_flags)



include_directories(src/ths)
add_subdirectory(src/ths)

add_executable(${PROJECT_NAME} main.c)

target_sources(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app.h
    ${CMAKE_CURRENT_SOURCE_DIR}/main.c
)
message("BUILD_TYPE: ${CMAKE_BUILD_TYPE}")
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/app
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ths
)

target_link_libraries(${PROJECT_NAME} PRIVATE ths)

target_compile_options(${PROJECT_NAME} 
    PRIVATE
    $<$<CONFIG:Debug>:${compiler_flags_debug}>
    $<$<CONFIG:Release>:${compiler_flags_release}>
    ${compiler_flags_common} 
)

if(build_tests_enable)
    # add test framework into project
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
    )

    # Prevent GoogleTest from installing anything
    set(INSTALL_GTEST OFF)

    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_subdirectory(tests)

endif()
