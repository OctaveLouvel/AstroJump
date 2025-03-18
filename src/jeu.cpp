#include "jeu.h"
#include "affichageTxt.h"
#include "joueur.h"


Jeu::Jeu(int h, int l){
    Joueur j;
    hauteur =h;
    largeur = l;
    nbPlanete = 0;
    AffichageTxt aff(*this);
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
    Planete p1(50,50, 10, 10, 20);
    tab_p.push_back(p1);
    Planete p2(25,25, 7, 5, 10);
    tab_p.push_back(p2);
    Planete p3(75,75, 10, 2, 5);
    tab_p.push_back(p3);
    nbPlanete = 3;
}


int Jeu::getNbPlanetes() const
{
    return nbPlanete;
}

const Joueur& Jeu::getJoueur() const {
    return j;
}

const Planete& Jeu::getPlanete(int indice)const{
    return tab_p[indice];
}

void Jeu::updatePos(){
    j.setVitesse(
        j.getVitesse()[0] + j.getAcceleration()[0], // ajouter la gravité 
        j.getVitesse()[1] + j.getAcceleration()[1] // ajouter gravité
    );
    j.setPosition(
        j.getPosition()[0] + j.getVitesse()[0],
        j.getPosition()[1] + j.getVitesse()[1]
    );
}

void Jeu::impulsion(float orientation, float intensite){
    j.setVitesse(
        j.getVitesse()[0] + sin(orientation)*intensite,
        j.getVitesse()[1] + cos(orientation)*intensite
    );
}

void Jeu::gravite(const Planete& p){
    double G = 6.6743*pow(10,-11); // Surement à changer

    float cubicDistance = pow(j.getPosition()[0] - p.getPosition()[0],2) +
        pow(j.getPosition()[1] - p.getPosition()[1],2);

    float force = G*(p.getMasse() * j.getMasse()) / cubicDistance;

    j.setAcceleration(
        (j.getPosition()[0]-p.getPosition()[0])/sqrt(cubicDistance)*force, 
        (j.getPosition()[1]-p.getPosition()[1])/sqrt(cubicDistance)*force
    );
}

void Jeu::boucleJeu(){
    chargerNiveau(aff.choixNiveau());
    float orientation;
    float intensite;
    while (true) {
        if(j.getSituation() == DANS_ATTRACTION){
            gravite(tab_p[0]);
        }
        if(j.getSituation() == SUR_PLANETE){
            j.setVitesse(0,0);
            aff.getEvent(orientation, intensite);
            impulsion(orientation,intensite);
        }
        updatePos();
        // Other game loop logic
        aff.afficherTxt();
    }
}


