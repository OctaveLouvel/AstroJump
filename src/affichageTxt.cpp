#include <iostream>
using namespace std;

#include "affichageTxt.h"
#include "jeu.h"

//AffichageTxt::AffichageTxt(){}

int* AffichageTxt::getEventTxt()
{
    unsigned int angle, intensite, finDuJeu;

    cout<< "Fin du jeu ?: "<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;
    cin>>finDuJeu;

    if (finDuJeu) return NULL;

    cout<< "Se déplacer: "<<endl<<" Angle de déplacement (0° <-> 360°)"<<endl;
    cin>>angle;

    cout<< "Intensité du déplacement (0 <-> 10): "<<endl;
    cin>>intensite;

    int tab[2] = {angle, intensite};

    return tab;
}


void AffichageTxt::afficherTxt()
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
    if (jeu.getJoueur().estSurPlanete()) cout<<"oui"<<endl;
    else cout<<"non"<<endl;

}

void AffichageTxt::boucleTxt()
{
    int niveau;
    cout<<"Choixir niveau : 1";
    cin>>niveau;
    jeu.chargerNiveau(1);
    
    while(!finDuJeu)
    {
        afficherTxt();

        switch (jeu.getJoueur().getSituation())
        {
            case SUR_PLANETE:
                cout<<"Le joueur est sur une planète"<<endl;
                int* event = getEventTxt();
                if (event == NULL) finDuJeu = true;
                else
                {
                    jeu.nouvellePosition(event[0], event[1]);
                }
                break;

            case DANS_ATTRACTION:
                cout<<"Le joueur est dans l'attraction d'une planète"<<endl;
                jeu.nouvellePosition();
                break;

            case DANS_ESPACE:
                bool changerDeDirection;
                cout<<"Le joueur est dans l'espace"<<endl;
                cout<<"Veux tu changer de direction ?"<<endl;

                cin>>changerDeDirection;
                if (changerDeDirection)
                {
                    int* event = getEventTxt();
                    if (event == NULL) finDuJeu = true;
                    else
                    {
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