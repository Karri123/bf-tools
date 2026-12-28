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
        executioninfo.cpp \
        inforow.cpp \
        infowidget.cpp \
        interpreter.cpp \
        iobox.cpp \
        labelbox.cpp \
        main.cpp \
        mainwindow.cpp \
        memorycell.cpp \
        memorytape.cpp \
        processor.cpp \
        programinfo.cpp \
        tempfile.cpp

HEADERS += \
    brainfuck-boilerplate.hh \
    brainfuck.hh \
    codeeditor.hh \
    compiler.hh \
    debugger.hh \
    executioninfo.hh \
    inforow.hh \
    infowidget.hh \
    interpreter.hh \
    iobox.hh \
    labelbox.hh \
    linenumberarea.hh \
    mainwindow.hh \
    memorycell.hh \
    memorytape.hh \
    processor.hh \
    programinfo.hh \
    tempfile.hh

FORMS += \
    mainwindow.ui

RESOURCES += \
    resources.qrc
