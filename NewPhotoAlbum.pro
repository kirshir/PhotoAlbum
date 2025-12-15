QT += core gui widgets

CONFIG += c++17

TARGET = NewPhotoAlbum
TEMPLATE = app

SOURCES += \
    main.cpp \
    user.cpp \
    photo.cpp \
    album.cpp \
    tag.cpp \
    photomanager.cpp \
    searchstrategy.cpp \
    tagsearchstrategy.cpp \
    datesearchstrategy.cpp \
    descriptionsearchstrategy.cpp \
    logindialog.cpp \
    mainwindow.cpp \
    photoviewer.cpp \
    photopropertiesdialog.cpp \
    searchresultsdialog.cpp \
    albumdialog.cpp \
    usermanager.cpp

HEADERS += \
    user.h \
    photo.h \
    album.h \
    tag.h \
    photomanager.h \
    searchstrategy.h \
    tagsearchstrategy.h \
    datesearchstrategy.h \
    descriptionsearchstrategy.h \
    logindialog.h \
    mainwindow.h \
    photoviewer.h \
    photopropertiesdialog.h \
    searchresultsdialog.h \
    albumdialog.h \
    usermanager.h

FORMS += \
    logindialog.ui \
    mainwindow.ui \
    photoviewer.ui \
    photopropertiesdialog.ui \
    searchresultsdialog.ui \
    albumdialog.ui
