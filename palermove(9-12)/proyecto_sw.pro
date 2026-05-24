QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    subventana_colectivos.cpp \
    subventana_empezar.cpp \
    subventana_recuperar.cpp \
    subventana_registro.cpp \
    subventana_salir.cpp \
    subventana_usuario.cpp

HEADERS += \
    mainwindow.h \
    subventana_colectivos.h \
    subventana_empezar.h \
    subventana_recuperar.h \
    subventana_registro.h \
    subventana_salir.h \
    subventana_usuario.h

FORMS += \
    mainwindow.ui \
    subventana_colectivos.ui \
    subventana_empezar.ui \
    subventana_recuperar.ui \
    subventana_registro.ui \
    subventana_salir.ui \
    subventana_usuario.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
