QT -= gui
QT += statemachine

TEMPLATE = lib
DEFINES += SHELL_INTERACTIVE_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Private/process_state_private.cpp \
    Private/shell_interactive_process_private.cpp \
    Process_state.cpp \
    shell_interactive_process.cpp

HEADERS += \
    Private/process_state_private.h \
    Private/shell_interactive_process_private.h \
    Process_state.h \
    Shell_Interactive_global.h \
    shell_interactive.h \
    shell_interactive_process.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
