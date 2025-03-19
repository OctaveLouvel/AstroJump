#include <iostream>
#include <chrono>
#include <thread>
using namespace std;

#include "affichageTxt.h"
#include "jeu.h"
#include "assert.h"


AffichageTxt:: AffichageTxt(){}

unsigned int AffichageTxt::choixNiveau(){
    unsigned int niveau;
    cout<<"Choisir niveau : (1 <-> 1)"<<endl;
    cin>>niveau;
    return niveau;
}

void AffichageTxt::getEventTxt(float& angle,float& intensite, bool& finDuJeu)
{
    // cout<< "Fin du jeu ?: "<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;
    // cin>>finDuJeu;
    // if (finDuJeu) { return;} 

    cout<< "Se déplacer: "<<endl<<" Angle de déplacement (0° <-> 360°)"<<endl;
    cin>>angle;
    while(angle< 0 || angle>=360)
    {
        cout << angle << endl;
        cout<< "Angle invalide, veuillez entrer un angle entre 0 et 360"<<endl;
        cin>>angle;
    }

    cout<< "Intensité du déplacement (0 <-> 10): "<<endl;
    cin>>intensite;
    while(intensite< 0 || intensite>10)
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


void AffichageTxt::boucleTxt(){
    bool finDuJeu = false;
    //int niveau = choixNiveau();
    jeu.chargerNiveau(1);
    initFichierLog();

     while(!finDuJeu)
    {
        float angle, intensite;
        boucleFichierLog();
        if (jeu.update())
        { 
            getEventTxt(angle, intensite, finDuJeu);
            jeu.impulsion(angle, intensite);
        }
        //this_thread::sleep_for(chrono::milliseconds(100));
        afficherTxt();

        
        // switch (jeu.getJoueur().getSituation())
        // {
        //     case SUR_PLANETE:
        //         getEventTxt(angle, intensite, finDuJeu);
        //         if (!finDuJeu){ 
        //             jeu.impulsion(angle, intensite);
        //         }
        //         break;

        //     case DANS_ATTRACTION:
        //         break;

        //     case DANS_ESPACE:
        //         bool changerDeDirection;
        //         cout<<"Veux tu changer de direction ?"<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;
        //         cin>>changerDeDirection;
        //         if (changerDeDirection)
        //         {
        //             getEventTxt(event,finDuJeu);
        //             if (!finDuJeu){
        //                 jeu.nouvellePosition(event[0], event[1]);
        //             }
        //         }
        //         else 
        //         {
        //             jeu.nouvellePosition();
        //         }
        //         break;
        // }
        
    }
}

void AffichageTxt::initFichierLog(){
    ofstream file("../log/log.txt");

    if(file.is_open()){
        file.clear();
        file<< jeu.getHauteur() << ';' << jeu.getLargeur() << endl;
        file<< jeu.getNbPlanetes() << endl;
        for(int i = 0; i<jeu.getNbPlanetes(); i++){
            file<< jeu.getPlanete(i).getPosition()[0] << ',' << jeu.getPlanete(i).getPosition()[1] << ';';
        }
        file << endl;
        for(int i = 0; i<jeu.getNbPlanetes(); i++){
            file<< jeu.getPlanete(i).getRayon() << ';';
        }
        file << endl;
        for(int i = 0; i<jeu.getNbPlanetes(); i++){
            file<< jeu.getPlanete(i).getRayonAttraction() << ';';
        }
        file << endl;
        file.close();
    }
}

void AffichageTxt::boucleFichierLog(){
    ofstream file("../log/log.txt",ios::app);

    if(file.is_open()){
        file << jeu.getJoueur().getPosition()[0] << ',' << jeu.getJoueur().getPosition()[1] << '|' <<
        jeu.getJoueur().getVitesse()[0] << ',' << jeu.getJoueur().getVitesse()[1] << '|' <<
        jeu.getJoueur().getAcceleration()[0] << ',' << jeu.getJoueur().getAcceleration()[1] << ';';
        file.close();
    }
}
