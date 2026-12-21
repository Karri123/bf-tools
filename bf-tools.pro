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
        infowidget.cpp \
        interpreter.cpp \
        main.cpp \
        mainwindow.cpp \
        processor.cpp \
        tempfile.cpp

HEADERS += \
    brainfuck-boilerplate.hh \
    brainfuck.hh \
    codeeditor.hh \
    compiler.hh \
    infowidget.hh \
    interpreter.hh \
    linenumberarea.hh \
    mainwindow.hh \
    processor.hh \
    tempfile.hh

FORMS += \
    mainwindow.ui
