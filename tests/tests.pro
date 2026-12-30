TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        ictest.cpp \
        main.cpp \
        ../brainfuck.cpp \
        ../compiler.cpp \
        ../debugger.cpp \
        ../interpreter.cpp \
        ../processor.cpp \
        ../tempfile.cpp

HEADERS += \
    ictest. \
    ../brainfuck-boilerplate.hh \
    ../brainfuck.hh \
    ../compiler.hh \
    ../debugger.hh \
    ../interpreter.hh \
    ../processor.hh \
    ../tempfile.hh