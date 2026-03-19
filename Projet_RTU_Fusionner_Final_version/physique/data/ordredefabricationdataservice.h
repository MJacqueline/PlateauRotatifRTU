#ifndef ORDREDEFABRICATIONDATASERVICE_H
#define ORDREDEFABRICATIONDATASERVICE_H

#include <QObject>
#include "metier/entity/ordredefabrication.h"

class OrdreDeFabricationDataService
{
public:
    OrdreDeFabricationDataService(){qWarning("création ordre de fabrication data service");}
    virtual bool ajoutOF(QString dateCommande) = 0;
    virtual bool removeOF(OrdreDeFabrication of) = 0;
    virtual bool updateOF(OrdreDeFabrication of) = 0;

};

#endif // ORDREDEFABRICATIONDATASERVICE_H
