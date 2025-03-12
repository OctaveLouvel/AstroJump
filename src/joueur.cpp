#include <iostream>
using namespace std;
#include "joueur.h"


Joueur:: Joueur(float mas=1, float ray=1){
    vitesse[0]=0;
    vitesse[1]=0;
    position[0]=0;
    position[1]=0;
    orientation=0;
    masse=mas;
    rayon=ray;
}

Joueur::~Joueur(){}


void Joueur:: setPosition(float posX, float posY){
    position[0]=posX;
    position[1]=posY;
}

void Joueur:: setVitesse(float vitX, float vitY){
    vitesse[0]=vitX;
    vitesse[1]=vitY;
}

void Joueur:: setAcceleration(float accX, float accY){
    acceleration[0]=accX;
    acceleration[1]=accY;
}

void Joueur:: setOrientation(float angle){
    orientation=angle;
}

float* Joueur:: getPosition(){
    return position;
}

float* Joueur:: getVitesse(){
    return vitesse;
}

float* Joueur:: getAcceleration(){
    return acceleration;
}

float Joueur:: getMasse(){
    return masse;
}

float Joueur:: getRayon(){
    return rayon;
}