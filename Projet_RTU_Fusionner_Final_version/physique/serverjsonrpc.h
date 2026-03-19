#ifndef SERVERJSONRPC_H
#define SERVERJSONRPC_H

#include <QObject>
#include <QHostAddress>
#include <jsonrpc/include/json_rpc_tcp_server.h>
#include "metier/metierfactory.h"
#include "metier/maquetteserviceimpl.h"
#include "physique/data/physiquedatafactory.h"
#include "physique/data/ordredefabricationdataservicesqliteimpl.h"


class ServerJsonRPC: public QObject
{
    Q_OBJECT
public:
    ServerJsonRPC();
    void startServer(QObject *parent);
    void stopServer();
private:
    jcon::JsonRpcServer* rpcServer;
private slots:
    void deconnexionClient(QObject* obj);
    void connexionClient(QObject* obj);
    void erreur(QObject* obj);
signals:
    void isConnect(bool);
};

#endif // SERVERJSONRPC_H
