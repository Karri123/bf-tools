TEMPLATE = app
CONFIG += console c++20
CONFIG += c++20
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        brainfuck.cpp \
        compiler.cpp \
        interpreter.cpp \
        main.cpp \
        processor.cpp \
        tempfile.cpp

HEADERS += \
    brainfuck-boilerplate.hh \
    brainfuck.hh \
    compiler.hh \
    interpreter.hh \
    processor.hh \
    tempfile.hh
