#ifndef IHM_PRINCIPAL_H
#define IHM_PRINCIPAL_H

#include <QMainWindow>
#include "ihm_automatique.h"
#include "ihm_manuel.h"
#include "param_ni.h"
#include "physique/serverjsonrpc.h"

namespace Ui {
class IHM_principal;
}

class IHM_principal : public QMainWindow
{
    Q_OBJECT

public:
    explicit IHM_principal(QWidget *parent = 0);
    ~IHM_principal();

private slots:

    void on_pushButto_Manuel_clicked();
    void on_pushButton_Automatique_clicked();
    void on_pushButtonParam_NI_clicked();
    void majConnexion(bool etat);
    void on_pushButton_Serveur_clicked();

private:
    Ui::IHM_principal *ui;
    param_ni *param;
    IHM_automatique *automatique;
    IHM_manuel *manuel;
    ServerJsonRPC s;
    bool isServeurActif;

};

#endif // IHM_PRINCIPAL_H
