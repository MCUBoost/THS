cmake_minimum_required(VERSION 3.20)
project(app VERSION 1.0.0 LANGUAGES C)

add_executable(${PROJECT_NAME} main.c)

target_sources(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app.h
    ${CMAKE_CURRENT_SOURCE_DIR}/main.c
)
message("BUILD_TYPE: ${CMAKE_BUILD_TYPE}")
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/app)