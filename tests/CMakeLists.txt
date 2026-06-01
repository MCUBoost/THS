cmake_minimum_required(VERSION 3.22)
project(${CMAKE_PROJECT_NAME}_tests
    VERSION 0.1.0
    LANGUAGES CXX C ASM)

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/ths_unit_tests.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${CMAKE_SOURCE_DIR}/src/ths
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    GTest::gtest_main
    ths
)


include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})
