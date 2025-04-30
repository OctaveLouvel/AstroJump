#include "bouton.h"

// Constructor implementation
Bouton::Bouton(float posX, float posY, float width, float height, string text)
    : posX(posX), posY(posY), width(width), height(height), text(text), 
      clicked(false), hovered(false), textTexture(nullptr)
{
    normalColor = {100, 100, 100, 255};
    hoverColor = {150, 150, 150, 255};
    clickColor = {200, 100, 100, 255};
    textColor = {255, 255, 255, 255};
}

// Destructor implementation
Bouton::~Bouton() {
    if (textTexture) {
        SDL_DestroyTexture(textTexture);
        textTexture = nullptr;
    }
}

// Methods implementation
void Bouton::setClicked(bool state) {
    clicked = state;
}

bool Bouton::isClicked() const {
    return clicked;
}

void Bouton::setHovered(bool state) {
    hovered = state;
}

bool Bouton::isHovered() const {
    return hovered;
}

bool Bouton::containsPoint(int x, int y) const {
    return (x >= posX && x <= posX + width &&
            y >= posY && y <= posY + height);
}

void Bouton::createTextTexture(SDL_Renderer* renderer, TTF_Font* font) {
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

void Bouton::render(SDL_Renderer* renderer) {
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