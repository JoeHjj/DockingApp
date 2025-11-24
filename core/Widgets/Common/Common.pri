INCLUDEPATH += $$PWD

include(Layouts/Layouts.pri)
include(RotatableWidgets/RotatableWidgets.pri)

HEADERS += \
    $$PWD/ElidedLabel.h \
    $$PWD/IDockPlugin.h \
    $$PWD/AnimatedWidget.h \
    $$PWD/Widget.h

SOURCES += \
    $$PWD/AnimatedWidget.cpp \
    $$PWD/ElidedLabel.cpp \
    $$PWD/Widget.cpp
