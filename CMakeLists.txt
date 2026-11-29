cmake_minimum_required(VERSION 3.15)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(ChessEngine CXX)

# Default to Release mode so Perft runs at full speed
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# GNU extensions ko ON rakhenge taaki _stricmp, _strdup, _MAX_PATH declare ho sakein
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

# Max speed flags for GCC/MinGW in Release mode
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -DNDEBUG")
endif()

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

# Test executable
add_executable(perft_tests tests/test_perft.cpp)

# Link GTest (sirf gtest, custom main() ke liye)
target_link_libraries(perft_tests PRIVATE gtest)

include(CTest)
add_test(NAME PerftTests COMMAND perft_tests)