#ifndef JEU_H
#define JEU_H
#include <string>
#include <iostream>
#include <vector>
#include <time.h>
using namespace std;

#include "joueur.h"
#include "planete.h"

/**
    * @class Jeu
    *
    * @brief La classe principale et le contôleur
    */
class Jeu{
private:
    int hauteur;
    int largeur;
    Joueur j;
    int nbPlanete;
    vector<Planete> tab_p;
    clock_t timer;
    
public:
    Jeu(int hauteur = 100, int largeur = 100);
    ~Jeu();
    void lancerNiveau();
    void terminerNiveau();
    /**
     * @brief Charge le niveau @param numNiveau
     *  **/
    void chargerNiveau(int numNiveau);
    /**
     * @brief Manipulations relative à une frame de jeu
     *  **/
    void boucleJeu();


    //Par rapport au joueur
    void gravite();
    void impulsion(float orientation, float intensite);

    //asseceurs
    /**
     * @return entier, le nombre de planetes 
     *  **/
    int getNbPlanetes()const;
    /**
     * @return Un pointeur sur le joueur
     *  **/
    Joueur& getJoueur()const;
    /**
     * @param indice l'indice de la planete recupérée
     * @return Le tableau de planete
     *  **/
    Planete& getPlanete(int indice)const;

};

#endif