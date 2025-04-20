#include <iostream>
#include <chrono>
#include <thread>
using namespace std;

#include "affichageTxt.h"
#include "jeu.h"
#include "assert.h"


AffichageTxt:: AffichageTxt(int hauteur, int largeur) : jeu(hauteur,largeur){}

unsigned int AffichageTxt::choixNiveau()
{
    int niveau;
    cout << "Choisir niveau : (1 <-> " << jeu.getNombreNiveau() + 1 << ')' << endl;
    cin >> niveau;
    while (niveau < 1 || niveau > jeu.getNombreNiveau() + 1)
    {
        cout << "Niveau invalide, veuillez entrer un Niveau entre 1 et " << jeu.getNombreNiveau() + 1 << endl;
        cout << "Choisir niveau : (1 <-> " << jeu.getNombreNiveau() + 1 << ')' << endl;
        cin >> niveau;
    }

    return niveau - 1;
}

void AffichageTxt::getEvent(float &angle, float &intensite, bool &finDuJeu)
{
    // cout<< "Fin du jeu ?: "<<endl<<" 0: non"<<endl<<" 1: oui"<<endl;
    // cin>>finDuJeu;
    // if (finDuJeu) { return;}

    cout << "Se déplacer: " << endl
         << " Angle de déplacement (0° <-> 360°)" << endl;
    cin >> angle;
    while (angle < 0 || angle >= 360)
    {
        cout << angle << endl;
        cout << "Angle invalide, veuillez entrer un angle entre 0 et 360" << endl;
        cin >> angle;
    }

    cout << "Intensité du déplacement (0 <-> 10): " << endl;
    cin >> intensite;
    while (intensite < 0 || intensite > 10)
    {
        cout << "Intensité invalide, veuillez entrer une intensité entre 0 et 10" << endl;
        cin >> intensite;
    }
}

void AffichageTxt::afficherConsole()
{
    cout << "Planètes : " << endl;
    for (int i = 0; i < jeu.getNbPlanetes(); i++)
    {
        cout << "| Position " << i + 1 << " =\t" << jeu.getPlanete(i).getPosition()[0] << " , " << jeu.getPlanete(i).getPosition()[1] << endl;
    }
    cout << "Joueur :" << endl;
    cout << "| Position =\t" << jeu.getJoueur().getPosition()[0] << " , " << jeu.getJoueur().getPosition()[1] << endl;
    cout << "| Vitesse =\t" << jeu.getJoueur().getVitesse()[0] << " , " << jeu.getJoueur().getVitesse()[1] << endl;
    cout << "| Accélé =\t" << jeu.getJoueur().getAcceleration()[0] << " , " << jeu.getJoueur().getAcceleration()[1] << endl;

    cout << "| Situation =\t";
    if (jeu.getJoueur().getSituation() == SUR_PLANETE)
    {
        cout << "Sol" << endl;
    }
    else if (jeu.getJoueur().getSituation() == DANS_ATTRACTION)
    {
        cout << "Attraction" << endl;
    }
    else if (jeu.getJoueur().getSituation() == DANS_ESPACE)
    {
        cout << "Espace" << endl;
    }
    cout << endl;
}

void AffichageTxt::boucle(){
	float fps = 75;
	float tick = 240;
	// float fpscounter = 0, tickcounter = 0;
	// float deltatimeFps = 1/fps, 
    float deltatimeTick = 1/tick;
	
	bool cancel = false, demander = false;
	float angle, intensite;
	int numNiveau = 1;

	jeu.setNumNiveau(1);
    cout<< "Niveau : "<< jeu.getNumNiveau() << endl;
    initFichierLog();
	
	while(!cancel){
        if(numNiveau != jeu.getNumNiveau()){
            initFichierLog();
            cout<< "Niveau : "<< jeu.getNumNiveau() << endl;
        }

        afficherConsole();
        jeu.update(demander, cancel, deltatimeTick);
        boucleFichierLog();

        if (demander)
        {
            cout << "Le joueur est sur une planète" << endl;
            cout << "position du joueur: " << jeu.getJoueur().getPosition()[0] << " , " << jeu.getJoueur().getPosition()[1] << endl;

            getEvent(angle, intensite, cancel);
            angle *= (M_PI / 180);
            jeu.getJoueur().impulsion(angle, intensite);
        }
        
	}
}


void AffichageTxt::initFichierLog(){
    ofstream file("../log/log.txt");

    if (file.is_open())
    {
        file.clear();
        file << jeu.getLargeur() << ';' << jeu.getHauteur() << endl;
        file << jeu.getNbPlanetes() << endl;
        for (int i = 0; i < jeu.getNbPlanetes(); i++)
        {
            file << jeu.getPlanete(i).getPosition()[0] << ',' << jeu.getPlanete(i).getPosition()[1] << ';';
        }
        file << endl;
        for (int i = 0; i < jeu.getNbPlanetes(); i++)
        {
            file << jeu.getPlanete(i).getRayon() << ';';
        }
        file << endl;
        for (int i = 0; i < jeu.getNbPlanetes(); i++)
        {
            file << jeu.getPlanete(i).getRayonAttraction() << ';';
        }
        file << endl;
        file.close();
    }
}

void AffichageTxt::boucleFichierLog()
{
    ofstream file("../log/log.txt", ios::app);

    if (file.is_open())
    {
        file << jeu.getJoueur().getPosition()[0] << ',' << jeu.getJoueur().getPosition()[1] << '|' << jeu.getJoueur().getVitesse()[0] << ',' << jeu.getJoueur().getVitesse()[1] << '|' << jeu.getJoueur().getAcceleration()[0] << ',' << jeu.getJoueur().getAcceleration()[1] << ';';
        file.close();
    }
}
