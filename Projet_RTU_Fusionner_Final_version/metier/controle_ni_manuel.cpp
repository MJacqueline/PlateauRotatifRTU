#include "controle_ni_manuel.h"

Controle_ni_manuel::Controle_ni_manuel()
{
    this->carte = PhysiqueDataFactory::getCarteNI();
    this->dataPure = "00000000";
}

bool Controle_ni_manuel::config(){
    unsigned char data[8];
    this->carte->setDevice(this->portOutput.toLatin1().data());
    if((this->code = carte->initTacheDO()) != 0){
        for(int i = 0; i < 8; i++){
            data[i] = dataPure.toLatin1().data()[i] - 0x30;
        }
        this->carte->ecrireDO(data);
        return false;
    }
    this->carte->setDevice(this->portInput.toLatin1().data());
    if((this->code = carte->initTacheDI()) !=0){
        return false;
    }
    return true;
}

void Controle_ni_manuel::rotationStop()
{
    unsigned char data[8];
    dataPure.replace(0,7,"00000000");
    for(int i = 0; i < 8; i++){
        data[i] = dataPure.toLatin1().data()[i] - 0x30;
    }
    code = this->carte->ecrireDO(data);
    if(code != 0)
        qWarning("stop : %s", this->carte->getMsgErreur(code));
}

void Controle_ni_manuel::klaxon()
{
    unsigned char data[8];
    dataPure.replace(pP,1,'1');
    for(int i = 0; i < 8; i++){
        data[i] = dataPure.toLatin1().data()[i] - 0x30;
    }
    code = this->carte->ecrireDO(data);
    if(code != 0)
        qWarning("stop : %s", this->carte->getMsgErreur(code));
    Sleep(250);
    dataPure.replace(pP,1,'0');
    for(int i = 0; i < 8; i++){
        data[i] = dataPure.toLatin1().data()[i] - 0x30;
    }
    code = this->carte->ecrireDO(data);
    if(code != 0)
        qWarning("stop : %s", this->carte->getMsgErreur(code));
    Sleep(50);

    dataPure.replace(pP,1,'1');
    for(int i = 0; i < 8; i++){
        data[i] = dataPure.toLatin1().data()[i] - 0x30;
    }
    code = this->carte->ecrireDO(data);
    if(code != 0)
        qWarning("stop : %s", this->carte->getMsgErreur(code));
    Sleep(250);
    dataPure.replace(pP,1,'0');
    for(int i = 0; i < 8; i++){
        data[i] = dataPure.toLatin1().data()[i] - 0x30;
    }
    code = this->carte->ecrireDO(data);
    if(code != 0)
        qWarning("stop : %s", this->carte->getMsgErreur(code));
}

void Controle_ni_manuel::rotationHoraireAntihoraire(bool sens){

    unsigned char data[8];
    if(sens == true){
        dataPure.replace(rh,1,'1');
    } else {
        dataPure.replace(rah,1,'1');
    }
    for(int i = 0; i < 8; i++){
        data[i] = dataPure.toLatin1().data()[i] - 0x30;
    }
    this->carte->ecrireDO(data);

}

void Controle_ni_manuel::dragAnneau(bool couleur)
{
    unsigned char data[8];
    if(couleur == true){ //Si l'anneau à lâcher doit être blanc
        dataPure.replace(lB, 1, '1'); //drop
        for(int i = 7; i >= 0; i--){
            data[i] = dataPure.toLatin1().data()[i] - 0x30;
        }
        this->carte->ecrireDO(data);

        Sleep(1000);

        dataPure.replace(lB,1,'0'); //remise à zéro
        for(int i = 7; i >= 0; i--){
            data[i] = dataPure.toLatin1().data()[i] - 0x30;
        }
        this->carte->ecrireDO(data);

    } else {  // Si l'anneau à lacher doit être noir

        dataPure.replace(lN,1,'1'); //drop

        for(int i = 7; i >= 0; i--){
            data[i] = dataPure.toLatin1().data()[i] - 0x30;
        }
        this->carte->ecrireDO(data);

        Sleep(1000);

        dataPure.replace(lN,1,'0'); //remise à zéro

        for(int i = 7; i >= 0; i--){
            data[i] = dataPure.toLatin1().data()[i] - 0x30;
        }
        this->carte->ecrireDO(data);
    }
}

void Controle_ni_manuel::modeRapide(bool fast)
{
    unsigned char data[8];
    if(fast == true){
        dataPure.replace(f,1,'1');
        for(int i = 0; i < 8; i++){
            data[i] = dataPure.toLatin1().data()[i] - 0x30;
        }
        this->carte->ecrireDO(data);
    } else {

        dataPure.replace(f,1,'0');
        for(int i = 0; i < 8; i++){
            data[i] = dataPure.toLatin1().data()[i] - 0x30;
        }
        this->carte->ecrireDO(data);
    }

}

int Controle_ni_manuel::getPositionStation()
{
    int position = 0;
    unsigned char data[8];
    carte->lireDI(data,8);
    for(int i = 0; i < 3; i++){
        switch(i){
        case 0 :
            if(data[i] == 1){
                position = position + 1;
            }
            break;
        case 1 :
            if(data[i] == 1){
                position = position + 2;
            }
            break;
        case 2 :
            if(data[i] == 1){
                position = position + 4;
            }
            break;
        }
    }

    return position;
}

bool Controle_ni_manuel::presenceAnneauBas()
{
    unsigned char data[8];
    carte->lireDI(data,8);
    if(data[presenceBas] == 1){
        return true;
    }else{
        return false;
    }
}

bool Controle_ni_manuel::presenceAnneauHaut()
{
    unsigned char data[8];
    carte->lireDI(data,8);
    if(data[presenceHaut] == 1){
        return true;
    }else{
        return false;
    }
}

bool Controle_ni_manuel::presenceAnneauBasBlanc()
{
    unsigned char data[8];
    carte->lireDI(data,8);
    if(data[couleurBas] == 1){
        return true;
    }else{
        return false;
    }
}

bool Controle_ni_manuel::presenceAnneauHautBlanc()
{
    unsigned char data[8];
    carte->lireDI(data,8);
    if(data[couleurHaut] == 1){
        return true;
    }else{
        return false;
    }
}

bool Controle_ni_manuel::isCentrer()
{
    unsigned char data[8];
    carte->lireDI(data,8);
    if(data[centrer] == 1){
        return true;
    }else{
        return false;
    }
}


//Sorties
void Controle_ni_manuel::setRh(int rHoraire)
{
    this->rh = rHoraire;
}

void Controle_ni_manuel::setRah(int rAntiHoraire)
{
    this->rah = rAntiHoraire;
}

void Controle_ni_manuel::setF(int faster)
{
    this->f = faster;
}

void Controle_ni_manuel::setlB(int lacherBlanc)
{
    this->lB = lacherBlanc;
}

void Controle_ni_manuel::setlN(int lacherNoir)
{
    this->lN = lacherNoir;
}

void Controle_ni_manuel::setpP(int pouetPouet)
{
    this->pP = pouetPouet;
}

//Entrées
void Controle_ni_manuel::setS0(int sensor0)
{
    this->s0 = sensor0;
}

void Controle_ni_manuel::setS1(int sensor1)
{
    this->s1 = sensor1;
}

void Controle_ni_manuel::setS2(int sensor2)
{
    this->s2 = sensor2;
}

void Controle_ni_manuel::setCentrer(int centre)
{
    this->centrer = centre;
}

void Controle_ni_manuel::setPresenceHaut(int pHaut)
{
    this->presenceHaut = pHaut;
}

void Controle_ni_manuel::setPresenceBas(int pBas)
{
    this->presenceBas = pBas;
}

void Controle_ni_manuel::setCouleurBas(int cBas)
{
    this->couleurBas = cBas;
}

void Controle_ni_manuel::setCouleurHaut(int cHaut)
{
    this->couleurHaut = cHaut;
}

//Carte(s)
void Controle_ni_manuel::setPortOutput(QString output)
{
    this->portOutput = output;
}

void Controle_ni_manuel::setPortInput(QString input)
{
    this->portInput = input;
}


