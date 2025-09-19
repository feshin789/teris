QT       += core gui
QT +=multimedia
QT += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    gamecontinue.cpp \
    main.cpp\
    gameintroduce.cpp \
    loginwidget.cpp \
    mainwindow.cpp \
    Item.cpp \
    GameArea.cpp \
    NextArea.cpp \
    menu.cpp \
    patternchoose.cpp \
    rankinglist.cpp \
    register.cpp\
    doubleplayer.cpp\
    gamearea2.cpp\
    nextarea2.cpp


HEADERS  += \
    gamecontinue.h \
    mainwindow.h \
    Item.h \
    GameArea.h \
    NextArea.h \
    gameintroduce.h \
    loginwidget.h \
    menu.h \
    patternchoose.h \
    rankinglist.h \
    register.h\
    doubleplayer.h\
    gamearea2.h\
    nextarea2.h

FORMS    += \
    gamecontinue.ui \
    mainwindow.ui \
    gameintroduce.ui \
    loginwidget.ui \
    menu.ui \
    patternchoose.ui \
    rankinglist.ui \
    register.ui\
    doubleplayer.ui


RESOURCES += \
    images.qrc

RC_FILE = app.rc


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
