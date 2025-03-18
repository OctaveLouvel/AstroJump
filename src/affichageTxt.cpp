#include <iostream>
using namespace std;

#include "affichageTxt.h"
#include "jeu.h"
#include "assert.h"

AffichageTxt:: AffichageTxt(Jeu& j): jeu(j){}


unsigned int AffichageTxt::choixNiveau(){
    unsigned int niveau;
    cout<<"Choisir niveau : (1 <-> 1)"<<endl;
    cin>>niveau;
    return niveau;
}

void AffichageTxt::getEvent(float& angle,float& intensite)
{
    //cout<< "Fin du jeu ?: "<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;
    //cin>>finDuJeu;
    //if (finDuJeu) { return;} 

    cout<< "Se déplacer: "<<endl<<" Angle de déplacement (0° <-> 360°)"<<endl;
    cin>>angle;
    while(angle>= 0 || angle<=360)
    {
        cout<< "Angle invalide, veuillez entrer un angle entre 0 et 360"<<endl;
        cin>>angle;
    }

    cout<< "Intensité du déplacement (0 <-> 10): "<<endl;
    cin>>intensite;
    while(intensite>= 0 || intensite<=10)
    {
        cout<< "Intensité invalide, veuillez entrer une intensité entre 0 et 10"<<endl;
        cin>>intensite;
    }
}

void AffichageTxt::afficherTxt()
{
    cout<< "Position des planètes : "<<endl;
    for (int i=0; i<jeu.getNbPlanetes(); i++)
    {
        cout<< "| Planète "<<i+1<< " : "<<jeu.getPlanete(i).getPosition()[0]<< " , "<< jeu.getPlanete(i).getPosition()[1]<<" | "<<endl;
    }
    cout<<endl; 

    cout<< "Position du joueur : ["<<jeu.getJoueur().getPosition()[0] << " , "<<jeu.getJoueur().getPosition()[1]<<"]"<<endl;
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

// void AffichageTxt::boucleTxt(Jeu& jeu){
// //void boucleTxt(Jeu& jeu){
//     bool finDuJeu = false;
//     int niveau;
//     cout<<"Choisir niveau : 1"<<endl;
//     cin>>niveau;
//     //jeu.chargerNiveau(1);
    
//     jeu.nouvellePosition();
    
//     while(!finDuJeu)
//     {
//         afficherTxt(jeu);
//         unsigned int event[2];

//         switch (jeu.getJoueur().getSituation())
//         {
//             case SUR_PLANETE:
//                 getEventTxt(event, finDuJeu);
//                 if (!finDuJeu){ 
//                     jeu.nouvellePosition(event[0], event[1]);
//                 }
//                 break;

//             case DANS_ATTRACTION:
//                 jeu.nouvellePosition();
//                 break;

//             case DANS_ESPACE:
//                 bool changerDeDirection;
//                 cout<<"Veux tu changer de direction ?"<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;

//                 cin>>changerDeDirection;
//                 if (changerDeDirection)
//                 {
//                     getEventTxt(event,finDuJeu);
//                     if (!finDuJeu){
//                         jeu.nouvellePosition(event[0], event[1]);
//                     }
//                 }
//                 else 
//                 {
//                     jeu.nouvellePosition();
//                 }
//                 break;
//         }
//     }
// }