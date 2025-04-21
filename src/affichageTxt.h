#ifndef AFFICHAGETXT_H
#define AFFICHAGETXT_H

#include "jeu.h"
#include <iostream>
#include <fstream>
using namespace std;

/**
 * @class AffichageTxt
 *
 * @brief Une classe pour afficher sous format texte le jeu
 */
class AffichageTxt
{
private:
/**
 * @param jeu : instance de la classe Jeu
 */
    Jeu jeu;
public:
    /**
     * @brief Constructeur de la classe AfficheTexte
     * @param hauteur : hauteur de la fenêtre
     * @param largeur : largeur de la fenêtre
     */
    AffichageTxt(int hauteur = 192, int largeur = 108);

    /**
     * @brief Demande à l'utilisateur de choisir le niveau
     * @return un entier qui représente le niveau choisi
     */
    unsigned int choixNiveau();

    /**
     * @brief Affiche les positions du joueur et des planètes
     */
    void afficherConsole();

    /**
     * @brief Demande a l'utilisateur des informations pour faire avancer le joeur ou mettre fin au jeu
     *
     * @param angle un entier qui représente l'angle du saut du joueur
     * @param intensite un entier qui représente l'intensité du saut du joueur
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