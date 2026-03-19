#ifndef IHM_AJOUT_H
#define IHM_AJOUT_H

#include <QMainWindow>
#include <QMessageBox>
#include <QPixmap>
#include "physique/data/physiquedatafactory.h"
#include "metier/entity/ordredefabrication.h"

namespace Ui {
class IHM_Ajout;
}

class IHM_Ajout : public QMainWindow
{
    Q_OBJECT

public:
    explicit IHM_Ajout(QWidget *parent = 0);
    ~IHM_Ajout();

private slots:
    void on_pushButton_Creation_clicked();

private:
    Ui::IHM_Ajout *ui;
    OrdreDeFabrication *of;
    OrdreDeFabricationDataService* sqlite;
};

#endif // IHM_AJOUT_H
