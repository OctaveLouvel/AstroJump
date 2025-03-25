#include <iostream>
#include <time.h>
#include "oxygene.h"

using namespace std;

Oxygene::Oxygene()
{
    Running = false;
}

Oxygene::~Oxygene(){}

void Oxygene::start()
{
    Running = true;
    StartTime = chrono::system_clock::now();
}

void Oxygene:: stop(){
    Running = false;
    EndTime = chrono::system_clock::now();
    chrono::duration<double> duree = EndTime - StartTime;
}

bool Oxygene:: perdu(std::chrono::duration<double> duree)
{
    EndTime = chrono::system_clock::now();
    chrono::duration<double> tempsEcoulee = EndTime - StartTime;

    //cout<< endl<< tempsEcoulee.count() << endl<<endl;

    if (tempsEcoulee >= duree)
    {
        stop();
        return true;
    }
    return false;
}
