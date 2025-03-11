#include "jeu.h"
#include <iostream>
using namespace std;


class AffichageTxt{
    private:
    Jeu jeu;
    
    public:

    void AfficherTxt(const Jeu & jeu);

    void GetEvent(const Jeu & jeu);
};