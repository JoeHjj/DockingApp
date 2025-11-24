INCLUDEPATH += $$PWD

include(VerticalSideBar/VerticalSideBar.pri)
include(Common/Common.pri)

HEADERS += \
    $$PWD/NotificationsPanelContainer.h \
    $$PWD/WidgetDisplayAlert.h \
    $$PWD/WidgetProgressbarNotification.h

SOURCES += \
    $$PWD/NotificationsPanelContainer.cpp \
    $$PWD/WidgetDisplayAlert.cpp \
    $$PWD/WidgetProgressbarNotification.cpp

FORMS += \
    $$PWD/WidgetDisplayAlert.ui \
    $$PWD/WidgetProgressbarNotification.ui
