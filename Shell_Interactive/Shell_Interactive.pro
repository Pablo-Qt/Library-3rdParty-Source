QT -= gui
QT += statemachine

TEMPLATE = lib
DEFINES += SHELL_INTERACTIVE_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Private/Process_StatePrivate.cpp \
    Private/Shell_Interactive_ProcessPrivate.cpp \
    Process_State.cpp \
    Shell_Interactive_Process.cpp

HEADERS += \
    Private/Process_StatePrivate.h \
    Private/Shell_Interactive_ProcessPrivate.h \
    Process_State.h \
    Shell_Interactive_global.h \
    shell_interactive.h \
    Shell_Interactive_Process.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
