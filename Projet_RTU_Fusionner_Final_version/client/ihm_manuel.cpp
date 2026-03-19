#include "ihm_manuel.h"
#include "ui_ihm_manuel.h"
#include <windows.h>

IHM_manuel::IHM_manuel(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::IHM_manuel)
{
    ui->setupUi(this);
    this->rapid = false;
    this->marche=true;
    this->control = MetierFactory::getMaquetteService();

    this->testAlign = new QTimer(this);
    this->testPresence = new QTimer(this);
    this->testPosition = new QTimer(this);

    connect(testAlign,SIGNAL(timeout()),this,SLOT(centerSlot()));
    connect(testPresence,SIGNAL(timeout()),this,SLOT(presenceAnneauBasSlot()));
    connect(testPresence,SIGNAL(timeout()),this,SLOT(presenceAnneauHautSlot()));
    connect(testPosition,SIGNAL(timeout()),this,SLOT(positionStationSlot()));
    /*this->testAlign->start(50);
    this->testPresence->start(150);
    this->testPosition->start(300);*/
    ui->pushButton_Klaxon->setToolTip("Signal sonore");
}

IHM_manuel::~IHM_manuel()
{
    delete ui;
}


void IHM_manuel::on_Arret_clicked()
{
    this->control->rotationStop();
    this->ui->radioButton_active->setChecked(false);
    this->ui->radioButton_desactive->setChecked(true);
}

void IHM_manuel::on_pushButtonVerrouillerAnneaux_clicked()
{
    QMessageBox msgBox;
    msgBox.setWindowTitle("Avertissement");

    nbAnneauxBlanc=ui->spinBoxNbAnneauxBlanc->value();
    nbAnneauxNoirs=ui->spinBoxNbAnneauxNoirs->value();

    if((nbAnneauxBlanc==0 && nbAnneauxNoirs==0) || (nbAnneauxBlanc + nbAnneauxNoirs > 13)){

        msgBox.setText("Nombres saisis incorrects\n"
                       "Vous devez avoir au moins un anneau dans le reservoir\n"
                       "Le nombre d'anneaux total doit être inférieur ou égal à 12");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();

        qWarning("\n\t/!\\Nombres saisis incorrects/!\\\n  Vous devez avoir au moins un anneau dans le reservoir !");


    } else {

        msgBox.setText("Verrouillage actif\n");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
        msgBox.exec();

        qWarning("Verrouillage actif !");
        qWarning("Donnees saisies :\n%d anneaux blancs.\n%d anneaux noirs.\n", nbAnneauxBlanc,nbAnneauxNoirs);
        verouillageNbAnneaux=true;
        ui->spinBoxNbAnneauxBlanc->setEnabled(false);
        ui->spinBoxNbAnneauxNoirs->setEnabled(false);
        ui->checkBoxIsVerrouille->setChecked(true);
        ui->pushButtonVerrouillerAnneaux->setEnabled(false);
        ui->PanneauCtrl->setEnabled(true);

        this->testAlign->start(50);
        this->testPresence->start(150);
        this->testPosition->start(300);


    }


}

void IHM_manuel::on_bouton_RotDroite_clicked()
{
    this->control->rotationStop();
    if(this->rapid){
        this->control->modeRapide(true);
    }else{
        this->control->modeRapide(false);
    }
    this->control->rotationHoraireAntihoraire(true);
    Sleep(1100);
    this->testAlign->start(50);
}

void IHM_manuel::on_pushButtonDragNoir_clicked()
{
    QMessageBox msgBox;
    msgBox.setWindowTitle("Avertissement");

    if(this->control->presenceAnneauHaut()){

        msgBox.setText("La station est remplie\n"
                       "Vous ne pouvez pas \n"
                       "lâcher plus de 2\n"
                       "anneaux par stations");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();

    } else {

        if(nbAnneauxNoirs > 0){

            this->control->dragAnneau(false);
            qWarning("Lacher d'anneau noir en cours");
            nbAnneauxNoirs--;
            qWarning("Il reste encore %d anneaux noirs dans le réservoir", nbAnneauxNoirs);
            this->ui->spinBoxNbAnneauxNoirs->setValue(nbAnneauxNoirs);

        } else {
            this->control->klaxon();
            msgBox.setText("Il n'y à plus d'anneaux noirs dans le réservoir");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
            msgBox.exec();

        }
    }
}

void IHM_manuel::on_pushButtonDragWhite_clicked()
{
    QMessageBox msgBox;
    msgBox.setWindowTitle("Avertissement");

    if(this->control->presenceAnneauHaut()){

        msgBox.setText("La station est remplie\n"
                       "Vous ne pouvez pas \n"
                       "lâcher plus de 2\n"
                       "anneaux par stations");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();

    } else {

        if(nbAnneauxBlanc > 0){

            this->control->dragAnneau(true);
            qWarning("Lacher d'anneau blanc en cours");
            nbAnneauxBlanc--;
            qWarning("Il reste encore %d anneaux blancs dans le réservoir", nbAnneauxBlanc);
            this->ui->spinBoxNbAnneauxBlanc->setValue(nbAnneauxBlanc);

        } else {
            this->control->klaxon();
            msgBox.setText("Il n'y à plus d'anneaux blancs dans le réservoir");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
            msgBox.exec();


        }
    }
}

void IHM_manuel::on_radioButton_active_clicked()
{
    qWarning("Mode rapide activé");
    this->rapid = true;
    this->control->modeRapide(true);
}

void IHM_manuel::on_radioButton_desactive_clicked()
{
    qWarning("Mode rapide désactivé");
    this->control->modeRapide(false);
    this->rapid = false;
}

void IHM_manuel::centerSlot()
{
    if(this->control->getPositionStation() != 0){
        this->control->modeRapide(false);
    }
    if(this->control->isCentrer()){
        this->ui->ledAlign->setChecked(true);
        this->ui->pushButtonDragNoir->setEnabled(true);
        this->ui->pushButtonDragWhite->setEnabled(true);

        this->control->rotationStop();
        this->testAlign->stop();
        qWarning("Stop !!");
    }else{
        this->ui->ledAlign->setChecked(false);
        this->ui->pushButtonDragNoir->setEnabled(false);
        this->ui->pushButtonDragWhite->setEnabled(false);
    }
}

void IHM_manuel::presenceAnneauBasSlot()
{
    if(this->control->presenceAnneauBas()){
        this->ui->ledBasNoir->setChecked(true);
        if(this->control->presenceAnneauBasBlanc()){
            this->ui->ledBasBlanc->setChecked(true);
        }else{
            this->ui->ledBasBlanc->setChecked(false);
        }
    }else{
        this->ui->ledBasNoir->setChecked(false);
        this->ui->ledBasBlanc->setChecked(false);
    }
}

void IHM_manuel::presenceAnneauHautSlot()
{
    if(this->control->presenceAnneauHaut()){
        this->ui->ledHautNoir->setChecked(true);
        if(this->control->presenceAnneauHautBlanc()){
            this->ui->ledHautBlanc->setChecked(true);
        }else{
            this->ui->ledHautBlanc->setChecked(false);
        }
    }else{
        this->ui->ledHautNoir->setChecked(false);
        this->ui->ledHautBlanc->setChecked(false);

    }
}

void IHM_manuel::positionStationSlot()
{
    QString pos = QString::number(this->control->getPositionStation());
    ui->lineEditPosition->setText(pos);
}

void IHM_manuel::on_bouton_RotGauche_clicked()
{
    this->control->rotationStop();
    if(this->rapid){
        this->control->modeRapide(true);
    }else{
        this->control->modeRapide(false);
    }
    this->control->rotationHoraireAntihoraire(false);
    Sleep(1100);
    this->testAlign->start(50);
}

void IHM_manuel::on_pushButton_Klaxon_clicked()
{
    this->control->klaxon();
}
