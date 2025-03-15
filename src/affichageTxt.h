#ifndef AFFICHAGETXT_H
#define AFFICHAGETXT_H

#include <iostream>
using namespace std;

class Jeu;

/**
    * @class AffichageTxt
    *
    * @brief Une classe pour afficher sous format texte les proprietes des objects
    */
class AffichageTxt{
private:
    Jeu& jeu;
public:
    /**
    * @brief Constructeur de la classe AfficheTexte
    */
    AffichageTxt();

    void afficherTxt();

    /**
    * @brief Gestion des events
    * @return correspond à la touche pressée
    */
    string getEvent();

    /**
    * @brief Boucle qui permet de faire l'affichage
    */
    void boucleTxt();
};

#endif