QT += core gui widgets

TEMPLATE = app
TARGET = video

SOURCES_DIR = src

INCLUDEPATH += .

SOURCES += main.cpp

SOURCES += $$files(src/*.cpp)
HEADERS += $$files(src/*.h)

unix:!macx {
    CONFIG += link_pkgconfig
    PKGCONFIG += opencv4
}
