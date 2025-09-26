QT       += core gui
QT       += core gui network sql printsupport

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
    connexion.cpp \
    email.cpp \
    emailgenerator.cpp \
    evennement.cpp \
    filtre.cpp \
    historique.cpp \
    main.cpp \
    mainwindow.cpp \
    participant.cpp \
    security.cpp \
    sponso.cpp \
    staff.cpp \
    vocale.cpp

HEADERS += \
    connexion.h \
    email.h \
    emailgenerator.h \
    evennement.h \
    filtre.h \
    historique.h \
    mainwindow.h \
    participant.h \
    security.h \
    sponso.h \
    staff.h \
    vocale.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
