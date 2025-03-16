#include "jeu.h"
#include "affichageTxt.h"
#include "joueur.h"


Jeu::Jeu(int h, int l) : j(){
    hauteur = h;
    largeur = l;
    nbPlanete = 0;
    tab_p.clear();
 }

Jeu::~Jeu(){
    tab_p.clear();
}

//temporaire pour tester la boucle d'affichage
void Jeu::nouvellePosition(float orientation, float intensite){
    float posX=j.getPosition()[0];
    float posY=j.getPosition()[1];
    j.setPosition(posX+1, posY+1);

    if (posX==0){ j.setSituation(SUR_PLANETE);}
    else if (posX==1){ j.setSituation(DANS_ATTRACTION);}
    else if (posX==2) {j.setSituation(DANS_ESPACE);}
    else if (posX==5) {j.setSituation(SUR_PLANETE);}


}

void Jeu::chargerNiveau(int num){
    //Pour l'instant même niveau mais plus tard utilisation de fichiers
    j.setPosition(50,50);

    tab_p.clear();
    float position[2] = {50,50};
    Planete p1(position, 10, 10, 20);
    tab_p.push_back(p1);
}


int Jeu:: getNbPlanetes() const
{
    return nbPlanete;
}

Joueur& Jeu:: getJoueur()
{
    return j;
}

Planete& Jeu:: getPlanete(int indice)
{
    return tab_p[indice];
}



/*
void Jeu::boucleJeu(){
    while (true) {
        aff.getEvent();
        gravite();
        // Other game loop logic
    }
}
*/

