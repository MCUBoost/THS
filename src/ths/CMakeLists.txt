cmake_minimum_required(VERSION 3.22)
project(ths VERSION 0.2.0 LANGUAGES C)

add_library(${PROJECT_NAME} STATIC ths.c)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})



