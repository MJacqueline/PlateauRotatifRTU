#include "ordredefabrication.h"

OrdreDeFabrication::OrdreDeFabrication()
{

}

void OrdreDeFabrication::setDate(QString date)
{
    this->date = date;
}

QString OrdreDeFabrication::getDate()
{
    return this->date;
}

void OrdreDeFabrication::setCommande(QString str)
{
    this->commande = str;
}

QString OrdreDeFabrication::getCommande()
{
    return this->commande;
}

int OrdreDeFabrication::getId()
{
    return this->id;
}

void OrdreDeFabrication::setId(int id)
{
    this->id = id;
}

