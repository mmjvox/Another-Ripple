cmake_minimum_required(VERSION 3.16)

project(LibAnotherRipple LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

add_library(AnotherRipple STATIC
  include/AnotherRipple.h
  include/AnotherRipple/AnotherRippleBase.h
  include/AnotherRipple/ImageRippleBase.h
  include/AnotherRipple/IconRipple.h
  include/AnotherRipple/ImageRipple.h
  include/AnotherRipple/ShapedRipple.h
  include/AnotherRipple/SimpleRipple.h

  src/AnotherRippleBase.cpp
  src/ImageRippleBase.cpp
  src/IconRipple.cpp
  src/ImageRipple.cpp
  src/ShapedRipple.cpp
  src/SimpleRipple.cpp
)

add_library(AnotherRipple::AnotherRipple ALIAS AnotherRipple)

target_include_directories(AnotherRipple PUBLIC include)
target_include_directories(AnotherRipple PRIVATE include/AnotherRipple)
target_link_libraries(AnotherRipple PUBLIC Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick)
