#include "ihm_ajout.h"
#include "ui_ihm_ajout.h"

IHM_Ajout::IHM_Ajout(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::IHM_Ajout)
{
    ui->setupUi(this);
    this->of = new OrdreDeFabrication();
    this->sqlite = PhysiqueDataFactory::getOrdreDeFabricationDataService();
}

IHM_Ajout::~IHM_Ajout()
{
    delete ui;
}

void IHM_Ajout::on_pushButton_Creation_clicked()
{
    QMessageBox msgBox;

    QString dateCommande = "", s1, sDate = QDateTime::currentDateTime().toString("dddd dd MMMM yyyy");
    s1 = this->ui->lineEdit_Commande->text();
    if( s1 == "" || s1 == NULL){

        msgBox.setText("Veuillez entrer une valeur");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();

    } else {

        dateCommande.append(s1 + "+" + sDate);
        if(this->sqlite->ajoutOF(dateCommande)){
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
            msgBox.setText("OF ajouté");
            msgBox.exec();
        } else {
            msgBox.setText("OF non ajouté");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
            msgBox.exec();
        }

    }
}
