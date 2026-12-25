cmake_minimum_required(VERSION 3.14)
project(translator_project LANGUAGE CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# add_executable(translator
#     source/main.cpp
#     source/translator.cpp
# )

# --- GTest из репозитория ---
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
add_subdirectory(googletest)

# --- Библиотека транслятора (из .cpp и .h) ---
add_library(translator STATIC
    # source/translator.cpp
    # source/translator.h
    include/stack.h
    # source/token.h
    # source/postfix.h
    # source/postfix.cpp
    include/expression.h
)

target_include_directories(translator PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/source
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# --- Тесты ---
enable_testing()
include(GoogleTest)

add_executable(translator_tests
    tests/test_main.cpp
    tests/test_translator.cpp
)

target_link_libraries(translator_tests
    PRIVATE
        translator
        GTest::gtest
)

gtest_discover_tests(translator_tests)
