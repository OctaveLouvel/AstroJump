#ifndef AFFICHAGETXT_H
#define AFFICHAGETXT_H

#include "jeu.h"
#include <iostream>
#include <fstream>
using namespace std;

/**
    * @class AffichageTxt
    *
    * @brief Une classe pour afficher sous format texte les proprietes des objects
    */
class AffichageTxt{
private:
    Jeu jeu;
    // bool finDuJeu; // booleen qui reste vrai tant que le joueur ne veut pas finir la partie ou qu'il n'est pas mort;
public:
    /**
    * @brief Constructeur de la classe AfficheTexte
    */
    AffichageTxt();

    /**
    * @brief Demande à l'utilisateur de choisir le niveau
    * @return un entier qui représente le niveau choisi
    */
    unsigned int choixNiveau();

    /**
    * @brief Affiche les positions des objets
    */
    void afficherTxt();

    /**
    * @brief Gestion des events
    * 
    * @param angle un entier qui représente l'angle
    * @param intensite un entier qui représente l'intensité
    */
    void getEventTxt(float& angle,float& intensite, bool& finDuJeu);

    void initFichierLog();
    void boucleFichierLog();

    /**
    * @brief Boucle qui permet de faire l'affichage
    */
    void boucleTxt();
};

#endif