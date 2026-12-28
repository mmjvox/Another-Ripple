cmake_minimum_required(VERSION 3.16)

project(MyRippleTest LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

qt_add_executable(MyRippleTest main.cpp qml.qrc)
target_link_libraries(MyRippleTest PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick AnotherRipple)
