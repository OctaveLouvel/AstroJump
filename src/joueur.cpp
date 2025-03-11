#include <iostream>
using namespace std;
#include "joueur.h"

Joueur:: Joueur(float pos[], float ori, float mas, float ray){

    vitesse[0]=0;
    vitesse[1]=0;
    position[0]=pos[0];
    position[1]=pos[1];
    orientation=ori;
    masse=mas;
    rayon=ray;
}

Joueur::~Joueur(){}


void Joueur:: seDeplacer(){
}