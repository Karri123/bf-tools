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
        infopanel.cpp \
        inforow.cpp \
        infowidget.cpp \
        interpreter.cpp \
        labelbox.cpp \
        main.cpp \
        mainwindow.cpp \
        processor.cpp \
        tempfile.cpp

HEADERS += \
    brainfuck-boilerplate.hh \
    brainfuck.hh \
    codeeditor.hh \
    compiler.hh \
    debugger.hh \
    infopanel.hh \
    infopoint.hh \
    inforow.hh \
    infowidget.hh \
    interpreter.hh \
    labelbox.hh \
    linenumberarea.hh \
    mainwindow.hh \
    processor.hh \
    tempfile.hh

FORMS += \
    mainwindow.ui
