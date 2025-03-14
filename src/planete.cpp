#include "planete.h"
#include <iostream>
#include <assert.h>
using namespace std;

Planete::Planete(float pos[], float mas, float ray, float rayAtt) {
    position[0] = pos[0];
    position[1] = pos[1];
    masse = mas;
    rayon = ray;
    rayonAttraction = rayAtt;
}

Planete::~Planete() { }

float* Planete::getPosition() {
    return position;
}

float Planete::getMasse() {
    return masse;
}

float Planete::getRayon() {
    return rayon;
}

float Planete::getRayonAttraction() {
    return rayonAttraction;
}

void Planete:: testRegressionPlanete()
{
    cout<< "création de la planète"<<endl;
    float pos[2]= {1, 2};
    Planete p(pos, 10, 5, 3);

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
