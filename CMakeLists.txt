cmake_minimum_required(VERSION 3.15)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(ChessEngine CXX)

# GNU extensions ko ON rakhenge taaki _stricmp, _strdup, _MAX_PATH declare ho sakein
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

# GTest ke Windows compatibility flags pass kar rahe hain
add_definitions(-D_GNU_SOURCE -D_CRT_SECURE_NO_WARNINGS)

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/release-1.11.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP true
)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Target-specific GNU flags for GoogleTest
target_compile_options(gtest PRIVATE -U__STRICT_ANSI__)
target_compile_options(gtest_main PRIVATE -U__STRICT_ANSI__)

# Core board representation library
add_library(chess_lib board_representation.cpp)

# Test executable
add_executable(perft_tests tests/test_perft.cpp)

# Link GTest
target_link_libraries(perft_tests PRIVATE chess_lib gtest_main)

include(CTest)
add_test(NAME PerftTests COMMAND perft_tests)