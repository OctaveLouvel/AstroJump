#include <iostream>
#include <assert.h>
using namespace std;

#include "jeu.h"
#include "affichageTxt.h"
#include "joueur.h"


Jeu::Jeu(int h, int l){
    hauteur = h;
    largeur = l;
    nbPlanete = 0;
    tab_p.clear();
}

Jeu::~Jeu(){
    tab_p.clear();
}


int Jeu::getNbPlanetes() const
{
    return nbPlanete;
}

const Joueur& Jeu::getJoueur() const{
    return j;
}

const Planete& Jeu::getPlanete(int indice)const{
    return tab_p[indice];
}

int Jeu::getHauteur()const{
    return hauteur;
}

int Jeu::getLargeur()const{
    return largeur;
}

void Jeu::chargerNiveau(int num){
    //Pour l'instant même niveau mais plus tard utilisation de fichiers
    j.setPosition(75,50);
    j.setVitesse(0,-1);

    tab_p.clear();
    Planete p1(50,50, 10, 10, 40);
    tab_p.push_back(p1);
    Planete p2(150,70, 10, 10, 40);
    tab_p.push_back(p2);
    nbPlanete = 2;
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
        j.getVitesse()[0] + cos(orientation* (M_PI / 180))*intensite,
        j.getVitesse()[1] + sin(orientation* (M_PI / 180))*intensite
    );
}

float Jeu::cubicDistance(const Joueur& j, const Planete& p)const{
    return pow(j.getPosition()[0] - p.getPosition()[0],2) + pow(j.getPosition()[1] - p.getPosition()[1],2);
}

// void Jeu::gravite(const Planete* p){
//     double G = 5* pow(10,-1); // Surement à changer

//     float distance = cubicDistance(j,*p);

//     float force = -G*(p->getMasse() * j.getMasse()) / distance;

//     j.setAcceleration(
//         (j.getPosition()[0]-p->getPosition()[0])/sqrt(distance)*force, 
//         (j.getPosition()[1]-p->getPosition()[1])/sqrt(distance)*force
//     );
// }

void Jeu::gravite(const vector<Planete*> p){
    double G = 5* pow(10,-1);; // Surement à changer
    vector<float> distance;
    for(long unsigned int i =0;i<p.size();i++){
        distance.push_back(cubicDistance(j,*p[i]));
    }

    float force = 0;
    for(long unsigned int i =0;i<p.size();i++){
        force += -G*(p[i]->getMasse() * j.getMasse()) / distance[i];
    }
    
    float accX = 0, accY = 0;
    for(long unsigned int i =0;i<p.size();i++){
        accX += (j.getPosition()[0]-p[i]->getPosition()[0])/sqrt(distance[i])*force;
        accY += (j.getPosition()[1]-p[i]->getPosition()[1])/sqrt(distance[i])*force;
    }
    
    j.setAcceleration(accX,accY);
}

//Marche bien
vector<Planete*> Jeu::updateSituation(){
    bool space = true;
    vector<Planete*> tab_p_a;
    float distance;
    for(int i =0; i<nbPlanete;i++){
        distance = cubicDistance(j,tab_p[i]);
        if(distance <= pow(tab_p[i].getRayon(),2)){
            j.setSituation(SUR_PLANETE);
            tab_p_a.clear();
            tab_p_a.push_back(&tab_p[i]);
            return tab_p_a;
        }
        else if(distance <= pow(tab_p[i].getRayonAttraction(),2)){
            j.setSituation(DANS_ATTRACTION);
            tab_p_a.push_back(&tab_p[i]);
            space = false;
        }

    }
    if(space){
        j.setSituation(DANS_ESPACE);
        j.setAcceleration(0,0);
    }
    return tab_p_a;
}

void calculateIntersection(float lastPosX,float lastPosY,float posX,float posY, float planetePosX, float planetePosY, float planeteRayon, float  intersection[]) {
    double a = (posY - lastPosY)/(posX - lastPosX);
    double b = posY - a * posX;
    double A = 1 + a * a;
    double B = 2 * (a * (b - planetePosY) - planetePosX);
    double C = planetePosX *planetePosX - planeteRayon*planeteRayon + (b - planetePosY) * (b - planetePosY);
    cout << "Posplanete:" << planetePosX << ',' << planetePosY << " Rayon:" << planeteRayon << endl;
    double discriminant = (B * B - 4 * A * C);

    if (discriminant < 0) {
        cout << "ERREUR " << discriminant << endl;
    }

    double sqrtD = sqrt(discriminant);
    double x1 = ( -B + sqrtD ) / (2 * A);
    double x2 = ( -B - sqrtD ) / (2 * A);

    double y1 = a * x1 + b;
    double y2 = a * x2 + b;
    if( (lastPosX-x1)*(lastPosX-x1) + (lastPosY-y1)*(lastPosY-y1) < (lastPosX-x2)*(lastPosX-x2) + (lastPosY-y2)*(lastPosY-y2)){
        intersection[0] = x1;
        intersection[1] = y1;
    }else{
        intersection[0] = x2;
        intersection[1] = y2;
    }
    
    cout << "Coef: " << a << ' ' << b << endl;
    cout << "A:" << A << " B:" << B << " C:" << C << endl;
    cout << "Discriminant: " << discriminant << endl;
    cout << "Premiers points: " << x1 << ',' << y1 << endl;
    cout << "Deuxiemes points: " << x2 << ',' << y2 << endl;
}

void Jeu:: positionSurPlanete(){
    vector<Planete*> pProche = updateSituation();
    float lastPosX = j.getLastPosition()[0];
    float lastPosY = j.getLastPosition()[1];
    float posX = j.getPosition()[0];
    float posY = j.getPosition()[1];
    float planetePosX = pProche[0]->getPosition()[0];
    float planetePosY = pProche[0]->getPosition()[1];
    float planeteRayon = pProche[0]->getRayon();
    float intersection[2];
    calculateIntersection(lastPosX, lastPosY, posX, posY, planetePosX, planetePosY, planeteRayon, intersection);

        
    j.setPosition(intersection[0], intersection[1]);
    j.setVitesse(0,0);
    j.setAcceleration(0,0);
}

bool Jeu::update(){
    bool demander = false;
    vector<Planete*> pProche = updateSituation();

    if(j.getSituation() == SUR_PLANETE){
        positionSurPlanete();
        demander = true;
    }
    else{
    if(j.getSituation() == DANS_ATTRACTION){
        gravite(pProche);
    }

    //à enlever ensuite
    if((j.getPosition()[0] < 0) || (j.getPosition()[0] > hauteur) ||
    (j.getPosition()[1] < 0) || (j.getPosition()[1] > largeur)){
        demander = true;
    }
        
    j.setLastPosition(j.getPosition()[0],j.getPosition()[1]);
    
    updatePos();
    }

    // cout<<"tests: "<<endl;
    // cout<<"Position du joueur : ["<<j.getPosition()[0] << " , "<<j.getPosition()[1]<<"]"<<endl;
    // cout<<"Derrnière position du joueur : ["<<j.getLastPosition()[0] << " , "<<j.getLastPosition()[1]<<"]"<<endl;

    return demander;
    // Other game loop logic
}


