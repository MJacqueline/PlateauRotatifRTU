#ifndef ModeAutomatiqueService_H
#define ModeAutomatiqueService_H

#include "metier/entity/ordredefabrication.h"

class ModeAutomatiqueService
{

public:

    ModeAutomatiqueService(){}

    virtual void demarrer(OrdreDeFabrication of) = 0;
    virtual void myrun() = 0;
    virtual void setOF(OrdreDeFabrication of) = 0;
    virtual void arretOF() = 0;
    virtual void pauseOF() = 0;
    virtual void setPause(bool pause) = 0;
    virtual void envoiOF(QString s1) = 0;

};

#endif // ModeAutomatiqueService_H
