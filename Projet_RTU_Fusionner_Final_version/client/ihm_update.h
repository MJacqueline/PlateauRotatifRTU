#ifndef IHM_UPDATE_H
#define IHM_UPDATE_H

#include <QMainWindow>
#include <QMessageBox>
#include "metier/entity/ordredefabrication.h"
#include "physique/data/physiquedatafactory.h"

namespace Ui {
class IHM_Update;
}

class IHM_Update : public QMainWindow
{
    Q_OBJECT

public:
    explicit IHM_Update(QWidget *parent = 0);
    ~IHM_Update();
    void setOF(OrdreDeFabrication of);

private slots:
    void on_pushButton_MAJ_clicked();

private:
    Ui::IHM_Update *ui;
    OrdreDeFabrication of;
    OrdreDeFabricationDataService* sqlite;
};

#endif // IHM_UPDATE_H
