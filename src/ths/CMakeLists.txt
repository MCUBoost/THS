cmake_minimum_required(VERSION 3.22)
project(ths VERSION 0.2.0 LANGUAGES C)

add_library(${PROJECT_NAME} STATIC ths.c ths.h)

target_sources(${PROJECT_NAME} PRIVATE 
${CMAKE_CURRENT_SOURCE_DIR}/device_drivers/ths_dal.c
${CMAKE_CURRENT_SOURCE_DIR}/device_drivers/ths_dal.h
${CMAKE_CURRENT_SOURCE_DIR}/device_drivers/dht11/dd_dht11.c
${CMAKE_CURRENT_SOURCE_DIR}/device_drivers/dht11/dd_dht11.h)



target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})



