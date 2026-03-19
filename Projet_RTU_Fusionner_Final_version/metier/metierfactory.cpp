 #include "metier/metierfactory.h"

MaquetteService* MetierFactory::maquetteService = nullptr;

MaquetteService* MetierFactory::getMaquetteService(){
    if( maquetteService == nullptr){
            maquetteService= new MaquetteServiceImpl();
        }
        return maquetteService;
}

ModeAutomatiqueService* MetierFactory::modeAutomatiqueService = nullptr;

ModeAutomatiqueService* MetierFactory::getModeAutomatiqueService(){
    if( modeAutomatiqueService == nullptr){
            modeAutomatiqueService= new ModeAutomatiqueServiceImpl();
        }
        return modeAutomatiqueService;
}
