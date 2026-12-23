QT += core gui widgets
TEMPLATE = app
CONFIG += c++20
CONFIG += console c++20
CONFIG -= app_bundle
CONFIG += qt

SOURCES += \
        brainfuck.cpp \
        codeeditor.cpp \
        compiler.cpp \
        debugger.cpp \
        inforow.cpp \
        infowidget.cpp \
        inputbox.cpp \
        interpreter.cpp \
        iobox.cpp \
        labelbox.cpp \
        main.cpp \
        mainwindow.cpp \
        processor.cpp \
        programinfo.cpp \
        tempfile.cpp

HEADERS += \
    brainfuck-boilerplate.hh \
    brainfuck.hh \
    codeeditor.hh \
    compiler.hh \
    debugger.hh \
    infopoint.hh \
    inforow.hh \
    infowidget.hh \
    inputbox.hh \
    interpreter.hh \
    iobox.hh \
    labelbox.hh \
    linenumberarea.hh \
    mainwindow.hh \
    processor.hh \
    programinfo.hh \
    tempfile.hh

FORMS += \
    mainwindow.ui

RESOURCES += \
    resources.qrc
