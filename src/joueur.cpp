#include <iostream>
using namespace std;
#include "joueur.h"
#include <assert.h>
#include <chrono>

const double G = 10e2;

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

Joueur::~Joueur()
{
    pProche.clear();
}

void Joueur::setPosition(float posX, float posY)
{
    if (isnan(posY))
    {
        cerr << "Error" << endl;
        return;
    }
    position[0] = posX;
    position[1] = posY;
}

bool Joueur::getFirstTimeOnPlanet() const
{
    return firstTimeOnPlanet;
}

void Joueur::setFirstTimeOnPlanet(bool value)
{
    firstTimeOnPlanet = value;
}

void Joueur::setVitesse(float vitX, float vitY)
{
    vitesse[0] = vitX;
    vitesse[1] = vitY;
}

void Joueur::setAcceleration(float accX, float accY)
{
    acceleration[0] = accX;
    acceleration[1] = accY;
}

void Joueur::setOrientation(float angle)
{
    assert(angle >= 0 && angle <= 360);
    orientation = angle;
}

void Joueur::setSituation(OuEstJoueur sit)
{
    situation = sit;
}

void Joueur::setLastPosition(float posX, float posY)
{
    lastPosition[0] = posX;
    lastPosition[1] = posY;
}

void Joueur::setPlaneteProche(Planete &p)
{
    pProche.push_back(&p);
}

const float *Joueur::getPosition() const
{
    return position;
}

const float *Joueur::getVitesse() const
{
    return vitesse;
}

const float *Joueur::getAcceleration() const
{
    return acceleration;
}

float Joueur::getMasse() const
{
    return masse;
}

float Joueur::getRayon() const
{
    return rayon;
}

OuEstJoueur Joueur::getSituation() const
{
    return situation;
}

const float *Joueur::getLastPosition() const
{
    return lastPosition;
}

Oxygene &Joueur::getOxygene()
{
    return oxygene;
}

vector<Planete *> Joueur::getPlaneteProche() const
{
    return pProche;
}

void Joueur::clearPlaneteProche()
{
    pProche.clear();
}

void Joueur::updatePos(float deltatime)
{
    vitesse[0] = vitesse[0] + acceleration[0] * deltatime;
    vitesse[1] = vitesse[1] + acceleration[1] * deltatime;

    position[0] = position[0] + vitesse[0] * deltatime;
    position[1] = position[1] + vitesse[1] * deltatime;
}

void Joueur::impulsion(float orientation, float intensite)
{
    vitesse[0] -= cos(orientation) * intensite * G / 2;
    vitesse[1] -= sin(orientation) * intensite * G / 2;
    situation = DANS_ATTRACTION;
}

void Joueur::JetPack(float directionX, float directionY)
{
    double angle;
    angle = atan2(position[1] - directionY, position[0] - directionX);
    if (jetPackActive)
    {
        impulsion(angle, 0.1f);
        std::chrono::duration<double> temps = std::chrono::duration<double>(oxygene.getTempsRestant().count() - 0.1f);
        oxygene.setTempsRestant(temps);
    }
}

bool Joueur::getJetpackActive() const
{
    return jetPackActive;
}

void Joueur::setJetpackActive(bool etat)
{
    jetPackActive = etat;
}

void Joueur::testRegression()
{
    cout << "creation du joueur" << endl;
    Joueur joueur1;
    Joueur joueur2(2, 5);

    cout << "Test du constructeur" << endl;
    assert(joueur1.acceleration[0] == 0);
    assert(joueur1.acceleration[1] == 0);
    assert(joueur1.vitesse[0] == 0);
    assert(joueur1.vitesse[1] == 0);
    assert(joueur1.position[0] == 0);
    assert(joueur1.position[1] == 0);
    assert(joueur1.orientation == 0);
    assert(joueur1.masse == 1);
    assert(joueur1.rayon == 1);

    assert(joueur2.acceleration[0] == 0);
    assert(joueur2.acceleration[1] == 0);
    assert(joueur2.vitesse[0] == 0);
    assert(joueur2.vitesse[1] == 0);
    assert(joueur2.position[0] == 0);
    assert(joueur2.position[1] == 0);
    assert(joueur2.orientation == 0);
    assert(joueur2.masse == 2);
    assert(joueur2.rayon == 5);

    cout << "Test des setters" << endl;
    joueur1.setPosition(1, 2);
    assert(joueur1.position[0] == 1);
    assert(joueur1.position[1] == 2);

    joueur1.setVitesse(3, 4);
    assert(joueur1.vitesse[0] == 3);
    assert(joueur1.vitesse[1] == 4);

    joueur1.setAcceleration(5, 6);
    assert(joueur1.acceleration[0] == 5);
    assert(joueur1.acceleration[1] == 6);

    joueur1.setOrientation(7);
    assert(joueur1.orientation == 7);

    cout << "Test des getters" << endl;
    assert(joueur1.getPosition()[0] == 1);
    assert(joueur1.getPosition()[1] == 2);

    assert(joueur1.getVitesse()[0] == 3);
    assert(joueur1.getVitesse()[1] == 4);

    assert(joueur1.getAcceleration()[0] == 5);
    assert(joueur1.getAcceleration()[1] == 6);

    assert(joueur1.getMasse() == 1);
    assert(joueur1.getRayon() == 1);

    cout << "Tests ok" << endl;
}