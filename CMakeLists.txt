cmake_minimum_required(VERSION 3.14)
project(crow_boilerplate VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Default to Release build if not specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  message(STATUS "Setting build type to 'Release' as none was specified.")
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
endif()

# Compiler warnings
if(MSVC)
  add_compile_options(/W4 /WX)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include local headers and the Crow include directory (from CPM/build deps)
include_directories(${CMAKE_SOURCE_DIR}/lib ${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/build/_deps/crow-src/include)

# FetchContent for dependencies if not using CPM (assuming user might want standard fetch)
include(FetchContent)

# Add GoogleTest
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Find OpenSSL (required for jwt-cpp)
find_package(OpenSSL REQUIRED)

add_executable(crow_boilerplate
    src/main.cpp
    lib/App.cpp
)

target_compile_definitions(crow_boilerplate PRIVATE ASIO_STANDALONE ASIO_NO_DEPRECATED)
target_link_libraries(crow_boilerplate PRIVATE pthread OpenSSL::SSL OpenSSL::Crypto)

# Enable testing
enable_testing()
add_subdirectory(tests)
 