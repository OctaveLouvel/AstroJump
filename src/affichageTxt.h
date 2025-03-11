#include "jeu.h"
#include <iostream>
using namespace std;


class AffichageTxt{
    private:
    Jeu jeu;

    public:
    AffichageTxt();

    char* tabXYasChar(unsigned int x, unsigned int y);

    void afficherTxt();

    void getEvent();

    void boucleTxt();
};