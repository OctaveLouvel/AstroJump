#include "jeu.h"
#include "affichageTxt.h"

Jeu::Jeu(AffichageTxt& affichage, int h, int l) : j(0,0), aff(affichage) {
    hauteur = h;
    largeur = l;
    nbPlanete = 0;
    tab_p.clear();
}

Jeu::~Jeu(){
    tab_p.clear();
}

void Jeu::impulsion(float orientation, float intensite){

}

void Jeu::chargerNiveau(int num){
    //Pour l'instant même niveau mais plus tard utilisation de fichiers
    j.setPosition(50,50);

    tab_p.clear();
    float position[2] = {50,50};
    Planete p1(position, 10, 10, 20);
    tab_p.push_back(p1);
}

void Jeu::boucleJeu(){
    while (true) {
        aff.getEvent();
        gravite();
        // Other game loop logic
    }
}