#ifndef IHM_MANUEL_H
#define IHM_MANUEL_H

#include <QDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QtCore>
#include <Windows.h>
#include "param_ni.h"
#include "metier/metierfactory.h"




namespace Ui {
class IHM_manuel;
}

class IHM_manuel : public QDialog
{
    Q_OBJECT

public:

    explicit IHM_manuel(QWidget *parent = 0);
    ~IHM_manuel();

private slots:

    void on_Arret_clicked();
    void on_pushButtonVerrouillerAnneaux_clicked();
    void on_bouton_RotDroite_clicked();
    void on_pushButtonDragNoir_clicked();
    void on_pushButtonDragWhite_clicked();
    void on_radioButton_active_clicked();
    void on_radioButton_desactive_clicked();
    void on_bouton_RotGauche_clicked();
    void on_pushButton_Klaxon_clicked();

private:
    Ui::IHM_manuel *ui;

    MaquetteService *control;

    int nbAnneauxBlanc=0;
    int nbAnneauxNoirs=0;

    bool marche= false;                 //Si le bouton marche/arrêt à été préssé
    bool isAlign;                       //Si le pilone est aligné au dropper
    bool rapid;                         //Mode rapide activé ou pas

          //Ces deux booléens sont necessaires au devérouillage du panneau de contrôle
    bool verouillageNbAnneaux= false;   //Si le vérrouillage du nombre d'anneaux est actif
    bool niConnecte= false;             //Si la carte ou les cartes NI sont connectées
    QTimer *testAlign;
    QTimer *testPresence;
    QTimer *testPosition;

public slots:

    void centerSlot();
    void presenceAnneauBasSlot();
    void presenceAnneauHautSlot();
    void positionStationSlot();

};

#endif // IHM_MANUEL_H
