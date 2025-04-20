#ifndef JEU_H
#define JEU_H
#include <string>
#include <iostream>
#include <vector>
#include <time.h>
#include <math.h>
using namespace std;

#include "joueur.h"
#include "planete.h"

/**
 * @class Jeu
 *
 * @brief La classe principale de calculs et le contôleur
 */
class Jeu
{
private:
    /**
     * @param hauteur : la hauteur de la fenêtre
     * @param largeur : la largeur de la fenêtre
     * @param j : le joueur
     * @param nbPlanete : le nombre de planètes
     * @param numNiveau : le numéro du niveau
     * @param maxNumNiveau : le nombre maximum de niveaux
     * @param tab_p : le tableau de planètes
     * @param timer : le timer pour avoir 1/2/3 étoiles
     */
    int hauteur;
    int largeur;
    Joueur j;
    int nbPlanete;
    int numNiveau;
    int maxNumNiveau;
    vector<Planete> tab_p;
    // vector<Planete*> pProche;
    //clock_t timer; // Timer pour avoir 1/2/3 étoiles
    bool finNiveau;
    bool perdu;

public:
    /**
     * @brief Constructeur de Jeu
     */
    Jeu(int haut = 1920, int larg = 1080);

    /**
     * @brief Destructeur de Jeu
     */
    ~Jeu();

    /**
     * @brief Arrete le niveau en cours
     */
    void terminerNiveau();

    /**
     * @brief Charge le niveau
     */
    void chargerNiveau();

    /**
     * @return un entier qui correspond au niveau
     */
    int getNumNiveau() const;

    /**
     * @return un entier qui correspond au nombre de niveaux
     */
    int getNombreNiveau() const;

    bool getFinNiveau() const;

    bool getPerdu() const;

    /**
     * @brief Set le numéro du niveau
     * @param num : le numéro du niveau
     */
    void setNumNiveau(int num);

    void setFinNiveau(bool fin);

    void setPerdu(bool fin);

    /**
     * @return retourne le carré de la distance entre le joueur et une planête
     */
    float cubicDistance(const Planete &p) const;

    // Par rapport au joueur
    /**
     * @brief Applique la gravité au joueur
     * @param p le tableau de planete dans le rayon de gravité
     */
    void gravite();

    /**
     * @brief appelé chaque frame pour le déplacement du joueur
     */
    void updatePos(float deltatime);

    /**
     * @brief Permet de repositionner le joueur sur la surface d'une planète
     */
    void calculateIntersection(const vector<Planete *> p);

    /**
     * @brief change la situation du joueur
     */
    void updateSituation();

    /**
     * @brief appelé chaque frame pour toute les opérations relatives
     * à ce qui est fait à chaque moment
     * @param demander donne à l'affiche le moment auquel il doit prendre en compte les action
     * @param finDuJeu si vrai alors le jeu est fini
     */
    void update(bool &demander, bool &finDuJeu, float deltatim);

    // asseceurs
    /**
     * @return entier, le nombre de planetes
     */
    int getNbPlanetes() const;

    /**
     * @return entier, le nombre de planetes dynamique
     * 
     * SUPPRIMERRRRRRRR
     */
    int getNbPlanetesDynamique() const;

    /**
     * @return Un pointeur sur le joueur
     */
    Joueur &getJoueur();

    /**
     * @param indice l'indice de la planete recupérée
     * @return Le tableau de planete
     */
    const Planete &getPlanete(int indice) const;

    // vector<Planete*> getPlaneteProche()const;

    /**
     * @return La hauteur de la fenêtre de jeu
     */
    int getHauteur() const;

    /**
     * @return La largeur de la fenêtre de jeu
     */
    int getLargeur() const;

    /**
     * @brief Fonction de test de régression de la classe Jeu
     */
    static void testRegression();
};

#endif