#include "physique/data/physiquedatafactory.h"

OrdreDeFabricationDataService* PhysiqueDataFactory::ordreDeFabricationDataService = nullptr;

OrdreDeFabricationDataService* PhysiqueDataFactory::getOrdreDeFabricationDataService(){
    if(ordreDeFabricationDataService == nullptr){
        ordreDeFabricationDataService = new OrdreDeFabricationDataServiceSQLITEImpl();
    }
    return ordreDeFabricationDataService;
}
