  #include "modeautomatiqueserviceimpl.h"

ModeAutomatiqueServiceImpl::ModeAutomatiqueServiceImpl()
{
    this->controle  = MetierFactory::getMaquetteService();
    this->arret = false;
    this->pause = false;
}

void ModeAutomatiqueServiceImpl::demarrer(OrdreDeFabrication of)
{
    QString commande = of.getCommande(), commandeStation, commandeEtage;
    char commandeDecrypter[6][2], anneau;

    int position, i = 6;

    for(int i = 0; i < 6; i++){
        commandeStation = commande.section("/",i,i);
        for(int j = 0; j < 2; j++){
            commandeEtage = commandeStation.section(".",j,j);
            commandeDecrypter[i][j] = *commandeEtage.toLatin1().data();
        }
    }

    while(this->controle->getPositionStation() == 0){
        this->controle->rotationHoraireAntihoraire(true);
    }
    this->controle->modeRapide(true);
    position = this->controle->getPositionStation();

    switch (position){

    case 1 :
        while(!this->controle->isCentrer() || position != 6){
            this->controle->rotationHoraireAntihoraire(true);
            position = this->controle->getPositionStation();
            if(position == 6){
                this->controle->modeRapide(false);
            }
        }
        this->controle->rotationStop();

        break;

    case 2 :
        while(!this->controle->isCentrer() || position != 6){
            this->controle->rotationHoraireAntihoraire(true);
            position = this->controle->getPositionStation();
            if(position == 6){
                this->controle->modeRapide(false);
            }
        }
        this->controle->rotationStop();

        break;

    case 3 :
        while(!this->controle->isCentrer() || position != 6){
            this->controle->rotationHoraireAntihoraire(true);
            position = this->controle->getPositionStation();
            if(position == 6){
                this->controle->modeRapide(false);
            }
        }
        this->controle->rotationStop();

        break;

    case 4 :
        while(!this->controle->isCentrer() || position != 6){
            this->controle->rotationHoraireAntihoraire(false);
            position = this->controle->getPositionStation();
            if(position == 6){
                this->controle->modeRapide(false);
            }
        }
        this->controle->rotationStop();

        break;

    case 5 :
        while(!this->controle->isCentrer() || position != 6){
            this->controle->rotationHoraireAntihoraire(false);
            position = this->controle->getPositionStation();
            if(position == 6){
                this->controle->modeRapide(false);
            }
        }
        this->controle->rotationStop();

        break;

    }
    while(!this->controle->isCentrer() || position != 6){
        this->controle->modeRapide(false);
        this->controle->rotationHoraireAntihoraire(false);
        position = this->controle->getPositionStation();
    }
    this->controle->rotationStop();
    while((i >= 1) && (arret == false)){
        anneau = commandeDecrypter[i-1][0];
        this->pauseOF();
        if(this->controle->isCentrer() && !this->controle->presenceAnneauBas()){
            switch (anneau){
            case 'B' :
                this->controle->dragAnneau(true);
                break;

            case 'N' :
                this->controle->dragAnneau(false);
                break;

            default:
                break;
            }
        }else{
        }
        Sleep(1500);
        anneau = commandeDecrypter[i-1][1];

        this->pauseOF();

        if(!this->controle->presenceAnneauHaut()){
            switch (anneau){

            case 'B' :
                this->controle->dragAnneau(true);
                break;

            case 'N' :
                this->controle->dragAnneau(false);
                break;

            default:
                break;
            }
        }else{
        }

        Sleep(1000);

        if(i>1){
            while(!this->controle->isCentrer() || position != i-1){
                this->controle->rotationHoraireAntihoraire(true);
                position = this->controle->getPositionStation();
            }
        }else{
            while(!this->controle->isCentrer() || position != i){
                this->controle->rotationHoraireAntihoraire(true);
                position = this->controle->getPositionStation();
            }
        }

        this->controle->rotationStop();
        i--;
        this->pauseOF();
    }
    this->arret = false;
    this->controle->klaxon();


}

void ModeAutomatiqueServiceImpl::myrun()
{
    this->start();
}

void ModeAutomatiqueServiceImpl::run()
{
    this->demarrer(this->of);
}

void ModeAutomatiqueServiceImpl::setOF(OrdreDeFabrication of)
{
    this->of = of;
}

void ModeAutomatiqueServiceImpl::arretOF()
{
    this->arret = true;
}

void ModeAutomatiqueServiceImpl::pauseOF()
{
    qWarning("pauseOF : %d", pause);
    while(pause == true){
        msleep(500);
    }
}

void ModeAutomatiqueServiceImpl::setPause(bool pause)
{
    this->pause = pause;
    qWarning("setPause : %d", pause);
}

void ModeAutomatiqueServiceImpl::envoiOF(QString s1)
{
    qWarning("envoiOF : %s", s1.toLatin1().data());
    this->of.setCommande(s1);
}
