#include "ordredefabricationdataservicesqliteimpl.h"

OrdreDeFabricationDataServiceSQLITEImpl::OrdreDeFabricationDataServiceSQLITEImpl()
{
    this->requete = "create table if not exists ordredefabrication\
            (id integer primary key autoincrement,\
            date varchar(80),\
            commande varchar(80))";
    this->sqlService = PhysiqueDataFactory::getSQLService();
    this->connect = this->sqlService->connexionBase();
    if(this->connect == true){
        qWarning("Connecté");
        if(this->sqlService->executerRequete(requete) == true){
            qWarning("Création réussit");
        }else{
            qWarning("Création échoué");
        }
    }else{
        qWarning("non Connecté");
    }
    this->sqlService->deconnexionBase();
}

bool OrdreDeFabricationDataServiceSQLITEImpl::ajoutOF(QString dateCommande)
{
    QString date, commande;
    qWarning("passe ici");
    date = dateCommande.section("+",1,1);
    commande = dateCommande.section("+",0,0);
    requete.clear();
    requete.append("insert into ordredefabrication(date ,commande) values ('" + date + "', '"+ commande +"');");
    if(this->sqlService->connexionBase() == true){
        if( this->sqlService->executerRequete(requete) == false){
            qWarning("Requête failed");
            return false;
        } else {
            qWarning("Requête réussit");
            return true;
        }
    }else{
        qWarning("Connection raté");
        return false;
    }

}

bool OrdreDeFabricationDataServiceSQLITEImpl::removeOF(OrdreDeFabrication of)
{
    requete.clear();
    requete.append("delete from ordredefabrication where id = " + QString::number(of.getId()) + ";");
    if(this->sqlService->connexionBase() == true){
        if( this->sqlService->executerRequete(requete) == false){
            qWarning("Requête failed");
            return false;
        } else {
            qWarning("Requête réussit");
            return true;
        }
    }else{
        qWarning("Connection raté");
        return false;
    }
}

bool OrdreDeFabricationDataServiceSQLITEImpl::updateOF(OrdreDeFabrication of)
{
    requete.clear();
    requete.append("update ordredefabrication set commande = '"+ of.getCommande() + "', date = '"+ of.getDate() + "' where id = " + QString::number(of.getId()) + ";");
    if(this->sqlService->connexionBase() == true){
        if( this->sqlService->executerRequete(requete) == false){
            qWarning("Requête failed");
            return false;
        } else {
            qWarning("Requête réussit");
            return true;
        }
    }else{
        qWarning("Connection raté");
        return false;
    }
}
