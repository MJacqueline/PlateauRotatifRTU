#ifndef SQLSERVICE_H
#define SQLSERVICE_H

#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlQueryModel>
#include <QtSql/QSqlResult>
#include <QtSql/QSqlError>

class SQLService
{
public:

    SQLService();
    ~SQLService();

    bool connexionBase(void);
    bool deconnexionBase(void);
    bool isConnected(void);
    bool executerRequete(QString string);

private:

    bool connect; //état de la connexion à la bdd
    bool r; // valeur de retour des fonctions
    QSqlDatabase db;
    QSqlQuery *q; //Objet pour requete sql
    QString msgInfo;
};

#endif // SQLSERVICE_H
