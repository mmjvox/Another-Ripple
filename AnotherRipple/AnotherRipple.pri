QT += quick qml gui

CONFIG += c++17

SOURCES += \
        $$PWD/src/AnotherRippleBase.cpp \
        $$PWD/src/ImageRippleBase.cpp \
        $$PWD/src/ShapedRipple.cpp \
        $$PWD/src/SimpleRipple.cpp \
        $$PWD/src/IconRipple.cpp \
        $$PWD/src/ImageRipple.cpp

HEADERS += \
    $$PWD/include/AnotherRipple/AnotherRippleBase.h \
    $$PWD/include/AnotherRipple/ImageRippleBase.h \
    $$PWD/include/AnotherRipple/ShapedRipple.h \
    $$PWD/include/AnotherRipple/SimpleRipple.h \
    $$PWD/include/AnotherRipple/IconRipple.h \
    $$PWD/include/AnotherRipple/ImageRipple.h \
    $$PWD/include/AnotherRipple.h

INCLUDEPATH += $$PWD/include
INCLUDEPATH += $$PWD/include/AnotherRipple
