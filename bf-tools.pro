TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        brainfuck.cpp \
        compiler.cpp \
        instruction.cpp \
        interpreter.cpp \
        main.cpp

HEADERS += \
    brainfuck.hh \
    compiler.hh \
    config.hh \
    instruction.hh \
    interpreter.hh
