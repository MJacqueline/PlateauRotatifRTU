#ifndef METIERFACTORY_H
#define METIERFACTORY_H

#include "modeautomatiqueservice.h"
#include "modeautomatiqueserviceimpl.h"
#include "maquetteservice.h"
#include "maquetteserviceimpl.h"


class MetierFactory
{

public:

    static MaquetteService* getMaquetteService(void);
    static ModeAutomatiqueService* getModeAutomatiqueService(void);

private:

    static MaquetteService* maquetteService;
    static ModeAutomatiqueService* modeAutomatiqueService;

    MetierFactory(){}
    ~MetierFactory(){}
};

#endif // METIERFACTORY_H
