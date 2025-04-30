#ifndef AFFICHAGESDL_H
#define AFFICHAGESDL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <vector>
#include <chrono>
#include <iostream>
#include <array>
#include <math.h>
#include "jeu.h"
#include "bouton.h"

using namespace std;

enum GameState{
	MENU,
	JEU,
	PAUSE
};

/**
 * @class AffichageSDL
 *
 * @brief Classe pour l'affichage du jeu avec SDL
 */

class AffichageSDL {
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
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;

    // Jeu
    Jeu jeu;

    GameState gameState;
    
    // Textures
    SDL_Texture* text;
    SDL_Texture* tuto;
    SDL_Texture* bulleTuto;
    SDL_Texture* texPlanetes;
    SDL_Texture* texJoueur;
    SDL_Texture* texAccessoires;
    
    // Rectangles de sprites
    SDL_Rect recAttraction;
    SDL_Rect recPlaneteFin;
    SDL_Rect recPlaneteEtoile;
    SDL_Rect recPlaneteNormale;
    SDL_Rect recJoueurSol;
    SDL_Rect recJoueurImpu;
    SDL_Rect recJoueur;
    SDL_Rect flecheDirection;
    SDL_Rect flecheJetPack;
    SDL_Rect visuelOxygene;
    SDL_Rect visuelJetPack;
    SDL_Rect visuelJetpackAlume;
    SDL_Rect etoile;
    SDL_Rect etoile2;
    SDL_Rect etoile3;
    SDL_Rect etoile4;
    
    // Audio
    Mix_Music* musiqueFond;
    Mix_Chunk* sonPerdu;
    Mix_Chunk* sonSaut;
    Mix_Chunk* sonFin;
    Mix_Chunk* sonJetpack;
    
    // Impulsion
    float tempImpu;
    /**
     * @brief Temps de début de l'impulsion
     */
    chrono::time_point<chrono::steady_clock> debutImpu;
    
    /**
     * @brief Tableau d'étoiles pour le décor de fond
     * Chaque élément contient [posX, posY, type]
     */
    vector<array<float, 3>> tableauPosEtoiles;
    
    /**
     * @brief Collection de boutons dans l'interface
     */
    vector<Bouton*> buttons;
    
    /**
     * @brief Gère les entrées utilisateur (clavier, souris)
     * @param cancel Booléen de sortie du jeu
     */
    void getEvent(bool& cancel);
    
    /**
     * @brief Dessine les étoiles du décor de fond
     */
    void drawEtoiles();
    
    /**
     * @brief Dessine l'interface utilisateur (HUD)
     */
    void drawHud();
    
    /**
     * @brief Dessine une bulle de texte de tutoriel
     * @param texte Le texte à afficher dans la bulle
     */
    void drawTuto(const string& texte);
    
    /**
     * @brief Affiche différents tutoriels en fonction de la position du joueur
     */
    void NiveauTuto();

#ifdef DEBUG
    /**
     * @brief Dessine un cercle à la position spécifiée
     * @param rayon Rayon du cercle
     * @param posX Position X du centre
     * @param posY Position Y du centre
     * @param plein Si true, le cercle est rempli
     */
    void drawCircle(float rayon, const float posX, const float posY, bool plein);
    
    /**
     * @brief Affiche les informations de débogage
     * @param angle Angle entre la souris et la planète
     * @param angleMouse Angle de la souris par rapport au joueur
     * @param anglePlanete Angle de la planète par rapport au joueur
     */
    void drawDebugPanel(const float angle, const float angleMouse, const float anglePlanete);
#endif

public:
    /**
     * @brief Constructeur
     * @param hauteur Hauteur de la fenêtre
     * @param largeur Largeur de la fenêtre
     */
    AffichageSDL(unsigned int hauteur, unsigned int largeur);
    
    /**
     * @brief Destructeur
     * Libère toutes les ressources (textures, sons, etc.)
     */
    ~AffichageSDL();
    
    /**
     * @brief Boucle principale d'un niveau
     * Gère les entrées utilisateur, la mise à jour du jeu et l'affichage
     */
    void boucleNiveau();
    
    /**
     * @brief Charge les sprites du jeu
     */
    void loadSprites();
    
    /**
     * @brief Charge les fichiers audio
     */
    void loadAudio();
    
    /**
     * @brief Charge une texture à partir d'un fichier
     * @param file Chemin du fichier
     * @param ren Renderer SDL
     * @return La texture chargée ou nullptr en cas d'erreur
     */
    SDL_Texture* LoadTexture(const char* file, SDL_Renderer* ren);
    
    /**
     * @brief Dessine tous les éléments du jeu
     */
    void draw();
    
    /**
     * @brief Ajoute un bouton à l'interface
     * @param x Position X du bouton
     * @param y Position Y du bouton
     * @param width Largeur du bouton
     * @param height Hauteur du bouton
     * @param text Texte à afficher sur le bouton
     */
    void addButton(float x, float y, float width, float height, const string& text);
    
    /**
     * @brief Gère les événements des boutons (survol, clic)
     * @param mouseX Position X de la souris
     * @param mouseY Position Y de la souris
     * @param clicked État du clic de souris
     */
    void handleButtonEvents(int mouseX, int mouseY, bool clicked);
    
    /**
     * @brief Affiche tous les boutons de l'interface
     */
    void renderButtons();
};

#endif