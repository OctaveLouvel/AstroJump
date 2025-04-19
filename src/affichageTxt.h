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
class AffichageTxt
{
private:
    Jeu jeu;
    // bool finDuJeu; // booleen qui reste vrai tant que le joueur ne veut pas finir la partie ou qu'il n'est pas mort;
public:
    /**
     * @brief Constructeur de la classe AfficheTexte
     */
    AffichageTxt(int hauteur = 192, int largeur = 108);

    /**
     * @brief Demande à l'utilisateur de choisir le niveau
     * @return un entier qui représente le niveau choisi
     */
    unsigned int choixNiveau();

    /**
     * @brief Affiche les positions des objets
     */
    void afficherConsole();

    /**
     * @brief Gestion des events
     *
     * @param angle un entier qui représente l'angle
     * @param intensite un entier qui représente l'intensité
     * @param finDuJeu vrai si le jeu est terminé
     */
    void getEvent(float &angle, float &intensite, bool &finDuJeu);

    /**
     * @brief initialise le fichier de log avec la position des planetes
     */
    void initFichierLog();
    /**
     * @brief rajoute tout ce qu'il faut dans le fichier de log à chaque itération (postion, vitesse et accélération du joueur)
     */
    void boucleFichierLog();

    /**
     * @brief Boucle qui permet de faire l'affichage
     */
    void boucle();
};

#endif