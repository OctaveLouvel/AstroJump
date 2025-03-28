#ifndef AFFICHAGESDL_H
#define AFFICHAGESDL_H

#include <SDL2/SDL.h>
#include <time.h>
#include "jeu.h"

class AffichageSDL
{
private:
    Jeu jeu;
    SDL_Window* window;
    SDL_Renderer* renderer;
    clock_t tImpu;
public:
    AffichageSDL(unsigned int hauteur, unsigned int largeur);
    ~AffichageSDL();

    void boucle();
    void draw(const bool demander);
    void getEvent(bool& demander,bool& cancel);
    void drawCircle(float rayon, const float posX, const float posY, bool plein);
};



#endif