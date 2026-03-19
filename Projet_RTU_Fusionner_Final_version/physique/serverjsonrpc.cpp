#include "physique/serverjsonrpc.h"


ServerJsonRPC::ServerJsonRPC(){
    rpcServer = nullptr;
}

void ServerJsonRPC::startServer(QObject* parent){
   qDebug() << "new TCP server";
   rpcServer = new jcon::JsonRpcTcpServer(parent);
   connect(rpcServer, SIGNAL(clientConnected(QObject*)), this, SLOT(connexionClient(QObject*)));
   connect(rpcServer, SIGNAL(clientDisconnected(QObject*)), this, SLOT(deconnexionClient(QObject*)));
   connect(rpcServer, SIGNAL(socketError(QObject*, QAbstractSocket::SocketError)), this, SLOT(erreur(QObject*)));
   MaquetteServiceImpl* serviceM = (MaquetteServiceImpl*)MetierFactory::getMaquetteService();
   OrdreDeFabricationDataServiceSQLITEImpl* serviceOF = (OrdreDeFabricationDataServiceSQLITEImpl*)PhysiqueDataFactory::getOrdreDeFabricationDataService();
   ModeAutomatiqueServiceImpl* serviceMA = (ModeAutomatiqueServiceImpl*)MetierFactory::getModeAutomatiqueService();
   rpcServer->registerServices({{serviceMA, ""},{serviceM, ""},{serviceOF, ""}}, "/");
   rpcServer->listen(QHostAddress::Any, 6003);
}

void ServerJsonRPC::stopServer(){
    qDebug() << "delete TCP server";
    if(rpcServer != nullptr)
        delete rpcServer;
}

void ServerJsonRPC::deconnexionClient(QObject* obj){
    qWarning("ServerJsonRPC::deconnexion");
    emit isConnect(false);
}

void ServerJsonRPC::connexionClient(QObject* obj){
   qWarning("ServerJsonRPC::connexion");
   emit isConnect(true);
}

void ServerJsonRPC::erreur(QObject *obj){
    qWarning("ServerJsonRPC::erreur");
}
