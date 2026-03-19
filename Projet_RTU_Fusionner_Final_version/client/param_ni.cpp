#include "param_ni.h"
#include "ui_param_ni.h"


param_ni::param_ni(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::param_ni)
{
    ui->setupUi(this);
    this->carteNI = PhysiqueDataFactory::getCarteNI();
    this->control = MetierFactory::getMaquetteService();

    if(this->verrouillageNiActif == true){
        ui->pushButtonVerrouillerNbNI->setEnabled(false);
    } else {
        ui->pushButtonVerrouillerNbNI->setEnabled(true);
    }
}

param_ni::~param_ni()
{
    delete ui;
}

void param_ni::on_pushButtonInput_clicked()
{
    int i, code;
    QString s;
    
    carteNI->lireDI(dataLu,8);
    for(i = 7; i >= 0; i--){
        qWarning("%u", dataLu[i]);
        s.append(dataLu[i]+0x30);
    }
    ui->lineEditStatus->setText("OK");
    qWarning("%s", s.toLatin1().data());
    ui->lineEditValeursLues->setText(s);
    s.clear();
    
    qWarning("%s",carteNI->getMsgErreur(code));
    ui->lineEditStatus->setText("Erreur");
    
}

void param_ni::on_pushButtonOuput_clicked()
{
    int i;
    for(i = 7; i >= 0; i--){
        dataLu[i] = ui->lineEditValeursEcrites->text().toLatin1().data()[i] - 0x30;
    }
    carteNI->ecrireDO(dataLu);
}

void param_ni::on_pushButtonValider_clicked()
{
    QMessageBox msgBox;
    if(this->verrouillageNiActif == false){
        

        msgBox.setWindowIcon(QPixmap(":/fallout/erreur.jpg"));
        msgBox.setWindowTitle("Avertissement");
        msgBox.setText("Le nombre de cartes NI\n"
                       "n'a pas été indiqué !\n"
                       "Veuillez les indiquer\n"
                       "avant de continuer la\n"
                       "procédure de configuration");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();
        
    } else {
        
        if(nbNi == 1) { //Si le nombre de carte NI est configuré sur 1
            //(La fonction rapide et rotation anti-horaire seront indisponibles)

            
        } else {        //Si le nombre de carte NI est configuré sur 2 (Toutes les fonctions seront dispo.)
            
            //Sorties
            this->control->setRah(ui->spinBoxRotationAntiHoraire->value());
            this->control->setpP(ui->spinBoxPouetPouet->value());
            
        }
        
        //Sorties
        this->control->setRh(ui->spinBoxRotationHoraire->value());
        this->control->setF(ui->spinBoxModeRapide->value());
        this->control->setlB(ui->spinBoxLacherBlanc->value());
        this->control->setlN(ui->spinBoxLacherNoir->value());
        
        //Entrées
        this->control->setS0(ui->spinBoxSensor0->value());
        this->control->setS1(ui->spinBoxSensor1->value());
        this->control->setS2(ui->spinBoxSensor2->value());
        this->control->setCentrer(ui->spinBoxCentre->value());
        this->control->setPresenceHaut(ui->spinBoxPresenceHaut->value());
        this->control->setPresenceBas(ui->spinBoxPresenceBas->value());
        this->control->setCouleurBas(ui->spinBoxCouleurBas->value());
        this->control->setCouleurHaut(ui->spinBoxCouleurHaut->value());
        
        //Carte
        this->control->setPortOutput(ui->lineEditCarteSortie->text());
        this->control->setPortInput(ui->lineEditCarteEntree->text());
        
        this->control->config();
        
        msgBox.setText("Port définit avec succès\n");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
        msgBox.exec();
    }
    
}

void param_ni::on_pushButtonVerrouillerNbNI_clicked()
{
    
    this->nbNi = ui->spinBoxNbCarteNI->value();
    
    if(this->nbNi == 1){
        
        ui->spinBoxPouetPouet->setEnabled(false);
        ui->spinBoxRotationAntiHoraire->setEnabled(false);

        
    } else {
        
        //I think this case will be empty
        
    }
    this->verrouillageNiActif = true;
    QMessageBox msgBox;
    msgBox.setWindowIcon(QPixmap(":/fallout/init.jpg"));
    msgBox.setWindowTitle("Verrouillage");
    msgBox.setText("Nombre de carte NI défini\n"
                   "Vous pouvez changer ce nombre\n"
                   "à tout moment.");
    msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
    msgBox.exec();
    ui->cadenas->setEnabled(false);
    ui->pushButtonVerrouillerNbNI->setEnabled(false);

    
    
}

void param_ni::on_pushButtonReset_clicked()
{

    this->carteNI->clearTacheDI();
    this->carteNI->clearTacheDO();
    ui->cadenas->setEnabled(true);
    ui->pushButtonVerrouillerNbNI->setEnabled(true);
    this->verrouillageNiActif = false;

}
