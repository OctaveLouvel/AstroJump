#ifndef PLANETEDYNAMIQUE_H
#define PLANETEDYNAMIQUE_H
#include "planeteDynamique.h"
#include "planete.h"
#include <iostream>

PlaneteDynamique::PlaneteDynamique(float posDepX, float posDepY, float posArrX, float posArrY, float vit, float posX, float posY, float mas, float ray, float rayAtt, Type t) 
{
    positionDepart[0] = posDepX;
    positionDepart[1] = posDepY;
    positionArrivee[0] = posArrX;
    positionArrivee[1] = posArrY;
    vitesse=vit;
    tmp=0.f;

    type = t;
    position[0] = posX;
    position[1] = posY;
    masse = mas;
    rayon = ray;
    rayonAttraction = rayAtt;
}

PlaneteDynamique::~PlaneteDynamique(){}

const float* PlaneteDynamique::getPositionDepart() const{
    return positionDepart;
}

const float* PlaneteDynamique::getPositionArrivee() const{
    return positionArrivee;
}

const float PlaneteDynamique::getVitesse() const{
    return vitesse;
}

void PlaneteDynamique::setPositionDepart(float posX, float posY){
    positionDepart[0]=posX;
    positionDepart[1]=posY;
}

void PlaneteDynamique::setPositionArrivee(float posX, float posY){
    positionArrivee[0]=posX;
    positionArrivee[1]=posY;
}

float PlaneteDynamique::getTemps() const{
    return tmp;
}

void PlaneteDynamique::setTemps(float t){
    tmp = t;
}

void PlaneteDynamique::AvancerTemps(float deltatime){
    tmp += 0.01 * vitesse * deltatime;
}

void PlaneteDynamique::setPosition(float posX, float posY)
{
    position[0]=posX;
    position[1]=posY; 
}

#endif