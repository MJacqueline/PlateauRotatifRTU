#include "ihm_suppression.h"
#include "ui_ihm_suppression.h"

IHM_suppression::IHM_suppression(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::IHM_suppression)
{
    ui->setupUi(this);
    this->ui->lineEdit_ID_OF->setValidator(new QIntValidator (0, 100, this));
    this->sqlite = PhysiqueDataFactory::getOrdreDeFabricationDataService();
    this->of = new OrdreDeFabrication();
}

IHM_suppression::~IHM_suppression()
{
    delete ui;
}

void IHM_suppression::setOF_ID(OrdreDeFabrication of)
{
    this->of->setId(of.getId());
    this->ui->lineEdit_ID_OF->setText(QString::number(this->of->getId()));
}

void IHM_suppression::on_pushButton_Suppression_clicked()
{
    QMessageBox msgBox;
    QString s1;
    int id;
    s1 = this->ui->lineEdit_ID_OF->text();
    id = s1.toInt();
    this->of->setId(id);

    if( s1 == "" || s1 == NULL ){
        msgBox.setText("Veuillez entrer une valeur");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();
    } else {
        if(this->sqlite->removeOF(*of)){
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
            msgBox.setText("OF supprimé");
            msgBox.exec();
        } else {
            msgBox.setText("OF non supprimé");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
            msgBox.exec();
        }


    }
}
