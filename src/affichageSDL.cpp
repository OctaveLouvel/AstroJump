#include "affichageSDL.h"
#include <iostream>

AffichageSDL::AffichageSDL(unsigned int hauteur, unsigned int largeur) : jeu(hauteur, largeur)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        cout << "Erreur lors de l'initialisation de SDL : " << SDL_GetError() << endl;
        SDL_Quit();
    }
    //crée une fenetre puis le rendu associé à cette fenetre
    window = SDL_CreateWindow( "AstroJump", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, hauteur, largeur, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer( window, -1, SDL_RENDERER_ACCELERATED);
}

AffichageSDL::~AffichageSDL(){
    //Detruit tout
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    //Ferme sdl
    SDL_Quit();
}


void AffichageSDL::boucle(){
    bool cancel = false;
    bool demander = false;
    SDL_Event event;

    jeu.chargerNiveau(1);
    while(!cancel){
        if(!demander){
            jeu.update(demander, cancel);
        }
        draw();
        int mousX,mousY; 
        double angle;
        //SDL_GetMouseState(&x,&y);
        //cout << "Position souris " << x << '|' << y << endl;
        while(SDL_PollEvent(&event)){
            //Event de cliquer sur la croix de la fenetre
            if(event.type == SDL_QUIT){
                cancel = true;
            }else if(event.type == SDL_KEYDOWN){
                switch (event.key.keysym.scancode){
                case SDL_SCANCODE_ESCAPE:
                    cancel = true;
                    break;
                case SDL_SCANCODE_SPACE:
                    if(demander){
                        SDL_GetMouseState(&mousX,&mousY);

                        int joueurX = int(jeu.getJoueur().getPosition()[0]);
                        int joueurY = int(jeu.getJoueur().getPosition()[1]);
                        angle = atan2(-mousY+joueurY,-mousX+joueurX);
                        jeu.impulsion(angle,7);

                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_RIGHT:
                    if(demander){
                        jeu.impulsion(0,7);
                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_UP:
                    if(demander){
                        jeu.impulsion(90,7);
                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_LEFT:
                    if(demander){
                        jeu.impulsion(180,7);
                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_DOWN:
                    if(demander){
                        jeu.impulsion(270,7);
                        demander = false;
                    }
                    break;
                default:
                    break;
                }
            }
        }
        SDL_Delay(10);
    }
}

void AffichageSDL::draw(){
    SDL_SetRenderDrawColor(renderer, 0,0,0,SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    //Pour le rendu du joueur
    SDL_SetRenderDrawColor(renderer,255,0,0,SDL_ALPHA_OPAQUE);
    int posX = int(jeu.getJoueur().getPosition()[0]);
    int posY = int(jeu.getJoueur().getPosition()[1]);
    SDL_Rect rectangle = {posX-20,posY-20,40,40};
    SDL_RenderFillRect(renderer, &rectangle);

    //Pour le rendu des planetes

    SDL_RenderPresent(renderer);
}