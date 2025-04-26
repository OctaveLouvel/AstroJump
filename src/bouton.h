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

// Constructor implementation
inline Bouton::Bouton(float posX, float posY, float width, float height, string text)
    : posX(posX), posY(posY), width(width), height(height), text(text), 
      clicked(false), hovered(false), textTexture(nullptr)
{
    normalColor = {100, 100, 100, 255};
    hoverColor = {150, 150, 150, 255};
    clickColor = {200, 100, 100, 255};
    textColor = {255, 255, 255, 255};
}

// Destructor implementation
inline Bouton::~Bouton() {
    if (textTexture) {
        SDL_DestroyTexture(textTexture);
        textTexture = nullptr;
    }
}

// Methods implementation
inline void Bouton::setClicked(bool state) {
    clicked = state;
}

inline bool Bouton::isClicked() const {
    return clicked;
}

inline void Bouton::setHovered(bool state) {
    hovered = state;
}

inline bool Bouton::isHovered() const {
    return hovered;
}

inline bool Bouton::containsPoint(int x, int y) const {
    return (x >= posX && x <= posX + width &&
            y >= posY && y <= posY + height);
}

inline void Bouton::createTextTexture(SDL_Renderer* renderer, TTF_Font* font) {
    if (textTexture) {
        SDL_DestroyTexture(textTexture);
        textTexture = nullptr;
    }
    
    if (text.empty() || !font) return;
    
    SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), textColor);
    if (surface) {
        textTexture = SDL_CreateTextureFromSurface(renderer, surface);
        textRect.w = surface->w;
        textRect.h = surface->h;
        textRect.x = posX + (width - textRect.w) / 2;
        textRect.y = posY + (height - textRect.h) / 2;
        SDL_FreeSurface(surface);
    }
}

inline void Bouton::render(SDL_Renderer* renderer) {
    // Draw button background
    SDL_Color currentColor = normalColor;
    if (clicked) {
        currentColor = clickColor;
    } else if (hovered) {
        currentColor = hoverColor;
    }
    
    SDL_SetRenderDrawColor(renderer, currentColor.r, currentColor.g, currentColor.b, currentColor.a);
    SDL_Rect buttonRect = {(int)posX, (int)posY, (int)width, (int)height};
    SDL_RenderFillRect(renderer, &buttonRect);
    
    // Draw button border
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &buttonRect);
    
    // Draw text if available
    if (textTexture) {
        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
    }
}

#endif