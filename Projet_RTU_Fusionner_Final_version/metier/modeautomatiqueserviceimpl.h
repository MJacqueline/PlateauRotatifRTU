#ifndef ModeAutomatiqueServiceImpl_H
#define ModeAutomatiqueServiceImpl_H


#include <Windows.h>
#include <QThread>
#include <QMessageBox>
#include "modeautomatiqueservice.h"
#include "maquetteservice.h"
#include "entity/ordredefabrication.h"
#include "metierfactory.h"

class ModeAutomatiqueServiceImpl : public QThread, public ModeAutomatiqueService //
{
    Q_OBJECT
public:
    ModeAutomatiqueServiceImpl();

public slots :
    void demarrer(OrdreDeFabrication of);
    void myrun();
    void run();
    void setOF(OrdreDeFabrication of);
    void arretOF();
    void pauseOF();
    void setPause(bool pause);
    void envoiOF(QString s1);

private:

    MaquetteService *controle;
    OrdreDeFabrication of;
    bool arret;
    bool pause;
};

#endif // ModeAutomatiqueServiceImpl_H
