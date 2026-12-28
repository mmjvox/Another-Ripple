# Another-Ripple
This is a Ripple effect in QML, that can be used everywhere.

![](https://github.com/mmjvox/Another-Ripple/raw/main/sceencapture.gif)

## 1. Add the library to your project

Requires Qt 6 (Core, Gui, Qml, Quick), CMake 3.16+ and a C++17 compiler.

### CMake with FetchContent (recommended)

```cmake
cmake_minimum_required(VERSION 3.16)
project(MyApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

include(FetchContent)
FetchContent_Declare(
    AnotherRipple
    GIT_REPOSITORY https://github.com/mmjvox/Another-Ripple.git
    GIT_TAG        main        # better: pin a commit hash or a tag
)
FetchContent_MakeAvailable(AnotherRipple)

qt_add_executable(MyApp main.cpp qml.qrc)
target_link_libraries(MyApp PRIVATE Qt6::Quick AnotherRipple::AnotherRipple)
```

`AnotherRipple` is a static library that links Qt and exposes its include
directory, so linking it is all you need. The demo app in `test/` is only built
when this repository is the top-level project, so it is skipped when fetched.

### CMake with a local copy (git submodule or plain copy)

```cmake
add_subdirectory(path/to/Another-Ripple/AnotherRipple)
target_link_libraries(MyApp PRIVATE AnotherRipple::AnotherRipple)
```

### qmake

```
include(path/to/Another-Ripple/AnotherRipple/AnotherRipple.pri)
```

### Building this repository (library + demo)

```
cmake -S . -B build 
cmake --build build
./build/test/MyRippleTest
```

## 2. Register the QML types once in `main.cpp`
```
#include <AnotherRipple.h>
AnotherRipple::init();
```

## 3. Import in QML
```
import AnotherRipple 1.0
```

## 4. Use it as an item inside another item:
```
Item{
     width:100
     height:100

      SimpleRipple{
          anchors.fill: parent;
          color: "#50ffa070"
      }
}
```

*properties:*

`acceptEvent`
This is false by default. if you change this to true, it means that Ripple item accepts the click(pressed) events and prevent them to receive to bottom layouts.

`color`
This property sets Color of ripple effect.

`duration`
Lifetime of one ripple in milliseconds (default 600).

`imageSource`
(IconRipple, ImageRipple) path, `file:` or `qrc:` URL of the image.

`bounce`
(IconRipple) `IconRipple.None`, `ClockWise` or `Counter_ClockWise`.

`clipToParent`
`true` by default. When no clip radius is set explicitly, the ripple is rounded with the `radius` of its parent (e.g. a `Rectangle`) and follows changes to it, so a ripple inside a rounded `Rectangle` needs no extra setup. Set it to `false` to disable.

`clipRadius`
This property sets radius of Ripple Area to prevent painting out of corner.

`xClipRadius`
This property sets only x in clipRadius property specially.

`yClipRadius`
This property sets only y in clipRadius property specially.

*note:* by default clipRadius sets both x and y. Setting any of them (even to 0) overrides `clipToParent`. The corners are anti-aliased.

*signals:* `stop()` is emitted when the last running ripple finishes.

*methods:*

`pressed(int x , int y)`
It is used when an item like MouseArea masks Ripple item and doesn't allow clicking(pressing) Ripple item. you can call this and pass mouse x and y to it.
