#include <iostream>
#include <chrono>
#include <thread>
using namespace std;

#include "affichageTxt.h"
#include "jeu.h"
#include "assert.h"

AffichageTxt::AffichageTxt(int hauteur, int largeur) : jeu(hauteur, largeur)
{
}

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

void AffichageTxt::boucle()
{
    bool cancel = false;
    bool demander = false;
    cout << "test" << endl;
    int niveau = choixNiveau();
    cout << "test" << endl;
    // jeu.chargerNiveau(niveau);

    // int niveau = choixNiveau();
    jeu.setNumNiveau(niveau);
    initFichierLog();

    while (!cancel)
    {
        float angle, intensite;
        jeu.update(demander, cancel, 10.f);
        afficherConsole();
        boucleFichierLog();

        if (demander)
        {
            cout << "Le joueur est sur une planète" << endl;
            cout << "position du joueur: " << jeu.getJoueur().getPosition()[0] << " , " << jeu.getJoueur().getPosition()[1] << endl;

            getEvent(angle, intensite, cancel);
            // inversé à cause de SDL
            angle *= -(M_PI / 180);
            jeu.getJoueur().impulsion(angle, intensite);
        }

        this_thread::sleep_for(chrono::milliseconds(10));
    }
    cout << "PERDU" << endl;
}

void AffichageTxt::initFichierLog()
{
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
