#include "planete.h"
#include <iostream>
#include <assert.h>
using namespace std;

Planete::Planete(){}

Planete::Planete(float posX, float posY, float mas, float ray, float rayAtt, Type t) {
    type = t;
    position[0] = posX;
    position[1] = posY;
    masse = mas;
    rayon = ray;
    rayonAttraction = rayAtt;
}

Planete::~Planete() { }

const float* Planete::getPosition() const{
    return position;
}

float Planete::getMasse() const{
    return masse;
}

float Planete::getRayon() const{
    return rayon;
}

float Planete::getRayonAttraction() const{
    return rayonAttraction;
}

Type Planete::getType()const{
    return type;
}

void Planete:: testRegression()
{
    cout<< "création de la planète"<<endl;
    Planete p(1,2, 10, 5, 3);

    cout<< "Test du constructeur"<<endl;
    assert(p.position[0]==1);
    assert(p.position[1]==2);
    assert(p.masse==10);
    assert(p.rayon==5);
    assert(p.rayonAttraction==3);

    cout<< "Test des getters"<<endl;
    assert(p.getPosition()[0]==1);
    assert(p.getPosition()[1]==2);
    assert(p.getMasse()==10);
    assert(p.getRayon()==5);
    assert(p.getRayonAttraction()==3);

    cout<< "Tests ok"<<endl;
}
