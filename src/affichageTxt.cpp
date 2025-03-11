#include <affichageTxt.h>
#include <iostream>
using namespace std;

void AffichageTxt:: GetEvent()
{
    unsigned int angle, intensite;

    cout<< "Se déplacer: "<<endl<<" Angle de déplacement (0° - 360°)"<<endl;
    cin>>angle;

    cout<< "Intensité du déplacement (0-10): "<<endl;
    cin>>intensite;

    Jeu.impulsion(angle, intensite);
}