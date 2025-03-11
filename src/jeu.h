#ifndef JEU_H
#define JEU_H
#include <string>
#include <iostream>
#include <vector>
#include <time.h>
#include "joueur.h"
#include "planete.h"
using namespace std;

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
    void chargerNiveau(int numNiveau);


    //Par rapport au joueur
    void gravite();
    void impulsion(float orientation, float intensite);

};

#endif