#include <iostream>
using namespace std;
#include "joueur.h"
#include <assert.h>
#include <chrono>

//Constructeur de joueur
Joueur::Joueur(float mas, float ray)
{
    acceleration[0] = 0;
    acceleration[1] = 0;
    vitesse[0] = 0;
    vitesse[1] = 0;
    position[0] = 0;
    position[1] = 0;
    lastPosition[0] = 0;
    lastPosition[1] = 0;
    orientation = 0;
    pProche.clear();
    firstTimeOnPlanet = true;

    assert(mas > 0);
    masse = mas;
    assert(ray > 0);
    rayon = ray;
}

//Destructeur de Joueur
Joueur::~Joueur()
{
    pProche.clear();
}

//Mise à jour de la position du joueur
void Joueur::setPosition(const float &posX, const float &posY)
{
    position[0] = posX;
    position[1] = posY;
}

void Joueur::setFirstTimeOnPlanet(const bool &value)
{
    firstTimeOnPlanet = value;
}

//Met a jour la vitesse du joueur
void Joueur::setVitesse(const float &vitX, const float &vitY)
{
    vitesse[0] = vitX;
    vitesse[1] = vitY;
}

//Met a jour l'acceleration du joueur
void Joueur::setAcceleration(const float &accX, const float &accY)
{
    acceleration[0] = accX;
    acceleration[1] = accY;
}

//Met a jour l'orientation du joueur
void Joueur::setOrientation(const float &angle)
{
    assert(angle >= 0 && angle <= 360);
    orientation = angle;
}

//Met a jour la situation du joueur
void Joueur::setSituation(const OuEstJoueur &sit)
{
        situation = sit;
}

//Met a jour la dernière position du joueur
void Joueur::setLastPosition(const float &posX, const float &posY)
{
    lastPosition[0] = posX;
    lastPosition[1] = posY;
}

//Ajoute une planète au tableau de planètes proche
void Joueur::setPlaneteProche(Planete &p)
{
    pProche.push_back(&p);
}

bool Joueur::getFirstTimeOnPlanet() const
{
    return firstTimeOnPlanet;
}

//Renvoie la position du joueur
const float *Joueur::getPosition() const
{
    return position;
}

//Renvoie la vitesse du joueur
const float *Joueur::getVitesse() const
{
    return vitesse;
}

//Renvoie l'acceleration du joueur
const float *Joueur::getAcceleration() const
{
    return acceleration;
}

//Renvoie la masse du joueur
float Joueur::getMasse() const
{
    return masse;
}

//Renvoie le rayon du joueur
float Joueur::getRayon() const
{
    return rayon;
}

//Renvoie la situation du joueur
OuEstJoueur Joueur::getSituation() const
{
    return situation;
}

//Renvoie la dernière position du joueur
const float *Joueur::getLastPosition() const
{
    return lastPosition;
}

//Renvoie l'oxygene du joueur
Oxygene &Joueur::getOxygene()
{
    return oxygene;
}

//Renvoie un tableau de planètes proches du joueur
vector<Planete *> Joueur::getPlaneteProche() const
{
    return pProche;
}

//Enlève toutes les planètes du tableau de planète proche du joueur
void Joueur::clearPlaneteProche()
{
    pProche.clear();
}

//Met a jour la position du joueur
void Joueur::updatePos(float deltatime)
{
    vitesse[0] = vitesse[0] + acceleration[0] * deltatime;
    vitesse[1] = vitesse[1] + acceleration[1] * deltatime;

    position[0] = position[0] + vitesse[0] * deltatime;
    position[1] = position[1] + vitesse[1] * deltatime;
}

//Met a jour la vitesse du joueur en lui donnant une  impulsion dans une direction donnée
void Joueur::impulsion(float orientation, float intensite)
{
    const double G = 10e2;

    vitesse[0] -= cos(orientation) * intensite * G / 2;
    vitesse[1] -= sin(orientation) * intensite * G / 2;
    situation = DANS_ATTRACTION;
}

//Met a jour l'oxygene et la vitesse du joueur lorsqu'il utilise son jetPack
void Joueur::JetPack(float directionX, float directionY)
{
    if (jetPackActive && jetPackActif && situation == DANS_ESPACE)
    {
        double angle;
        angle = atan2(position[1] - directionY, position[0] - directionX);
    
        impulsion(angle, 0.01f);
        std::chrono::duration<double> temps = std::chrono::duration<double>(oxygene.getTempsRestant().count() - 0.1f);
        oxygene.setTempsRestant(temps);
    }
}

//Renvoie si le jetPack du Joueur est activé
bool Joueur::getJetpackActive() const
{
    return jetPackActive;
}

//Met a jour l'etat du jetPack (activé ou désactivé)
void Joueur::setJetpackActive(const bool &etat)
{
    jetPackActive = etat;
}

//Renvoie si le jetPack du Joueur est actif
bool Joueur::getJetpackActif() const
{
    return jetPackActif;
}

///Met a jour l'etat du jetPack (actif ou non)
void Joueur::setJetpackActif(bool etat)
{
    if(jetPackActive && situation == DANS_ESPACE && etat)
        jetPackActif = true;
    else
        jetPackActif = false;
}

//Fonction de test regression de la classe joueur 
void Joueur::testRegression()
{
    cout<<endl;
    cout<<"test regression de la classe Joueur: "<<endl;


    cout << "constructeurs: ";
    Joueur j1;
    Joueur j2(2, 5);

    assert(j1.acceleration[0] == 0);
    assert(j1.acceleration[1] == 0);
    assert(j1.vitesse[0] == 0);
    assert(j1.vitesse[1] == 0);
    assert(j1.position[0] == 0);
    assert(j1.position[1] == 0);
    assert(j1.lastPosition[0] == 0);
    assert(j1.lastPosition[1] == 0);
    assert(j1.orientation == 0);
    assert(j1.pProche.empty());
    assert(j1.firstTimeOnPlanet == true);
    assert(j1.masse == 100);
    assert(j1.rayon == 20);

    assert(j2.acceleration[0] == 0);
    assert(j2.acceleration[1] == 0);
    assert(j2.vitesse[0] == 0);
    assert(j2.vitesse[1] == 0);
    assert(j2.position[0] == 0);
    assert(j2.position[1] == 0);
    assert(j2.lastPosition[0] == 0);
    assert(j2.lastPosition[1] == 0);
    assert(j2.orientation == 0);
    assert(j2.pProche.empty());
    assert(j2.firstTimeOnPlanet == true);
    assert(j2.masse == 2);
    assert(j2.rayon == 5);
    cout << "ok" << endl;

    cout << "setters: ";
    j1.setPosition(1, 2);
    assert(j1.position[0] == 1);
    assert(j1.position[1] == 2);

    j1.setVitesse(3, 4);
    assert(j1.vitesse[0] == 3);
    assert(j1.vitesse[1] == 4);

    j1.setAcceleration(5, 6);
    assert(j1.acceleration[0] == 5);
    assert(j1.acceleration[1] == 6);

    j1.setOrientation(7);
    assert(j1.orientation == 7);

    j1.setFirstTimeOnPlanet(false);
    assert(j1.firstTimeOnPlanet == false);

    j1.setLastPosition(8, 9);
    assert(j1.lastPosition[0] == 8);
    assert(j1.lastPosition[1] == 9);

    j1.setSituation(DANS_ATTRACTION);
    assert(j1.situation == DANS_ATTRACTION);

    j1.clearPlaneteProche();
    Planete p(1, 2, 3, 4, 5);
    j1.setPlaneteProche(p);
    assert(j1.pProche.size() == 1);
    assert(j1.pProche[0] == &p);

    j1.setJetpackActive(true);
    assert(j1.jetPackActive == true);
    cout<< "ok" << endl;

    cout << "getters: ";

    assert(j1.getPosition()[0] == 1);
    assert(j1.getPosition()[1] == 2);
    assert(j1.getVitesse()[0] == 3);
    assert(j1.getVitesse()[1] == 4);
    assert(j1.getAcceleration()[0] == 5);
    assert(j1.getAcceleration()[1] == 6);
    assert(j1.getMasse() == 100);
    assert(j1.getRayon() == 20);
    assert(j1.getSituation() == DANS_ATTRACTION);
    assert(j1.getLastPosition()[0] == 8);
    assert(j1.getLastPosition()[1] == 9);
    assert(j1.getPlaneteProche()[0] == &p);
    assert(j1.getFirstTimeOnPlanet() == false);
    assert(j1.getJetpackActive() == true);
    assert(&j1.getOxygene() == &j1.oxygene);
    cout << "ok" << endl;
    
    cout<< "clearPlaneteProche: ";
    j1.clearPlaneteProche();
    assert(j1.pProche.empty());
    cout << "ok" << endl;

    cout << "updatePos: ";
    j1.position[0] = 1;
    j1.position[1] = 1;
    j1.vitesse[0] = 1;
    j1.vitesse[1] = 1;
    j1.acceleration[0] = 1;
    j1.acceleration[1] = 1;
    j1.updatePos(1);
    assert(j1.getPosition()[0] == 3);
    assert(j1.getPosition()[1] == 3);
    assert(j1.getVitesse()[0] == 2);
    assert(j1.getVitesse()[1] == 2);
    cout<<"ok"<<endl;

    cout<< "impulsion: ";
    j1.vitesse[0] = 1;
    j1.vitesse[1] = 1;
    j1.impulsion(0, 2);
    assert(j1.vitesse[0] == 1-10e2);
    assert(j1.vitesse[1] == 1);
    assert(j1.situation == DANS_ATTRACTION);
    cout<<"ok"<<endl;

    cout << "JetPack: ";
    j1.position[0] = 1;
    j1.position[1] = 1;
    j1.oxygene.setTempsRestant(std::chrono::duration<double>(10));

    j1.jetPackActive = false;
    j1.JetPack(2, 2);
    assert(j1.position[0] == 1);
    assert(j1.position[1] == 1);
    assert(j1.oxygene.getTempsRestant().count() == 10);

    j1.jetPackActive = true;
    j1.jetPackActif = true;
    j1.JetPack(2, 2);
    assert(abs(j1.oxygene.getTempsRestant().count() - 9.9) < 1.e-8);
    cout<<"ok"<<endl;

}