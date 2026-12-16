TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        brainfuck.cpp \
        instruction.cpp \
        main.cpp

HEADERS += \
    brainfuck.hh \
    config.hh \
    instruction.hh
