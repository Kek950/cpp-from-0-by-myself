QT += widgets

HEADERS += ../src/core.h
SOURCES += ../src/core.cpp ../src/xax.cpp
RESOURCES += ../res/styles.qrc

# Tell qmake to put the compiled executable in the main directory
DESTDIR = ../

TARGET = tic_tac_toe