cmake_minimum_required(VERSION 3.30)
project(fmod-plugins LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(libs)
add_subdirectory(plugins)

# Tests are disabled by default.
# Pass -DFMOD_PLUGINS_BUILD_TESTS=ON as a CMake option to compile the tests module
option(FMOD_PLUGINS_BUILD_TESTS "Build tests" OFF)
if (FMOD_PLUGINS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif ()