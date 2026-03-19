#ifndef PARAM_NI_H
#define PARAM_NI_H

#include <QWidget>
#include <QString>
#include <QMessageBox>
#include "ihm_manuel.h"
#include "physique/carte_ni.h"
#include "metier/metierfactory.h"
#include "metier/controle_ni_manuel.h"

namespace Ui {
class param_ni;
}

class param_ni : public QWidget
{
    Q_OBJECT

public:

    explicit param_ni(QWidget *parent = 0);
    ~param_ni();

private slots:

    void on_pushButtonInput_clicked();
    void on_pushButtonOuput_clicked();
    void on_pushButtonValider_clicked();
    void on_pushButtonVerrouillerNbNI_clicked();
    void on_pushButtonReset_clicked();

private:

    Ui::param_ni *ui;
    MaquetteService *control;
    CarteNI *carteNI;
    double data[8];
    unsigned char dataLu[8];
    int nbNi;
    bool verrouillageNiActif = false;

};

#endif // PARAM_NI_H
