QT       += core gui sql charts network serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    arduino.cpp \
    clients.cpp \
    connection.cpp \
    gclient.cpp \
    main.cpp

HEADERS += \
    arduino.h \
    clients.h \
    connection.h \
    gclient.h \
    smssender.h

FORMS += \
    gclient.ui

RESOURCES += \
    mm.qrc \
    ressource.qrc

# Déploiement
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
