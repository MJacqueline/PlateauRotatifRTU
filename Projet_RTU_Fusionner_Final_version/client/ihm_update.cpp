#include "ihm_update.h"
#include "ui_ihm_update.h"

IHM_Update::IHM_Update(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::IHM_Update)
{
    ui->setupUi(this);
    this->sqlite = PhysiqueDataFactory::getOrdreDeFabricationDataService();
}

IHM_Update::~IHM_Update()
{
    delete ui;
}

void IHM_Update::setOF(OrdreDeFabrication of)
{
    this->of.setCommande(of.getCommande());
    this->of.setDate(of.getDate());
    this->of.setId(of.getId());
    this->ui->lineEdit_Commande->setText(this->of.getCommande());
    this->ui->lineEdit_Date->setText(this->of.getDate());
    this->ui->lineEdit_ID->setText(QString::number(this->of.getId()));
}

void IHM_Update::on_pushButton_MAJ_clicked()
{
    QMessageBox msgBox;

    this->of.setCommande(this->ui->lineEdit_Commande->text());
    this->of.setDate(this->ui->lineEdit_Date->text());
    this->of.setId(this->ui->lineEdit_ID->text().toInt());
    if(this->sqlite->updateOF(this->of)){
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
        msgBox.setText("OF mis à jour");
        msgBox.exec();
    } else {
        msgBox.setText("OF non mis à jour");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();
    }

}
