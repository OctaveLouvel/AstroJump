#ifndef AFFICHAGESDL_H
#define AFFICHAGESDL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <time.h>
#include "jeu.h"

class AffichageSDL
{
private:
    Jeu jeu;
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    SDL_Texture* text;
    chrono::time_point<chrono::steady_clock> debutImpu;
    float tempImpu;
    SDL_Texture* texPlanetes;
    SDL_Rect recPlaneteNormale;
    SDL_Rect recPlaneteFin;
    SDL_Rect recPlaneteEtoile;
    SDL_Rect recAttraction;
    SDL_Texture* texJoueur;
    SDL_Rect recJoueur;

public:

    /**
     * @brief Constructeur de la classe AffichageSDL
     *
     * @param hauteur : hauteur de la fenêtre
     * @param largeur : largeur de la fenêtre
     */
    AffichageSDL(unsigned int hauteur, unsigned int largeur);

    /**
     * @brief Destructeur de la classe AffichageSDL
     */
    ~AffichageSDL();

    SDL_Texture* LoadTexture(const char* file, SDL_Renderer* ren);
    void loadSprites();

    void boucle();
    void draw(const bool demander);
    void getEvent(bool& demander,bool& cancel);
    void drawDebugPanel(const bool demander,const float angle,const float angleMouse,const float anglePlanete);
    void drawCircle(float rayon, const float posX, const float posY, bool plein);
};



#endif