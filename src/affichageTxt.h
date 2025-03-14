#ifndef AFFICHAGETXT_H
#define AFFICHAGETXT_H

#include "jeu.h"
#include <iostream>
using namespace std;

/**
    * @class Affichage Texte
    *
    * @brief Une classe pour afficher sous format texte les proprietes des objects
    */
class AffichageTxt{
    private:
    Jeu jeu;

    public:
    /**
    * @brief Constructeur de la classe AfficheTexte
    */
    AffichageTxt();

    void afficherTxt();

    /**
    * @brief Gestion des events
    */
    void getEvent();

    /**
    * @brief Boucle qui permet de faire l'affichage
    */
    void boucleTxt();
};

#endif