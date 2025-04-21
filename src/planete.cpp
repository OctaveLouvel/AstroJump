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
    cout<<endl;
    cout<<"test regression de la classe Planete: "<<endl;

    cout << "constructeur: ";
    Planete p1(1, 2, 3, 4, 5);
    assert(p1.position[0] == 1);
    assert(p1.position[1] == 2);
    assert(p1.masse == 3);
    assert(p1.rayon == 4);
    assert(p1.rayonAttraction == 5);
    assert(p1.type == 0);
    assert(p1.vitesse[0] == 0);
    assert(p1.vitesse[1] == 0);
    assert(p1.acceleration[0] == 0);
    assert(p1.acceleration[1] == 0);

    Planete p2(1, 2, 3, 4, 5, 1, 6, 7, 8, 9);
    assert(p2.position[0] == 1);
    assert(p2.position[1] == 2);
    assert(p2.masse == 3);
    assert(p2.rayon == 4);
    assert(p2.rayonAttraction == 5);
    assert(p2.type == 1);
    assert(p2.vitesse[0] == 6);
    assert(p2.vitesse[1] == 7);
    assert(p2.acceleration[0] == 8);
    assert(p2.acceleration[1] == 9);
    cout << "ok" << endl;

    cout<< "operateur == : ";
    Planete p3(1, 2, 3, 4, 5);
    assert(p1 == p3);
    assert(!(p1 == p2));
    cout << "ok" << endl;

    cout << "test des getters";
    assert(p2.getPosition()[0] == 1);
    assert(p2.getPosition()[1] == 2);
    assert(p2.getMasse() == 3);
    assert(p2.getRayon() == 4);
    assert(p2.getRayonAttraction() == 5);
    assert(p2.getType() == 1);
    assert(p2.getVitesse()[0] == 6);
    assert(p2.getVitesse()[1] == 7);
    assert(p2.getAcceleration()[0] == 8);
    assert(p2.getAcceleration()[1] == 9);
    cout << "ok" << endl;

    cout << "updatePos: ";
    p1.updatePos(1);
    assert(p1.position()[0] == 1);
    assert(p1.position()[1] == 2);
    assert(p1.vitesse()[0] == 0);
    assert(p1.vitesse()[1] == 0);

    Planete p4(1,1,1,1,1,1,1,1,1);
    p4.updatePos(1);
    assert(p4.vitesse[0] == 2);
    assert(p4.vitesse[1] == 2);
    assert(p4.position[0] == 3);
    assert(p4.position[1] == 3);

    p4.position[1] = 1080;
    p4.vitesse[1] = 1;
    p4.acceleration[1] = 1;
    p4.updatePos(1);
    assert(p4.position[1] == 1080);
    assert(p4.vitesse[1] == -2);

    p4.position[1] = 0;
    p4.vitesse[1] = 1;
    p4.acceleration[1] = 1;
    p4.updatePos(1);
    assert(p4.position[1] == 0);
    assert(p4.vitesse[1] == -2);

    p4.position[0] = 0;
    p4.vitesse[0] = 1;
    p4.acceleration[0] = 1;
    p4.updatePos(1);
    assert(p4.position[0] == 0);
    assert(p4.vitesse[0] == -2);

    cout<<"ok"<<endl;

    cout << "destruction des objets planètes" << endl;
    p1.~Planete();
    p2.~Planete();
    p3.~Planete();
    p4.~Planete();


}
