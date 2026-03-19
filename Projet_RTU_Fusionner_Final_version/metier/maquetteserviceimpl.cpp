#include "metier/maquetteserviceimpl.h"

MaquetteServiceImpl::MaquetteServiceImpl(){
    this->carte = PhysiqueDataFactory::getCarteNI();
    this->dataPure = "00000000";
}

bool MaquetteServiceImpl::config(){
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

void MaquetteServiceImpl::rotationStop()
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

void MaquetteServiceImpl::klaxon()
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

void MaquetteServiceImpl::rotationHoraireAntihoraire(bool sens){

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

void MaquetteServiceImpl::dragAnneau(bool couleur)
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

void MaquetteServiceImpl::modeRapide(bool fast)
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

int MaquetteServiceImpl::getPositionStation()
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

bool MaquetteServiceImpl::presenceAnneauBas()
{
    unsigned char data[8];
        carte->lireDI(data,8);
        if(data[presenceBas] == 1){
            return true;
        }else{
            return false;
        }
}

bool MaquetteServiceImpl::presenceAnneauHaut()
{
    unsigned char data[8];
        carte->lireDI(data,8);
        if(data[presenceHaut] == 1){
            return true;
        }else{
            return false;
        }
}

bool MaquetteServiceImpl::presenceAnneauBasBlanc()
{
    unsigned char data[8];
        carte->lireDI(data,8);
        if(data[couleurBas] == 1){
            return true;
        }else{
            return false;
        }
}

bool MaquetteServiceImpl::presenceAnneauHautBlanc()
{
    unsigned char data[8];
        carte->lireDI(data,8);
        if(data[couleurHaut] == 1){
            return true;
        }else{
            return false;
        }
}

bool MaquetteServiceImpl::isCentrer()
{
    unsigned char data[8];
        carte->lireDI(data,8);
        if(data[centrer] == 1){
            return true;
        }else{
            return false;
        }
}

MaquetteServiceImpl::~MaquetteServiceImpl(){

}

//Sorties
void MaquetteServiceImpl::setRh(int rHoraire)
{
    this->rh = rHoraire;
}

void MaquetteServiceImpl::setRah(int rAntiHoraire)
{
    this->rah = rAntiHoraire;

}

void MaquetteServiceImpl::setF(int faster)
{
    this->f = faster;

}

void MaquetteServiceImpl::setlB(int lacherBlanc)
{
    this->lB = lacherBlanc;

}

void MaquetteServiceImpl::setlN(int lacherNoir)
{
    this->lN = lacherNoir;

}

void MaquetteServiceImpl::setpP(int pouetPouet)
{
    this->pP = pouetPouet;

}

//Entrées
void MaquetteServiceImpl::setS0(int sensor0)
{
    this->s0 = sensor0;

}

void MaquetteServiceImpl::setS1(int sensor1)
{
    this->s1 = sensor1;

}

void MaquetteServiceImpl::setS2(int sensor2)
{
    this->s2 = sensor2;

}

void MaquetteServiceImpl::setCentrer(int centre)
{
    this->centrer = centre;

}

void MaquetteServiceImpl::setPresenceHaut(int pHaut)
{
    this->presenceHaut = pHaut;

}

void MaquetteServiceImpl::setPresenceBas(int pBas)
{
    this->presenceBas = pBas;

}

void MaquetteServiceImpl::setCouleurBas(int cBas)
{
    this->couleurBas = cBas;

}

void MaquetteServiceImpl::setCouleurHaut(int cHaut)
{
    this->couleurHaut = cHaut;

}

//Carte(s)
void MaquetteServiceImpl::setPortOutput(QString output)
{
    this->portOutput = output;
}

void MaquetteServiceImpl::setPortInput(QString input)
{
    this->portInput = input;
}
