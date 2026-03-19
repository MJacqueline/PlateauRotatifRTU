#ifndef CONTROLE_NI_MANUEL_H
#define CONTROLE_NI_MANUEL_H

#include <QString>
#include <QDebug>
#include "physique/carte_ni.h"
#include "physique/data/physiquedatafactory.h"

class Controle_ni_manuel
{
public:
    Controle_ni_manuel();

    void rotationStop();
    void klaxon();
    void rotationHoraireAntihoraire(bool sens); //true= Horaire / false= AntiHoraire
    void dragAnneau(bool couleur);              //true= blanc   / false= noir
    void modeRapide(bool fast);                 //true= rapide  / false= pas rapide
    int getPositionStation();
    bool config();

    bool presenceAnneauBas();       //Anneau ou pas
    bool presenceAnneauHaut();      //Anneau ou pas
    bool presenceAnneauBasBlanc();  //Anneau blanc
    bool presenceAnneauHautBlanc(); //Anneau blanc
    bool isCentrer();               //Si la station est centrée par rapport au dropper

    //Sorties
    void setRh(int rHoraire);
    void setRah(int rAntiHoraire);
    void setF(int faster);
    void setlB(int lacherBlanc);
    void setlN(int lacherNoir);
    void setpP(int pouetPouet);

    //Entrées
    void setS0(int sensor0);
    void setS1(int sensor1);
    void setS2(int sensor2);
    void setCentrer(int centre);
    void setPresenceHaut(int pHaut);
    void setPresenceBas(int pBas);
    void setCouleurBas(int cBas);
    void setCouleurHaut(int cHaut);

    //Carte
    void setPortOutput(QString output);
    void setPortInput(QString input);

private:

    QString portOutput;
    QString portInput;
    QString dataPure;
    int positionStation(); //led 1= 2^0 / led 2= 2^1 / led 3= 2^2
    CarteNI *carte;
    int code;

    //sorties
    int rh;     //Rotation Horaire
    int rah;    //Rotation Anti-Horaire
    int f;      //Mode rapide #FasterDaddy
    int lB;     //Lacher Blanc
    int lN;     //Lacher Noir
    int pP;     //Pouet Pouet

    //entrées
    int s0;     //Sensor 0
    int s1;     //Sensor 1
    int s2;     //Sensor 2
    int centrer;
    int presenceHaut;
    int presenceBas;
    int couleurBas;
    int couleurHaut;


};

#endif // CONTROLE_NI_MANUEL_H
