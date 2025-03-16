#include <iostream>
using namespace std;

#include "affichageTxt.h"
#include "jeu.h"
#include "assert.h"

//constructeur
//AffichageTxt::AffichageTxt() {}

void getEventTxt(unsigned int tab[], bool& finDuJeu)
{

    cout<< "Fin du jeu ?: "<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;
    cin>>finDuJeu;
    if (finDuJeu) { return;} 

    cout<< "Se déplacer: "<<endl<<" Angle de déplacement (0° <-> 360°)"<<endl;
    cin>>tab[0];
    assert(tab[0]>= 0 && tab[0]<=360);

    cout<< "Intensité du déplacement (0 <-> 10): "<<endl;
    cin>>tab[1];
    assert(tab[1]>= 0 && tab[1]<=10);
}


//void AffichageTxt::afficherTxt(const Jeu& jeu)
void afficherTxt(Jeu& jeu)
{
    cout<< "Position des planètes : "<<endl;
    for (int i=0; i<jeu.getNbPlanetes(); i++)
    {
        cout<< "| Planète "<<i+1<< " : "<<jeu.getPlanete(i).getPosition()[0]<< " , "<< jeu.getPlanete(i).getPosition()[1]<<" | "<<endl;
    }
    cout<<endl; 

    cout<< "Position du joueur : ["<<jeu.getJoueur().getPosition()[0]<< " , "<<jeu.getJoueur().getPosition()[1]<<"]"<<endl;
    cout<<endl;

    cout<< "Le joueur est : ";
    if (jeu.getJoueur().getSituation() == SUR_PLANETE)
    {
        cout<< "sur une planète"<<endl;
    }
    else if (jeu.getJoueur().getSituation() == DANS_ATTRACTION)
    {
        cout<< "dans l'attraction d'une planète"<<endl;
    }
    else if (jeu.getJoueur().getSituation() == DANS_ESPACE)
    {
        cout<< "dans l'espace"<<endl;
    }
    cout<<endl;
}

//void AffichageTxt::boucleTxt(Jeu& jeu)
void boucleTxt(Jeu& jeu)
{
    bool finDuJeu = false;
    int niveau;
    cout<<"Choisir niveau : 1"<<endl;
    cin>>niveau;
    //jeu.chargerNiveau(1);
    
    jeu.nouvellePosition();
    
    while(!finDuJeu)
    {
        afficherTxt(jeu);
        unsigned int event[2];

        switch (jeu.getJoueur().getSituation())
        {
            case SUR_PLANETE:
                getEventTxt(event, finDuJeu);
                if (!finDuJeu){ 
                    jeu.nouvellePosition(event[0], event[1]);
                }
                break;

            case DANS_ATTRACTION:
                jeu.nouvellePosition();
                break;

            case DANS_ESPACE:
                bool changerDeDirection;
                cout<<"Veux tu changer de direction ?"<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;

                cin>>changerDeDirection;
                if (changerDeDirection)
                {
                    getEventTxt(event,finDuJeu);
                    if (!finDuJeu){
                        jeu.nouvellePosition(event[0], event[1]);
                    }
                }
                else 
                {
                    jeu.nouvellePosition();
                }
                break;
        }
    }
}