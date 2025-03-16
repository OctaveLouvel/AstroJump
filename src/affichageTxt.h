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
    bool finDuJeu; // booleen qui reste vrai tant que le joueur ne veut pas finir la partie ou qu'il n'est pas mort;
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
     * @brief Gestion des events
     * @return un tableau deux 2 entiers: l'angle et l'intensité
     * 
    */
    int* getEventTxt();

    /**
    * @brief Boucle qui permet de faire l'affichage
    */
    void boucleTxt();
};

#endif