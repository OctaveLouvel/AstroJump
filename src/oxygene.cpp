#include <iostream>
#include <time.h>
#include "oxygene.h"

using namespace std;

Oxygene::Oxygene()
{
    Running = false;
}

Oxygene::~Oxygene(){}

chrono::duration<double> Oxygene::getTempsRestant()
{
    return TempsRestant;
}

void Oxygene::setTempsRestant(chrono::duration<double> duree)
{
    TempsRestant = duree;
}

std::chrono::duration<double> Oxygene::getTempsTotal(){
    return TempsTotal;
}

void Oxygene::start(int temps)
{
    Running = true;
    StartTime = chrono::steady_clock::now();
    TempsTotal = chrono::duration<double>(temps);
    //setTempsRestant(chrono::duration<double>(50));

    setTempsRestant(chrono::duration<double>(temps));

}

void Oxygene:: stop(){
    Running = false;
    EndTime = chrono::steady_clock::now();
    TempsRestant = TempsRestant - (EndTime - StartTime);
}

bool Oxygene:: perdu()
{
    if (Running) {
        EndTime = chrono::steady_clock::now();
        chrono::duration<double> tempsEcoulee = EndTime - StartTime;
        StartTime = EndTime;
        TempsRestant= TempsRestant - tempsEcoulee;

        //cout<<"Temps restant: "<<Duree.count()<<endl;

        if (TempsRestant.count() <= 0)
        {
            stop();
            return true;
        }
    }
    return false;
}