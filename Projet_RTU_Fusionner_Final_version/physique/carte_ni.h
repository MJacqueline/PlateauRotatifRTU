#ifndef CARTE_NI_H
#define CARTE_NI_H

#include <windows.h>
#include "NIDAQmx.h"

class CarteNI
{
private:
    char device[256];			// ex: /Dev1/port0 ou /Dev0/ao0
    char msgErreur[2048];
    int error;

    TaskHandle taskHandleDI;	// handle pour Entrées Numériques
    TaskHandle taskHandleDO;	// handle pour Sorties Numériques
    TaskHandle taskHandleAI;	// handle pour les Entrées analogiques
    TaskHandle taskHandleAO;	// handle pour les sorties analogiques

public:
    CarteNI();
    ~CarteNI();

    int initTacheDI();
    int initTacheDO();
    //int initTacheAI();
    //int initTacheAO();

    int clearTacheDI(void);
    int clearTacheDO(void);
   // int clearTacheAI(void);
    //int clearTacheAO(void);

    int lireDI(unsigned char* dataLu, int nbVal);
    int ecrireDO(unsigned char* tab);
    //int lireAI(double* valIn, int nbVal);
    //int ecrireAO(double* tab);

    void setDevice(char* nomDevice);
    char* getMsgErreur(int code);

};

#endif // CARTE_NI_H
