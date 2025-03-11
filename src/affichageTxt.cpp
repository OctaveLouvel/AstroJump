#include <affichageTxt.h>
#include <iostream>
using namespace std;

void AffichageTxt:: getEvent()
{
    unsigned int angle, intensite;

    cout<< "Se déplacer: "<<endl<<" Angle de déplacement (0° - 360°)"<<endl;
    cin>>angle;

    cout<< "Intensité du déplacement (0-10): "<<endl;
    cin>>intensite;

    jeu.impulsion(angle, intensite);
}

char* tabXYasChar()
{
    /
}

void AffichageTxt:: afficherTxt ()
{
    cout<< "Position des planètes : "<<endl;
    for (int i=0; i<jeu.getNbPlanetes(); i++)
    {
        cout<< "| Planète "<<i+1<< " : "<<jeu.getPlanete(i).getPosition()[0]<< ' , '<< jeu.getPlanete(i).getPosition()[1]<< ' |'<<endl;
    }
    cout<<endl; 

    cout<< "Position du joueur : "<<jeu.getJoueur().getPosition()[0]<< ' , '<< jeu.getJoueur().getPosition()[1]<<endl;
    cout<<endl;

    cout<< "Le joueur est posé sur une planète: ";
    if (jeu.getJoueur().getSurPlanete()) cout<<"oui"<<endl;
    else cout<<"non"<<endl;

}

void AffichageTxt:: boucleTxt ()
{
    int niveau;
    cout<<"Choixir niveau : 1";
    cin>>niveau;
    jeu.chargerNiveau(1);
    

    bool ok = true;

    do
    {
        afficherTxt();

        jeu.boucleJeu();

    } while (ok);
    


}