#include "affichageSDL.h"
#include <iostream>

AffichageSDL::AffichageSDL(unsigned int hauteur, unsigned int largeur): jeu(1920,1080){
    if (SDL_Init(SDL_INIT_VIDEO) < 0){
        cout << "Erreur lors de l'initialisation de SDL : " << SDL_GetError() << endl;
        SDL_Quit();
    }

    if (TTF_Init() != 0){
        cout << "Erreur lors de l'initialisation de la SDL_ttf : " << TTF_GetError() << endl;
        SDL_Quit();
    }   

    font = TTF_OpenFont("../data/ARIAL.TTF", 72);
	if (!font) {
		cout << "Error loading font: " << TTF_GetError() << endl;
        SDL_Quit();
	}

    //crée une fenetre puis le rendu associé à cette fenetre
    
    window = SDL_CreateWindow("AstroJump", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, hauteur, largeur, SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN);
    renderer = SDL_CreateRenderer( window, -1, SDL_RENDERER_ACCELERATED);
}

AffichageSDL::~AffichageSDL(){
    //Detruit tout
    TTF_CloseFont(font);
	SDL_DestroyTexture(text);
	text = NULL;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    //Ferme sdl
    TTF_Quit();
    SDL_Quit();
}


void AffichageSDL::boucle(){
    float fps = 60;
    float tick = 240;
    Uint64 fpscounter = 0, tickcounter = 0;
    float deltatimeFps = 1/fps, deltatimeTick = 1/tick;

    bool cancel = false;
    bool demander = false;
    tempImpu = 0;
   
    jeu.setNumNiveau(1);


    while(!cancel){
        getEvent(demander, cancel);
        if(deltatimeFps>= 1/fps){
            fpscounter = SDL_GetPerformanceCounter();
            draw(demander);
        }
        if(deltatimeTick>= 1/tick){
            tickcounter = SDL_GetPerformanceCounter();
            jeu.update(demander, cancel, deltatimeTick);
        }
        deltatimeFps = (SDL_GetPerformanceCounter() - fpscounter)/ (float)SDL_GetPerformanceFrequency();
        deltatimeTick = (SDL_GetPerformanceCounter() - tickcounter)/ (float)SDL_GetPerformanceFrequency();
        //SDL_Delay(10);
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
                        if(tempImpu == 0){
                            debutImpu = chrono::steady_clock::now();
                            tempImpu = 1;
                        }
                    }
                    break;

                case SDL_MOUSEBUTTONUP:
                    if(demander){
                        if(tempImpu !=0){
                            tempImpu = chrono::duration<float>(chrono::steady_clock::now() - debutImpu).count();
                        }
                        float fImpu = tempImpu;
                        if(fImpu>1){
                            fImpu = 1;
                        }
                        SDL_GetMouseState(&mousX,&mousY);
        
                        // int joueurX = int(jeu.getJoueur().getPosition()[0]);
                        // int joueurY = int(jeu.getJoueur().getPosition()[1]);
                        int joueurX = int(jeu.getLargeur()/2);
                        int joueurY = int(jeu.getHauteur()/2);
                        angle = atan2(joueurY-mousY,joueurX-mousX);
                        jeu.impulsion(angle,fImpu);
                        tempImpu = 0;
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
                    tempImpu = 0;
                    break;
                case SDL_SCANCODE_N:
                    jeu.setNumNiveau(jeu.getNumNiveau()+1);
                    demander = false;
                    tempImpu = 0;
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
    int w;
    int h;
    SDL_GetWindowSize(window, &w, &h);

    float posX, posY;
    posX = jeu.getJoueur().getPosition()[0]/jeu.getLargeur() * w;
    posY = jeu.getJoueur().getPosition()[1]/jeu.getHauteur() * h;

    float rJ = jeu.getJoueur().getRayon() /jeu.getHauteur() *h;
    if((float(w)/jeu.getLargeur())<(float(h)/jeu.getHauteur())){
        rJ = jeu.getJoueur().getRayon() /jeu.getLargeur() *w;
    }
    
    //Pour le rendu du joueur
    SDL_SetRenderDrawColor(renderer,255,255,255,SDL_ALPHA_OPAQUE);
    //drawCircle(rJ,posX, posY, false);
    drawCircle(rJ,jeu.getLargeur()/2, jeu.getHauteur()/2, false);

    SDL_SetRenderDrawColor(renderer,255, 0, 255,SDL_ALPHA_OPAQUE);
    //SDL_RenderDrawLine(renderer, posX, posY, posX + jeu.getJoueur().getAcceleration()[0], posY + jeu.getJoueur().getAcceleration()[1]);
    SDL_RenderDrawLine(renderer, jeu.getLargeur()/2, jeu.getHauteur()/2, jeu.getLargeur()/2 + jeu.getJoueur().getAcceleration()[0], jeu.getHauteur()/2 + jeu.getJoueur().getAcceleration()[1]);

    SDL_SetRenderDrawColor(renderer,255, 255, 0,SDL_ALPHA_OPAQUE);
    //SDL_RenderDrawLine(renderer, posX, posY, posX + jeu.getJoueur().getVitesse()[0], posY + jeu.getJoueur().getVitesse()[1]);
    SDL_RenderDrawLine(renderer, jeu.getLargeur()/2, jeu.getHauteur()/2, jeu.getLargeur()/2 + jeu.getJoueur().getVitesse()[0], jeu.getHauteur()/2 + jeu.getJoueur().getVitesse()[1]);

    //Pour le rendu des planetes

    float decalX = jeu.getLargeur()/2 - posX;
    float decalY = jeu.getHauteur()/2 - posY;

    for(int i = 0; i<jeu.getNbPlanetes();i++){
        float posPX = (jeu.getPlanete(i).getPosition()[0]/jeu.getLargeur() * w ) + decalX;
        float posPY = (jeu.getPlanete(i).getPosition()[1]/jeu.getHauteur() * h ) + decalY;
        float rP = jeu.getPlanete(i).getRayon() /jeu.getHauteur() *h;
        float rAP = jeu.getPlanete(i).getRayonAttraction() / jeu.getHauteur() *h;
        if((float(w)/jeu.getLargeur())<(float(h)/jeu.getHauteur())){
            rP = jeu.getPlanete(i).getRayon() /jeu.getLargeur() *w;
            rAP = jeu.getPlanete(i).getRayonAttraction() / jeu.getLargeur() *w;
        }
       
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
        
        drawCircle(rP,posPX,posPY, false);

        SDL_SetRenderDrawColor(renderer,23, 104, 172,SDL_ALPHA_OPAQUE);
        drawCircle(rAP,posPX,posPY, false);

        drawCircle(jeu.getPlanete(i).getRayonAttraction(),jeu.getPlanete(i).getPosition()[0]+decalX,jeu.getPlanete(i).getPosition()[1]+decalY, false);
    }

    //Pour le rendu des planetes dynamiques
    for(int i = 0; i<jeu.getNbPlanetesDynamique();i++){

        //Differente couleur selon le type
        switch (jeu.getPlaneteDynamique(i).getType())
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
        
        drawCircle(jeu.getPlaneteDynamique(i).getRayon(),jeu.getPlaneteDynamique(i).getPosition()[0]+decalX,jeu.getPlaneteDynamique(i).getPosition()[1] + decalY, false);

        SDL_SetRenderDrawColor(renderer,23, 104, 172,SDL_ALPHA_OPAQUE);
        drawCircle(jeu.getPlaneteDynamique(i).getRayonAttraction(),jeu.getPlaneteDynamique(i).getPosition()[0]+decalX,jeu.getPlaneteDynamique(i).getPosition()[1]+decalY, false);
    }

    //Oxygene
    float tBarreX = 500;
    float tBarreY = 20;
    float poseOxyX = (jeu.getLargeur()-500)/2;
    float poseOxyY = jeu.getHauteur()-tBarreY*2;
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_FRect oxygen = {poseOxyX-3, poseOxyY-3,tBarreX+2,tBarreY+6};
    SDL_RenderFillRectF(renderer, &oxygen);
    SDL_SetRenderDrawColor(renderer, 23, 104, 200, SDL_ALPHA_OPAQUE);
    float niOxy = jeu.getJoueur().getOxygene().getTempsRestant().count();
    float lerp = niOxy * tBarreX / (jeu.getJoueur().getOxygene().getTempsTotal().count());
    oxygen = {poseOxyX, poseOxyY,lerp,tBarreY};
    SDL_RenderFillRectF(renderer, &oxygen);

    //Voir ou on va
    if(demander){
        float tempsImpu = 0;
        int mousX, mousY, opacite;
        SDL_GetMouseState(&mousX,&mousY);
        posX = jeu.getLargeur()/2;
        posY = jeu.getHauteur()/2;
        float norme = sqrt((mousX-posX)*(mousX-posX) + (mousY-posY)*(mousY-posY));

        //Probleme là c'est bizzare
        if((tempImpu != 0)){
            tempsImpu = 10*chrono::duration<float>(chrono::steady_clock::now() - debutImpu).count();
            if(tempsImpu > 10){
                tempsImpu = 10;
            }
            opacite = 1;
        }else{
            opacite = 3;
            tempsImpu = 10;
        }
        
        SDL_SetRenderDrawColor(renderer,0, (int)(255/opacite), (int)(255/opacite),SDL_ALPHA_OPAQUE);
        
        // float X = 10*tempsImpu*(mousX- posX)/norme +jeu.getLargeur()/2;//+ posX + decalX;
        // float Y = 10*tempsImpu*(mousY- posY)/norme +jeu.getHauteur()/2;//+ posY + decalY;
        // SDL_RenderDrawLine(renderer, jeu.getLargeur()/2, jeu.getHauteur()/2, X, Y);

        float X = 10*tempsImpu*(mousX-posX)/norme + posX;
        float Y = 10*tempsImpu*(mousY-posY)/norme + posY;
        SDL_RenderDrawLine(renderer, posX, posY, X, Y);

        
    }

    //Debug panel
    #ifdef DEBUG
    SDL_Color color = {255,255,255};
    
    SDL_Rect dest;
    Joueur* j = &jeu.getJoueur();
    string accelerationText =
        "Position: " + to_string(int(j->getPosition()[0])) + " | " + to_string(int(j->getPosition()[1])) +
        "\nVitesse: " + to_string(int(j->getVitesse()[0])) + " | " + to_string(int(j->getVitesse()[1])) +
        "\nAcceleration: " + to_string(int(j->getAcceleration()[0])) + " | " + to_string(int(j->getAcceleration()[1]));
        ;

    string planeteDynText;
    for(int i=0; i<jeu.getNbPlanetesDynamique(); i++){
        planeteDynText =
        "\nPosition Planete dynamique: " + to_string(jeu.getPlaneteDynamique(0).getPosition()[0])+ " | " + to_string(jeu.getPlaneteDynamique(0).getPosition()[1]) +
        "\nPosition depart: " + to_string(jeu.getPlaneteDynamique(0).getPositionDepart()[0]) + " | " + to_string(jeu.getPlaneteDynamique(0).getPositionDepart()[1]) +
        "\nPosition arrive: " + to_string(jeu.getPlaneteDynamique(0).getPositionArrivee()[0]) + " | " + to_string(jeu.getPlaneteDynamique(0).getPositionArrivee()[1]) +
        "\nt: " + to_string(jeu.getPlaneteDynamique(0).getTemps())+
        "\n"
        ;
    }
        
        
    j = nullptr;
    SDL_Surface* surface = TTF_RenderText_Solid_Wrapped(font, (accelerationText + planeteDynText).c_str() ,color,0);
    if (surface != nullptr) {
        dest.x = 0;
        dest.y = 0;
        dest.w = surface->w / 4;
        dest.h = surface->h / 4;

        if (text == nullptr) {
            SDL_DestroyTexture(text); // Destroy the previous texture to prevent memory leaks
        }
        text = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface); // Free the surface to prevent memory leaks
        SDL_RenderCopy(renderer, text, NULL, &dest);
    }
    #endif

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