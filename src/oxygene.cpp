#include <iostream>
#include <time.h>
#include "oxygene.h"
#include <assert.h>

using namespace std;

//Constructeur de la classe Oxygene
Oxygene::Oxygene() {}

//Destructeur de la classe Oxygene
Oxygene::~Oxygene() {}

//Retourne le temps restant d'oxygene
chrono::duration<double> Oxygene::getTempsRestant()
{
    return TempsRestant;
}

//Met a jour le temps restant d'oxygene
void Oxygene::setTempsRestant(chrono::duration<double> duree)
{
    TempsRestant = duree;
}

//Retourne le temps d'oxygene total
std::chrono::duration<double> Oxygene::getTempsTotal()
{
    return TempsTotal;
}

//Demarre le chrono de l'oxygene
void Oxygene::start(int temps)
{
    StartTime = chrono::steady_clock::now();
    TempsTotal = chrono::duration<double>(temps);

    setTempsRestant(chrono::duration<double>(temps));
}
//renvoie si le joueur a perdu ( il n'a plus d'oxygene )
bool Oxygene::perdu()
{
    EndTime = chrono::steady_clock::now();
    chrono::duration<double> tempsEcoulee = EndTime - StartTime;
    StartTime = EndTime;
    TempsRestant = TempsRestant - tempsEcoulee;

    if (TempsRestant.count() <= 0)
    {
        return true;
    }

    return false;
}

//Fonction de test regression de la classe Oxygene
void Oxygene:: testRegression(){

    cout<<endl;
    cout<<"test regression de la classe Oxygene: "<<endl;

    cout<<"construction de l'objet Oxygene"<<endl;
    Oxygene oxygene;


    cout<<"setTempsRestant:";
    oxygene.setTempsRestant(chrono::duration<double>(10));
    assert(oxygene.TempsRestant.count() == 10);
    cout<<"ok"<<endl;

    cout<<"getTempsRestant:";
    assert(oxygene.getTempsRestant().count() == 10);
    cout<<"ok"<<endl;

    cout<<"start:";
    oxygene.start(20);
    assert(oxygene.StartTime == chrono::steady_clock::now());
    assert(oxygene.TempsTotal.count() == 20);
    assert(oxygene.TempsRestant.count() == 20);
    cout<<"ok"<<endl;

    cout<<"getTempsTotal:";
    assert(oxygene.getTempsTotal().count() == 20);
    cout<<"ok"<<endl;

    cout<<"perdu:";
    oxygene.TempsRestant = chrono::duration<double>(10);
    assert(oxygene.perdu() == false);
    oxygene.TempsRestant= chrono::duration<double>(0);
    assert(oxygene.perdu() == true);
    cout<<"ok"<<endl;

    cout<<"destruction de l'objet Oxygene"<<endl;

}
