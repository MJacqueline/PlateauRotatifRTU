#ifndef MAQUETTESERVICE_H
#define MAQUETTESERVICE_H

#include <QObject>

class MaquetteService
{
public:
    MaquetteService(){}
    virtual void rotationStop() = 0;
    virtual void klaxon() = 0;
    virtual void rotationHoraireAntihoraire(bool sens) = 0; //true= Horaire / false= AntiHoraire
    virtual void dragAnneau(bool couleur) = 0;              //true= blanc   / false= noir
    virtual void modeRapide(bool fast) = 0;                 //true= rapide  / false= pas rapide
    virtual int getPositionStation() = 0;
    virtual bool config() = 0;

    virtual bool presenceAnneauBas() = 0;       //Anneau ou pas
    virtual bool presenceAnneauHaut() = 0;      //Anneau ou pas
    virtual bool presenceAnneauBasBlanc() = 0;  //Anneau blanc
    virtual bool presenceAnneauHautBlanc() = 0; //Anneau blanc
    virtual bool isCentrer() = 0;               //Si la station est centrée par rapport au dropper
	
	//Sorties
    virtual void setRh(int rHoraire) = 0;
    virtual void setRah(int rAntiHoraire) = 0;
    virtual void setF(int faster) = 0;
    virtual void setlB(int lacherBlanc) = 0;
    virtual void setlN(int lacherNoir) = 0;
    virtual void setpP(int pouetPouet) = 0;

    //Entrées
    virtual void setS0(int sensor0) = 0;
    virtual void setS1(int sensor1) = 0;
    virtual void setS2(int sensor2) = 0;
    virtual void setCentrer(int centre) = 0;
    virtual void setPresenceHaut(int pHaut) = 0;
    virtual void setPresenceBas(int pBas) = 0;
    virtual void setCouleurBas(int cBas) = 0;
    virtual void setCouleurHaut(int cHaut) = 0;

    //Carte
    virtual void setPortOutput(QString output) = 0;
    virtual void setPortInput(QString input) = 0;

};

#endif // MAQUETTESERVICE_H
