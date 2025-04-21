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
     * @param numNiveau : le numéro du niveau en cours
     * @param maxNumNiveau : le nombre maximum de niveaux
     * @param tab_p : le tableau de planètes
     * @param finNiveau : booléen qui indique si le joueur a fini le niveau
     * @param perdu : booléen qui indique si le joueur a perdu dans le niveau
     */
    int hauteur;
    int largeur;
    Joueur j;
    int nbPlanete;
    int numNiveau;
    int maxNumNiveau;
    vector<Planete> tab_p;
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
     * @brief Charge un niveau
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

    /**
     * @return booléen qui indique si le joueur a fini le niveau
     */
    bool getFinNiveau() const;

    /**
     * @return booléen qui indique si le joueur a perdu dans le niveau
     */
    bool getPerdu() const;

    /**
     * @brief Met a jour le numéro du niveau
     * @param num : le numéro du niveau
     */
    void setNumNiveau(int num);

    /**
     * @brief Met a jour la valeur de FinNiveau
     * @param fin : valeur de FinNiveau (vrai ou faux)
     */
    void setFinNiveau(bool fin);

    /**
     * @brief Met a jour la valeur de Perdu
     * @param fin : valeur de Perdu (vrai ou faux)
     */
    void setPerdu(bool fin);

    /**
     * @return retourne le carré de la distance entre le joueur et une planête
     * @param p : planete avec laquel on fait les calculs
     */
    float cubicDistance(const Planete &p) const;

    // Par rapport au joueur
    /**
     * @brief Fais les calculs de la gravité a appliquer au joueur
     */
    void gravite();

    /**
     * @brief Permet de repositionner le joueur sur la surface d'une planète
     * @param p : Pointeur vers la planete avec laquelle on fait les calculs
     */
    void calculateIntersection(const Planete * p);

    /**
     * @brief Met a jour la situation du joueur
     */
    void updateSituation();

    void ImpuJetPack(int mousX, int mousY);

    /**
     * @brief Appelé chaque frame pour mettre a jour les position et la situation du joueur et de la planète
     * @param surPlanete : Booleen qui est à vrai si le joueur est sur une planète
     * @param finDuJeu  : Booleen qui est a vrai si le jeu est fini
     * @param deltatime : Le temps écoulé depuis la dernière mise à jour
     */
    void update(bool &finDuJeu, float deltatim);

    // asseceurs
    /**
     * @return entier, le nombre de planetes
     */
    int getNbPlanetes() const;

    /**
     * @return Une référence sur le joueur
     */
    Joueur &getJoueur();

    /**
     * @param indice l'indice de la planete à recupérée
     * @return Une référence sur la planète
     */
    const Planete &getPlanete(int indice) const;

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