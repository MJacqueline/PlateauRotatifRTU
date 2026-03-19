#include "ihm_principal.h"
#include "ui_ihm_principal.h"

IHM_principal::IHM_principal(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::IHM_principal)
{

    ui->setupUi(this);
    this->automatique = new IHM_automatique();
    this->manuel = new IHM_manuel();
    this->param = new param_ni();
    connect(&s, SIGNAL(isConnect(bool)), this, SLOT(majConnexion(bool)));
    s.startServer(nullptr);
    this->isServeurActif = true;
}

IHM_principal::~IHM_principal()
{
    delete ui;
}

void IHM_principal::on_pushButto_Manuel_clicked()
{
    this->manuel->show();
}

void IHM_principal::on_pushButton_Automatique_clicked()
{
    this->automatique->show();
}

void IHM_principal::on_pushButtonParam_NI_clicked()
{
    this->param->show();
    this->ui->pushButton_Automatique->setEnabled(true);
    this->ui->pushButto_Manuel->setEnabled(true);
}

void IHM_principal::majConnexion(bool etat)
{
    qWarning("connexion = %s", (etat == true)?"on":"off");
}

void IHM_principal::on_pushButton_Serveur_clicked()
{
    if( isServeurActif == false){
        isServeurActif= true;
        this->ui->pushButton_Serveur->setText("Arrêt serveur");
        s.startServer(nullptr);
    } else {
        isServeurActif= false;
        this->ui->pushButton_Serveur->setText("Démarrage serveur");
        s.stopServer();
    }
}
