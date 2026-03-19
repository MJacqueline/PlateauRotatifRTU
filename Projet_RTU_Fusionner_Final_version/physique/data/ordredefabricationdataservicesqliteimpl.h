#ifndef ORDREDEFABRICATIONDATASERVICESQLITEIMPL_H
#define ORDREDEFABRICATIONDATASERVICESQLITEIMPL_H

#include <QObject>
#include "sqlservice.h"
#include "ordredefabricationdataservice.h"
#include "physiquedatafactory.h"

class OrdreDeFabricationDataServiceSQLITEImpl : public QObject, public OrdreDeFabricationDataService
{
    Q_OBJECT

public:

    OrdreDeFabricationDataServiceSQLITEImpl();

public slots:

    bool ajoutOF(QString dateCommande);
    bool removeOF(OrdreDeFabrication of);
    bool updateOF(OrdreDeFabrication of);

private:
    SQLService *sqlService;
    QString requete;
    bool connect;
};

#endif // ORDREDEFABRICATIONDATASERVICESQLITEIMPL_H
