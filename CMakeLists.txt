cmake_minimum_required(VERSION 3.16)

project(AnotherRipple LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

add_subdirectory(AnotherRipple)
# Build the demo app only when this is the top-level project
# (not when pulled in with FetchContent / add_subdirectory).
if(PROJECT_IS_TOP_LEVEL)
    add_subdirectory(test)
endif()
