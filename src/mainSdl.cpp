#include <SDL.h>
#include <iostream>
using namespace std;
#include "affichageSDL.h"

int main(int argc, char* argv[])
{
    AffichageSDL affichageSdl(1920, 1080);
    affichageSdl.boucleNiveau();

    return 0;
}