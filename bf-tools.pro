TEMPLATE = app
CONFIG += console c++20
CONFIG += c++20
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        brainfuck.cpp \
        main.cpp \
        processor.cpp

HEADERS += \
    brainfuck.hh \
    processor.hh
