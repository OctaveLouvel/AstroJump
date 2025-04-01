#ifndef PLANETEDYNAMIQUE_H
#define PLANETEDYNAMIQUE_H
#include "planeteDynamique.h"
#include <iostream>

PlaneteDynamique::PlaneteDynamique(float posDep[], float posArr[], float posX, float posY, float mas, float ray, float rayAtt, Type t) 
{
    positionDepart[0] = posDep[0];
    positionDepart[1] = posDep[1];
    positionArrivee[0] = posArr[0];
    positionArrivee[1] = posArr[1];

    type = t;
    position[0] = posX;
    position[1] = posY;
    masse = mas;
    rayon = ray;
    rayonAttraction = rayAtt;
}

const float* PlaneteDynamique::getPositionDepart() const{
    return positionDepart;
}

const float* PlaneteDynamique::getPositionArrivee() const{
    return positionArrivee;
}

#endif