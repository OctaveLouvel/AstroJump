#include <iostream>
using namespace std;
#include "affichageSDL.h"

int main()
{
    AffichageSDL affichageSdl(1920, 1080);
    affichageSdl.boucleNiveau();

    return 0;
}