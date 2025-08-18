QT -= gui

TEMPLATE = lib
DEFINES += FILE_SEARCHER_LIBRARY

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    File_Searcher.cpp \
    Private/File_SearcherPrivate.cpp \
    Private/File_Searcher_Worker.cpp

HEADERS += \
    File_Searcher_global.h \
    File_Searcher.h \
    Private/File_SearcherPrivate.h \
    Private/File_Searcher_Worker.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target
