#-------------------------------------------------
#
# Project created by QtCreator 2019-03-12T15:39:44
#
#-------------------------------------------------

QT       += core gui sql network testlib websockets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Projet_RTU_Fusionner
TEMPLATE = app


SOURCES += main.cpp \
    client/ihm_ajout.cpp \
    client/ihm_automatique.cpp \
    client/ihm_manuel.cpp \
    client/ihm_principal.cpp \
    client/ihm_suppression.cpp \
    client/param_ni.cpp \
    metier/entity/ordredefabrication.cpp \
    physique/carte_ni.cpp \
    physique/data/ordredefabricationdataservicesqliteimpl.cpp \
    physique/data/sqlservice.cpp \
    client/led.cpp \
    client/widgetwithbackground.cpp \
    client/ihm_update.cpp \
    physique/serverjsonrpc.cpp \
    physique/data/physiquedatafactory.cpp \
    metier/maquetteserviceimpl.cpp \
    metier/metierfactory.cpp \
    metier/modeautomatiqueserviceimpl.cpp

HEADERS  += \
    client/ihm_ajout.h \
    client/ihm_automatique.h \
    client/ihm_manuel.h \
    client/ihm_principal.h \
    client/ihm_suppression.h \
    client/param_ni.h \
    metier/entity/ordredefabrication.h \
    physique/carte_ni.h \
    physique/NIDAQmx.h \
    physique/data/ordredefabricationdataservice.h \
    physique/data/ordredefabricationdataservicesqliteimpl.h \
    physique/data/physiquedatafactory.h \
    physique/data/sqlservice.h \
    metier/metierfactory.h \
    client/led.h \
    client/widgetwithbackground.h \
    client/ihm_update.h \
    physique/serverjsonrpc.h \
    metier/maquetteservice.h \
    metier/maquetteserviceimpl.h \
    metier/modeautomatiqueservice.h \
    metier/modeautomatiqueserviceimpl.h

FORMS    += \
    client/ihm_ajout.ui \
    client/ihm_automatique.ui \
    client/ihm_manuel.ui \
    client/ihm_principal.ui \
    client/ihm_suppression.ui \
    client/param_ni.ui \
    client/ihm_update.ui

CONFIG += c++14
MOBILITY = 

INCLUDEPATH += "C:/Qt_AnalogWidgets/analogwidgets"
INCLUDEPATH += "../Projet_RTU_Fusionner_Final_version/jsonrpc/include"

LIBS += -L../Projet_RTU_Fusionner_Final_version/physique -lNIDAQmx
LIBS += ../Projet_RTU_Fusionner_Final_version/jsonrpc/lib/libjsonrpcd.lib

RESOURCES += \
    img.qrc

