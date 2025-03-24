#include "affichageSDL.h"

AffichageSDL::AffichageSDL(unsigned int hauteur, unsigned int largeur) : jeu(hauteur, largeur)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        cout << "Erreur lors de l'initialisation de la SDL : " << SDL_GetError() << endl;
        SDL_Quit();
    }
	
    // Pour le texte et 
	// if (TTF_Init() != 0)
    // {
    //     cout << "Erreur lors de l'initialisation de la SDL_ttf : " <<
    //     TTF_GetError() << endl;
    //     SDL_Quit();
    // }

    // int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    // if( !( IMG_Init( imgFlags ) & imgFlags ) )
    // {
	// 	cout << "SDL8m8image could not initialize ! SDL_m_image Error : " <<
    //     IMG_GetError() << endl;
	// 	SDL_Quit();
    // }

    window = SDL_CreateWindow( "AstroJump", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, hauteur, largeur, SDL_WINDOW_SHOWN);

    renderer = SDL_CreateRenderer( window, -1, SDL_RENDERER_ACCELERATED);
}

AffichageSDL::~AffichageSDL()
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
}