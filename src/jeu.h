#ifndef JEU_H
#define JEU_H
#include <string>
using namespace std;

class Jeu{
private:
    
public:
    Jeu(/* args */);
    ~Jeu();
    void lancerNiveau();
    void chargerNiveau(int numNiveau);


    //Par rapport au joueur
    void impulsion(float orientation, float intensite);

};

#endif