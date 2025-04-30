#ifndef BOUTON_H
#define BOUTON_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
using namespace std;

/**
 * @class Bouton
 * @brief Classe représentant un bouton interactif pour l'interface graphique
 */
class Bouton {
private:
    float posX, posY;
    float width, height;
    string text;
    bool clicked;
    bool hovered;
    
    // Colors for different states
    SDL_Color normalColor;
    SDL_Color hoverColor;
    SDL_Color clickColor;
    SDL_Color textColor;
    
    // Text texture
    SDL_Texture* textTexture;
    SDL_Rect textRect;

public:
    /**
     * @brief Constructeur du bouton
     * @param posX Position X du bouton
     * @param posY Position Y du bouton
     * @param width Largeur du bouton
     * @param height Hauteur du bouton
     * @param text Texte à afficher sur le bouton
     */
    Bouton(float posX, float posY, float width, float height, string text);

    /**
     * @brief Destructeur du bouton
     */
    ~Bouton();
    
    /**
     * @brief Définit l'état cliqué du bouton
     * @param state État à définir (true = cliqué, false = non cliqué)
     */
    void setClicked(bool state);
    
    /**
     * @brief Vérifie si le bouton est cliqué
     * @return true si le bouton est cliqué, false sinon
     */
    bool isClicked() const;
    
    /**
     * @brief Définit l'état survolé du bouton
     * @param state État à définir (true = survolé, false = non survolé)
     */
    void setHovered(bool state);
    
    /**
     * @brief Vérifie si le bouton est survolé
     * @return true si le bouton est survolé, false sinon
     */
    bool isHovered() const;
    
    /**
     * @brief Retourne la position X du bouton
     * @return Position X
     */
    float getPosX() const;
    
    /**
     * @brief Retourne la position Y du bouton
     * @return Position Y
     */
    float getPosY() const;
    
    /**
     * @brief Retourne la largeur du bouton
     * @return Largeur
     */
    float getWidth() const;
    
    /**
     * @brief Retourne la hauteur du bouton
     * @return Hauteur
     */
    float getHeight() const;
    
    /**
     * @brief Vérifie si un point se trouve à l'intérieur du bouton
     * @param x Coordonnée X du point
     * @param y Coordonnée Y du point
     * @return true si le point est dans le bouton, false sinon
     */
    bool containsPoint(int x, int y) const;
    
    /**
     * @brief Définit la couleur normale du bouton
     * @param color Couleur à utiliser
     */
    void setNormalColor(SDL_Color color);
    
    /**
     * @brief Définit la couleur au survol du bouton
     * @param color Couleur à utiliser
     */
    void setHoverColor(SDL_Color color);
    
    /**
     * @brief Définit la couleur au clic du bouton
     * @param color Couleur à utiliser
     */
    void setClickColor(SDL_Color color);
    
    /**
     * @brief Définit la couleur du texte du bouton
     * @param color Couleur à utiliser
     */
    void setTextColor(SDL_Color color);
    
    /**
     * @brief Crée la texture pour le texte du bouton
     * @param renderer Renderer SDL utilisé pour créer la texture
     * @param font Police à utiliser pour le texte
     */
    void createTextTexture(SDL_Renderer *renderer, TTF_Font *font);
    
    /**
     * @brief Dessine le bouton
     * @param renderer Renderer SDL utilisé pour l'affichage
     */
    void render(SDL_Renderer *renderer);
};

#endif