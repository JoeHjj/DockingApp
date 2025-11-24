INCLUDEPATH += $$PWD

include(Controllers/Controllers.pri)
include(Containers/Containers.pri)
include(Widgets/Widgets.pri)
include(Utils/Utils.pri)
include(Windows/Windows.pri)

HEADERS += \
    $$PWD/Globalg.h \
    $$PWD/QQApplication.h

SOURCES += \
    $$PWD/QQApplication.cpp \
    $$PWD/main.cpp
