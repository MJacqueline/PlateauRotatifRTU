#include "ihm_automatique.h"
#include "ui_ihm_automatique.h"

IHM_automatique::IHM_automatique(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::IHM_automatique)
{
    ui->setupUi(this);
    this->sql = PhysiqueDataFactory::getSQLService();
    this->table = new QSqlTableModel();
    this->ajout = new IHM_Ajout();
    this->automatique = MetierFactory::getModeAutomatiqueService();
    srand(time(NULL));
    this->pause = false;
    this->of.setCommande(NULL);
    this->of.setDate(NULL);
    this->of.setId(NULL);

    this->sql->connexionBase();
    this->table->setTable("ordredefabrication");
    this->table->setEditStrategy(QSqlTableModel::OnFieldChange);
    this->table->select();
    this->ui->tableView_OF->setModel(table);
    this->ui->tableView_OF->resizeColumnsToContents();
    this->ui->tableView_OF->show();
    this->sql->deconnexionBase();
}

IHM_automatique::~IHM_automatique()
{
    delete ui;
}

void IHM_automatique::on_pushButton_Ajout_clicked()
{
    this->ajout->show();
}

void IHM_automatique::on_pushButton_Supression_clicked()
{
    QMessageBox msgBox;
    if((this->of.getId() != NULL) && (this->of.getId() != 0)){
        this->supression = new IHM_suppression();
        this->supression->setOF_ID(this->of);
        this->supression->show();
    } else {
        msgBox.setText("ID Invalid");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();
    }

}

void IHM_automatique::on_pushButton_Actualiser_clicked()
{
    this->sql->connexionBase();
    this->table->select();
    this->ui->tableView_OF->resizeColumnsToContents();
    this->ui->tableView_OF->show();
    this->sql->deconnexionBase();

}

void IHM_automatique::on_pushButton_Demarrer_clicked()
{
    QMessageBox msgBox;
    if(this->of.getCommande().size() != 23){
        msgBox.setText("Commande Invalid");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();
    }else {
        this->automatique->setOF(of);
        //this->automatique->start();

    }

}


void IHM_automatique::on_pushButton_Arret_clicked()
{
    this->automatique->arretOF();
}

void IHM_automatique::on_pushButton_Pause_clicked()
{
    if(!pause){
        this->automatique->setPause(true);
        this->ui->pushButton_Pause->setText("Reprise");
        this->pause = true;
    }else{
        this->automatique->setPause(false);
        this->ui->pushButton_Pause->setText("Pause");
        this->pause = false;
    }
}

void IHM_automatique::on_tableView_OF_clicked(const QModelIndex &index)
{
    QMessageBox msgBox;
    QString command, commandPremierChar;
    int taille;
    char c;
    command = index.data().toByteArray();
    commandPremierChar = command.section(".",0,0);
    if(commandPremierChar.size() != 1){
        commandPremierChar = command.section(" ",0,0);
        if((commandPremierChar.size() <= 8) && (commandPremierChar.size() >= 5)){
            this->of.setDate(command);
            msgBox.setText("Date sélectionnée");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
            msgBox.exec();
        }else if (commandPremierChar.size() >= 2 && commandPremierChar.size() <= 3){
            this->of.setId(command.toInt());
            msgBox.setText("ID sélectionné");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
            msgBox.exec();
        }else{
            msgBox.setText("Sélection Invalid");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
            msgBox.exec();
        }
    }else{
        c = *commandPremierChar.toLatin1().data();
        taille = command.size();
        if((taille == 23) && (c == 'B' || c =='N' || c=='R')){
            this->of.setCommande(command);
            msgBox.setText("Commande sélectionnée");
            msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
            msgBox.exec();
        }else{
            switch (c){
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                this->of.setId(commandPremierChar.toInt());
                msgBox.setText("ID sélectionné");
                msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy.jpg"));
                msgBox.exec();
                break;
            default :
                msgBox.setText("Sélection Invalid");
                msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
                msgBox.exec();
                break;
            }
        }
    }


}

void IHM_automatique::on_pushButton_Update_clicked()
{
    QMessageBox msgBox;
    if(this->of.getCommande() != NULL && this->of.getDate() != NULL && this->of.getId() != NULL ){
        this->update = new IHM_Update();
        this->update->setOF(this->of);
        this->update->show();
    } else {
        msgBox.setText("Erreur sur l'OF (ID, Date ou Commande manquant)");
        msgBox.setIconPixmap(QPixmap(":/fallout/vault_boy_negative.jpg"));
        msgBox.exec();
    }

}

void IHM_automatique::on_pushButton_Aleatoire_clicked()
{
    int alea;
    char anneau;
    QString commande;
    OrdreDeFabrication of;
    for(int i = 0 ; i < 6; i++){

        alea = rand()%2;
        switch (alea){
        case 0:
            anneau = 'B';
            break;
        case 1:
            anneau = 'N';
            break;
        default:
            break;
        }
        commande.append(anneau);
        commande.append('.');
        alea = rand()%3;
        switch (alea){
        case 0:
            anneau = 'B';
            break;
        case 1:
            anneau = 'N';
            break;
        case 2:
            anneau = 'R';
            break;
        }
        commande.append(anneau);
        if(i !=5){
            commande.append('/');
        }
    }
    of.setCommande(commande);
    of.setId(200);
    of.setDate(QDateTime::currentDateTime().toString("dddd dd MMMM yyyy"));
    qWarning("%s", commande.toLatin1().data());
    this->automatique->setOF(of);
    //this->automatique->start();
}

void IHM_automatique::on_pushButton_Jeux_clicked()
{

}
