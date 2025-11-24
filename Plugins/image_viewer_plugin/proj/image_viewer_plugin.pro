#-------------------------------------------------
#
# Project created by QtCreator 2018-01-13T14:56:48
#
#-------------------------------------------------
QT += core gui network widgets xml serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

VERSION = 1.0.5
DEFINES += _VERSION=$$VERSION
CONFIG += skip_target_version_ext

TEMPLATE = lib

TARGET = $$qtLibraryTarget(../../../../../pro/Debug/bin_Debug/plugins/Common/image_viewer_plugin)

CONFIG += qt plugin c++17

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

#QMAKE_CXXFLAGS += -fpermissive

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0
CONFIG(debug, debug|release) {
    DEFINES += DEBUG
    DESTDIR = Debug/bin_Debug
    MOC_DIR = Debug/.debmoc
    OBJECTS_DIR = Debug/.debobj
    UI_DIR = Debug/.debui
}

CONFIG(release, debug|release){
    DESTDIR = Release/bin_Release
    MOC_DIR = Release/.moc
    OBJECTS_DIR = Release/.obj
    UI_DIR = Release/.ui
    CONFIG += warn_off
}
QMAKE_CXXFLAGS += -Ofast

INCLUDEPATH += \
     ../src/core/

HEADERS += \
    ../src/core/Globalg.h \
    ../src/core/IDockPlugin.h \
    ../src/core/MainWidget.h \
    ../src/core/PluginEntry.h

SOURCES += \
    ../src/core/MainWidget.cpp \
    ../src/core/PluginEntry.cpp

RESOURCES += \
    res.qrc



