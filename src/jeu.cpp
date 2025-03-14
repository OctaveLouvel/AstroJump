#include "jeu.h"


Jeu::Jeu(int h, int l) : j(0, 0) {
    hauteur = h;
    largeur = l;
    nbPlanete = 0;
    tab_p.empty();
}

Jeu::~Jeu(){
    tab_p.empty();
}

void Jeu::impulsion(float orientation, float intensite){

}

void Jeu::chargerNiveau(int num){
    j.setPosition(50,50);

    tab_p.empty();
    float position[2] = {50,50};
    Planete p1(position, 10, 10, 20);
    tab_p.push_back(p1);
}