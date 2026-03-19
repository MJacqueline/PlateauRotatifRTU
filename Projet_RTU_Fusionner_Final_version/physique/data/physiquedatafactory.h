#ifndef PHYSIQUEDATAFACTORY_H
#define PHYSIQUEDATAFACTORY_H

#include "ordredefabricationdataservice.h"
#include "ordredefabricationdataservicesqliteimpl.h"
#include "sqlservice.h"
#include "physique/carte_ni.h"

class OrdreDeFabricationDataService;
class OrdreDeFabricationDataServiceSQLITEImpl;

class PhysiqueDataFactory
{
public:

    static SQLService* getSQLService(){
        static SQLService sqlService;
        return &sqlService;
    }
    static CarteNI* getCarteNI(){
        static CarteNI carteNI;
        return &carteNI;
    }

    static OrdreDeFabricationDataService* getOrdreDeFabricationDataService(void);

private:

    static OrdreDeFabricationDataService*  ordreDeFabricationDataService;
    PhysiqueDataFactory(){}
    ~PhysiqueDataFactory(){}

};

#endif // PHYSIQUEDATAFACTORY_H
