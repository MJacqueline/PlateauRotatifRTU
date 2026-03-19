#include "sqlservice.h"

SQLService::SQLService()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("projetrtu");
}

SQLService::~SQLService()
{
    if( db.isOpen() ) {
        db.commit();
        db.close();
    }
}

bool SQLService::connexionBase()
{
    if(db.isOpen()) {
        msgInfo = "Database deja ouverte: " + db.lastError().text();
        qWarning("%s", msgInfo.toLatin1().data());
        this->q = new QSqlQuery(db);
        this->connect = true;
        return this->connect;
    }
    else {
        if ( db.open() ) {
            qWarning("Connexion OK");
            this->q = new QSqlQuery(db);
            this->connect = true;
            return this->connect;
        }
        else {
            msgInfo = "Database Error: "+ db.lastError().text();
            this->connect = false;
            return this->connect;
        }
    }
}

bool SQLService::deconnexionBase()
{
    bool r= false;
    if(db.isOpen() ){
        db.commit();
        db.close();
        r= true;
        this->connect = false;
        qWarning("Deconnexion réussite !");
    }
    return r;
}

bool SQLService::isConnected() {
    return connect;
}

bool SQLService::executerRequete(QString string)
{
    QString erreur;
    this->q->prepare(string);

    q->exec();
    erreur = q->lastError().text();
    if((erreur == NULL) || (erreur == " ")){
        this->deconnexionBase();
        return true;
    }else{
        this->deconnexionBase();
        return false;
    }
}



