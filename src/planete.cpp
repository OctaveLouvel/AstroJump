#include "planete.h"
#include <iostream>
#include <assert.h>
using namespace std;

//constructeur de la classe planète
Planete::Planete(float posX, float posY, float mas, float ray, float rayAtt, int t, float vitX, float vitY, float accX, float accY)
{
    type = static_cast<Type>(t);
    position[0] = posX;
    position[1] = posY;
    vitesse[0] = vitX;
    vitesse[1] = vitY;
    acceleration[0] = accX;
    acceleration[1] = accY;
    masse = mas;
    rayon = ray;
    rayonAttraction = rayAtt;
}

//Destructeur de la classe Planète
Planete::~Planete() {}

//Surcharge de l'opérateur == pour determiner si deux planètes sont égales
bool Planete::operator==(const Planete &autre) const
{
    return (position[0] == autre.position[0] &&
            position[1] == autre.position[1] &&
            vitesse[0] == autre.vitesse[0] &&
            vitesse[1] == autre.vitesse[1] &&
            acceleration[0] == autre.acceleration[0] &&
            acceleration[1] == autre.acceleration[1] &&
            masse == autre.masse &&
            rayon == autre.rayon &&
            rayonAttraction == autre.rayonAttraction &&
            type == autre.type);
}

//Retourne la position de la planète
const float *Planete::getPosition() const
{
    return position;
}

//Retourne la vitesse de la planète
const float *Planete::getVitesse() const
{
    return vitesse;
}

//Retourne l'acceleration de la planète
const float *Planete::getAcceleration() const
{
    return acceleration;
}

// Retourne la masse de la planète
float Planete::getMasse() const
{
    return masse;
}

//Retourne le rayon de la planète
float Planete::getRayon() const
{
    return rayon;
}

// Retourne le rayon d'attraction de la planète
float Planete::getRayonAttraction() const
{
    return rayonAttraction;
}

//Retourne le type de la planète
Type Planete::getType() const
{
    return type;
}

//Met a jour la position de la planète en fonction de sa vitesse et son acceleration
void Planete::updatePos(const float &deltatime)
{

    vitesse[0] = vitesse[0] + acceleration[0] * deltatime;
    vitesse[1] = vitesse[1] + acceleration[1] * deltatime;

    position[0] = position[0] + vitesse[0] * deltatime;
    position[1] = position[1] + vitesse[1] * deltatime;

    if (position[1] < 0.f)
    {
        vitesse[1] = -vitesse[1];
        position[1] = 0.f;
    }
    if (position[1] > 1080.f)
    {
        vitesse[1] = -vitesse[1];
        position[1] = 1080;
    }
    if (position[0] < 0.f)
    {
        vitesse[0] = -vitesse[0];
        position[0] = 9.f;
    }
}

//Fonction de test regression de la classe Planete
void Planete::testRegression()
{
    cout << "création de la planète" << endl;
    Planete p(1, 2, 10, 5, 3);

    cout << "Test du constructeur" << endl;
    assert(p.position[0] == 1);
    assert(p.position[1] == 2);
    assert(p.masse == 10);
    assert(p.rayon == 5);
    assert(p.rayonAttraction == 3);

    cout << "Test des getters" << endl;
    assert(p.getPosition()[0] == 1);
    assert(p.getPosition()[1] == 2);
    assert(p.getMasse() == 10);
    assert(p.getRayon() == 5);
    assert(p.getRayonAttraction() == 3);

    cout << "Tests ok" << endl;
}
