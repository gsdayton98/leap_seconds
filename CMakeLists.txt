cmake_minimum_required(VERSION 3.31)
project(leap_seconds LANGUAGES CXX VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)

# Add compiler flags to ensure proper include paths
if(APPLE)
    include_directories(SYSTEM "/Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk/usr/include")
endif()

add_executable(leap_seconds main.cpp
        timeutil.cpp
        timeutil.hpp)

add_subdirectory(test)