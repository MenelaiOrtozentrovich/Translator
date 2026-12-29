cmake_minimum_required(VERSION 3.14)
project(translator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

add_library(translator STATIC
    include/stack.h
    include/expression.h
    source/expression.cpp
)

target_include_directories(translator PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/source
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

enable_testing()
include(GoogleTest)

add_executable(main
    source/main.cpp
)

add_executable(translator_tests
    tests/test_main.cpp
    tests/test_translator.cpp
)

target_link_libraries(main PRIVATE translator)

target_link_libraries(translator_tests
    PRIVATE
        translator
        GTest::gtest
)

gtest_discover_tests(translator_tests)
