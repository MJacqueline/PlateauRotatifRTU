#ifndef IHM_SUPPRESSION_H
#define IHM_SUPPRESSION_H

#include <QMainWindow>
#include <QMessageBox>
#include <QIntValidator>
#include "physique/data/physiquedatafactory.h"

namespace Ui {
class IHM_suppression;
}

class IHM_suppression : public QMainWindow
{
    Q_OBJECT

public:
    explicit IHM_suppression(QWidget *parent = 0);
    ~IHM_suppression();
    void setOF_ID(OrdreDeFabrication of);

private slots:
    void on_pushButton_Suppression_clicked();

private:
    Ui::IHM_suppression *ui;
    OrdreDeFabrication *of;
    OrdreDeFabricationDataService* sqlite;
};

#endif // IHM_SUPPRESSION_H
