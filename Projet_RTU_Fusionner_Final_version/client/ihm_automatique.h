#ifndef IHM_AUTOMATIQUE_H
#define IHM_AUTOMATIQUE_H

#include <QMainWindow>
#include <cstdlib>
#include <stdlib.h>
#include <time.h>
#include <ctime>
#include <iostream>
#include <QDate>
#include <QSqlTableModel>
#include "ihm_ajout.h"
#include "ihm_suppression.h"
#include "ihm_update.h"
#include "metier/entity/ordredefabrication.h"
#include "metier/metierfactory.h"
#include "metier/modeautomatiqueserviceimpl.h"
#include "physique/data/sqlservice.h"



namespace Ui {
class IHM_automatique;
}

class IHM_automatique : public QMainWindow
{
    Q_OBJECT

public:
    explicit IHM_automatique(QWidget *parent = 0);
    ~IHM_automatique();

private slots:


    void on_pushButton_Ajout_clicked();

    void on_pushButton_Supression_clicked();

    void on_pushButton_Actualiser_clicked();

    void on_pushButton_Demarrer_clicked();

    void on_pushButton_Arret_clicked();

    void on_pushButton_Pause_clicked();

    void on_tableView_OF_clicked(const QModelIndex &index);

    void on_pushButton_Update_clicked();

    void on_pushButton_Aleatoire_clicked();

    void on_pushButton_Jeux_clicked();

private:
    Ui::IHM_automatique *ui;
    OrdreDeFabrication of;
    QSqlTableModel *table;
    ModeAutomatiqueService *automatique;
    SQLService *sql;
    IHM_Ajout *ajout;
    IHM_suppression *supression;
    IHM_Update *update;

    bool pause;
};

#endif // IHM_AUTOMATIQUE_H
