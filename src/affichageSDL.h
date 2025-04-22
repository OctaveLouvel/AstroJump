#ifndef AFFICHAGESDL_H
#define AFFICHAGESDL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <time.h>
#include <array>
#include "jeu.h"

/**
 * @class AffichageSDL
 *
 * @brief Classe pour l'affichage du jeu avec SDL
 */
class AffichageSDL
{
private:
    /**
     * @param jeu : instance de la classe Jeu
     * @param window : fenêtre SDL
     * @param renderer : rendu SDL
     * @param font : police de caractères
     * @param text : texture du texte
     * @param debutImpu : temps de début de l'impulsion
     * @param tempImpu : temps d'impulsion
     * @param texPlanete : texture de la planète
     * @param texPlaneteEtoile : texture de la planète étoile
     * @param texPlaneteFin : texture de la planète fin
     * @param texJoueur : texture du joueur
     * @param texAtrPanete : texture de l'attraction de la planète
     */
    Jeu jeu;
    SDL_Window *window;
    SDL_Renderer *renderer;
    TTF_Font *font;
    SDL_Texture *text;
    SDL_Texture *tuto;
    chrono::time_point<chrono::steady_clock> debutImpu;
    float tempImpu;
    vector<array<float, 3>> tableauPosEtoiles;

    SDL_Texture *texPlanetes;
    SDL_Rect recPlaneteNormale;
    SDL_Rect recPlaneteFin;
    SDL_Rect recPlaneteEtoile;
    SDL_Rect recAttraction;
    SDL_Rect recAttractionAnim;
    SDL_Texture *texJoueur;
    SDL_Rect recJoueur;
    SDL_Rect recJoueurImpu;
    SDL_Rect recJoueurSol;
    SDL_Texture *texAccessoires;
    SDL_Texture *bulleTuto;
    SDL_Rect flecheDirection;
    SDL_Rect flecheJetPack;
    SDL_Rect visuelOxygene;
    SDL_Rect visuelJetPack;
    SDL_Rect visuelJetpackAlume;
    SDL_Rect etoile;
    SDL_Rect etoile2;
    SDL_Rect etoile3;
    SDL_Rect etoile4;

    Mix_Music *musiqueFond;
    Mix_Chunk *sonPerdu;
    Mix_Chunk *sonSaut;
    Mix_Chunk *sonFin;
    Mix_Chunk *sonJetpack;

    vector<SDL_Texture *> frames;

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

    // void drawCircle(float rayon, const float posX, const float posY, bool plein);

    /**
     * @brief Charge les textures des sprites
     *
     * @param file : chemin du fichier image
     * @param ren : rendu SDL
     * @return : texture SDL
     */
    SDL_Texture *LoadTexture(const char *file, SDL_Renderer *ren);

    /**
     * @brief Charge les audios du jeu
     */
    void loadAudio();

    /**
     * @brief Charge les sprites
     */
    void loadSprites();

    /**
     * @brief Boucle principale de l'affichage d'un niveau
     */
    void boucleNiveau();

    /**
     * @brief Dessine le jeu
     */
    void draw();

    /**
     * @brief Dessine les étoiles de fond 
     */
    void drawEtoiles();

    /**
     * @brief Dessine le niveau d'oxygene et le jetpack s'il est actif
     */
    void drawHud();

    /**
     * @brief Récupère les actions clavier de l'utilisateur
     *
     * @param cancel Booléen qui permet de savoir si le joueur veut quitter le jeu
     */
    void getEvent(bool &cancel);

    /**
     * @brief Dessine le panneau de débogage
     *
     * @param angle Angle de la flèche de pré-direction
     * @param angleMouse Angle de la souris
     * @param anglePlanete Angle de la planète
     */
    void drawDebugPanel(const float angle, const float angleSouris, const float anglePlanete);

    /**
     * @brief Affiche du texte pour le tuto
     */
    void drawTuto(const string &texte);

    /**
     * @brief Affiche le tuto pour jouer dans le niveau tuto
     */
    void NiveauTuto();
    
    /**
     * @brief Dessine un cercle
     *
     * @param rayon Rayon du cercle
     * @param posX Position X du cercle
     * @param posY Position Y du cercle
     * @param plein Booléen qui indique si le cercle est plein ou non
     */
    #ifdef DEBUG
    void drawCircle(float rayon, const float posX, const float posY, bool plein);
    #endif
};

#endif