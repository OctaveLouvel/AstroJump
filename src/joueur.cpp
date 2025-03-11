#include <iostream>
using namespace std;
#include "joueur.h"


Joueur:: Joueur(){
    vitesse[0]=0;
    vitesse[1]=0;
    position[0]=0;
    position[1]=0;
    orientation=0;
    masse=1;
    rayon=1;
}

Joueur::~Joueur(){}


void Joueur:: seDeplacer(){
}