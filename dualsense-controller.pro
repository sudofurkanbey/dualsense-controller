QT += core gui widgets qml quick quickcontrols2
CONFIG += c++17

TARGET = dualsense-controller
DESTDIR = build
TEMPLATE = app

INCLUDEPATH += include /usr/include/hidapi
LIBS += -L$$PWD/build -ldualsense -lhidapi-hidraw -ludev

HEADERS += \
    src/gui/controller_manager.h \
    src/gui/tray_controller.h

SOURCES += \
    src/gui/controller_manager.cpp \
    src/gui/tray_controller.cpp \
    src/gui/main_gui.cpp

RESOURCES += \
    qml/qml.qrc
