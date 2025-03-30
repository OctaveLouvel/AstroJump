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
    window = SDL_CreateWindow( "AstroJump", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, hauteur, largeur, SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN);
    renderer = SDL_CreateRenderer( window, -1, SDL_RENDERER_ACCELERATED);

    tImpu = 0;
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
   
    jeu.setNumNiveau(1);

    while(!cancel){
        jeu.update(demander, cancel);
        draw(demander);
        getEvent(demander, cancel);
        SDL_Delay(10); 
    }
}

void AffichageSDL::getEvent(bool& demander,bool& cancel){
    SDL_Event event;
    int mousX,mousY;
    double angle;
    //SDL_GetMouseState(&x,&y);
    //cout << "Position souris " << x << '|' << y << endl;
    while(SDL_PollEvent(&event)){
        //Event de cliquer sur la croix de la fenetre
        if(event.type == SDL_QUIT){
            cancel = true;
        }else{
            switch (event.type){
                case SDL_MOUSEBUTTONDOWN:
                    if(demander){
                        if(tImpu == 0){
                            tImpu = clock();
                        }
                    }
                    break;

                case SDL_MOUSEBUTTONUP:
                    if(demander){
                        if(tImpu !=0){
                            tImpu = clock() - tImpu;
                        }
                    float fImpu = tImpu/(1000 * 3);
                        if(fImpu>10){
                            fImpu = 10;
                        }
                        SDL_GetMouseState(&mousX,&mousY);
        
                        int joueurX = int(jeu.getJoueur().getPosition()[0]);
                        int joueurY = int(jeu.getJoueur().getPosition()[1]);
                        angle = atan2(joueurY-mousY,joueurX-mousX);
                        jeu.impulsion(angle,fImpu);
                        tImpu = 0;
                        demander = false;
                    }
                
                case SDL_KEYDOWN: 
                switch (event.key.keysym.scancode){
                case SDL_SCANCODE_RIGHT:
                    if(demander){
                        jeu.impulsion(M_PI,7);
                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_UP:
                    if(demander){
                        jeu.impulsion(M_PI_2,7);
                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_LEFT:
                    if(demander){
                        jeu.impulsion(0,7);
                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_DOWN:
                    if(demander){
                        jeu.impulsion(M_PI_2*3,7);
                        demander = false;
                    }
                    break;
                case SDL_SCANCODE_R:
                    jeu.setNumNiveau(jeu.getNumNiveau());
                    demander = false;
                    tImpu = 0;
                    break;
                case SDL_SCANCODE_N:
                    jeu.setNumNiveau(jeu.getNumNiveau()+1);
                    demander = false;
                    tImpu = 0;
                    break;
                case SDL_SCANCODE_ESCAPE:
                    cancel = true;
                    break;
                default:
                    break;

                }
            }
        }
    }
}

void AffichageSDL::draw(const bool demander){
    SDL_SetRenderDrawColor(renderer, 0, 10, 20,SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    float posX, posY;
    posX = jeu.getJoueur().getPosition()[0];
    posY = jeu.getJoueur().getPosition()[1];
    //Pour le rendu du joueur
    SDL_SetRenderDrawColor(renderer,255,255,255,SDL_ALPHA_OPAQUE);
    drawCircle(jeu.getJoueur().getRayon(),posX, posY, false);
    
    SDL_SetRenderDrawColor(renderer,255, 0, 255,SDL_ALPHA_OPAQUE);
    SDL_RenderDrawLine(renderer, posX, posY, posX + jeu.getJoueur().getAcceleration()[0]*100, posY + jeu.getJoueur().getAcceleration()[1]*100);

    SDL_SetRenderDrawColor(renderer,255, 255, 0,SDL_ALPHA_OPAQUE);
    SDL_RenderDrawLine(renderer, posX, posY, posX + jeu.getJoueur().getVitesse()[0]*10, posY + jeu.getJoueur().getVitesse()[1]*10);

    //Pour le rendu des planetes
    for(int i = 0; i<jeu.getNbPlanetes();i++){

        //Differente couleur selon le type
        switch (jeu.getPlanete(i).getType())
        {
        case ETOILE:
            SDL_SetRenderDrawColor(renderer,255, 0, 0,SDL_ALPHA_OPAQUE);
            break;
        case FIN:
            SDL_SetRenderDrawColor(renderer,0, 255, 0,SDL_ALPHA_OPAQUE);
            break;
        default:
            SDL_SetRenderDrawColor(renderer,165, 117, 72,SDL_ALPHA_OPAQUE);
            SDL_SetRenderDrawColor(renderer,255, 0, 255,SDL_ALPHA_OPAQUE);
            break;
        }
        
        drawCircle(jeu.getPlanete(i).getRayon(),jeu.getPlanete(i).getPosition()[0],jeu.getPlanete(i).getPosition()[1], false);

        SDL_SetRenderDrawColor(renderer,23, 104, 172,SDL_ALPHA_OPAQUE);
        drawCircle(jeu.getPlanete(i).getRayonAttraction(),jeu.getPlanete(i).getPosition()[0],jeu.getPlanete(i).getPosition()[1], false);

    //Pour le rendu de l'oxygene
        // SDL_Rect monRectangle;
        // monRectangle.x = 100;
        // monRectangle.y = 20;
        // monRectangle.w = 30;
        // monRectangle.h = 30;
        // SDL_SetRenderDrawColor(renderer, 0, 0, 255, 0);
        // SDL_RenderFillRect(renderer, &monRectangle);

        // rectangle = SDL_CreateRGBSurface(SDL_HWSURFACE, 432, 432, 32, 0, 0, 0, 0); /* Creation d'un rectangle */
        // SDL_FillRect(rectangle, NULL, SDL_MapRGB(rectangle->format, 0, 0, 0));
    }

    //Oxygene 
    float poseOxyX = 20;
    float poseOxyY = 20;
    float tBarreX = 500;
    float tBarreY = 10;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_FRect oxygen = {poseOxyX-3, poseOxyY-3, poseOxyX + tBarreX+2, poseOxyY + tBarreY+6};
    SDL_RenderFillRectF(renderer, &oxygen);
    SDL_SetRenderDrawColor(renderer, 23, 104, 200, SDL_ALPHA_OPAQUE);
    float niOxy = jeu.getJoueur().getOxygene().getTempsRestant().count();
    float lerp = niOxy * tBarreX / (jeu.getJoueur().getOxygene().getTempsTotal().count());
    oxygen = {poseOxyX, poseOxyY, poseOxyX + lerp, poseOxyY + tBarreY};
    SDL_RenderFillRectF(renderer, &oxygen);

    //Voir ou on va
    if(demander){
        float tempsImpu = 0;
        int mousX, mousY, opacite;
        SDL_GetMouseState(&mousX,&mousY);
        float norme = sqrt((mousX-posX)*(mousX-posX) + (mousY-posY)*(mousY-posY));

        //Probleme là c'est bizzare
        if((tImpu != 0)){
            tempsImpu = (clock() - tImpu)/(100 * 3);
            if(tempsImpu > 100){
                tempsImpu = 100;
            }
            opacite = 1;
        }else{
            opacite = 3;
            tempsImpu = 100;
        }
        
        
        float X = tempsImpu*(mousX-posX)/norme + posX;
        float Y = tempsImpu*(mousY-posY)/norme + posY;
        SDL_SetRenderDrawColor(renderer,0, (int)(255/opacite), (int)(255/opacite),SDL_ALPHA_OPAQUE);
        SDL_RenderDrawLine(renderer, posX, posY, X, Y);
    }


    SDL_RenderPresent(renderer);
}

void AffichageSDL::drawCircle(float rayon, const float posX, const float posY, bool plein){
    int32_t diametre = rayon * 2;
    rayon = int(rayon);
    int32_t x = (rayon - 1);
    int32_t y = 0;
    int32_t tx = 1;
    int32_t ty = 1;
    int32_t error = (tx - diametre);

    const int arrSize = ((int(rayon) * 8 * 35 / 49) + 7) & -8;
    SDL_FPoint points[arrSize];
    int drawCount = 0;

    while (x >= y){
        //  Each of the following renders an octant of the circle
        points[drawCount+0] = {posX + x, posY - y};
        points[drawCount+1] = {posX + x, posY + y};
        points[drawCount+2] = {posX - x, posY - y};
        points[drawCount+3] = {posX - x, posY + y};
        points[drawCount+4] = {posX + y, posY - x};
        points[drawCount+5] = {posX + y, posY + x};
        points[drawCount+6] = {posX - y, posY - x};
        points[drawCount+7] = {posX - y, posY + x};      
        drawCount += 8;

        if (error <= 0){
            ++y;
            error += ty;
            ty += 2;
        }
        if (error > 0){
            --x;
            tx += 2;
            error += (tx - diametre);
        }
    }
    vector< SDL_Vertex > verts;
    verts.clear();
    if(plein){
        //Ne marche pas pour l'instant
        // Get the current render draw color
        Uint8 r, g, b, a;
        SDL_GetRenderDrawColor(renderer, &r, &g, &b, &a);
        
        verts.reserve(drawCount);
        for (int i = 0; i < drawCount; i++) {
            verts.push_back({ points[i], SDL_Color{ r, g, b, a }, SDL_FPoint{ 0, 0 } });
        }
        SDL_RenderGeometry(renderer, nullptr, verts.data(), verts.size(), nullptr, 0);
        
    }else{
        SDL_RenderDrawPointsF(renderer,points,drawCount);
    }
}