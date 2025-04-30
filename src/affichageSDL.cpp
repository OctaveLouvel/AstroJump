#include "affichageSDL.h"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

AffichageSDL::AffichageSDL(unsigned int hauteur, unsigned int largeur) : jeu(1920, 1080), text(NULL), tuto(NULL), bulleTuto(NULL), texPlanetes(NULL), texJoueur(NULL), texAccessoires(NULL)
{
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		cout << "Erreur lors de l'initialisation de SDL : " << SDL_GetError() << endl;
		SDL_Quit();
	}

	if (TTF_Init() != 0)
	{
		cout << "Erreur lors de l'initialisation de la SDL_ttf : " << TTF_GetError() << endl;
		SDL_Quit();
	}

	font = TTF_OpenFont("../data/fonts/ARIAL.TTF", 72);
	if (!font)
	{
		cout << "Error loading font: " << TTF_GetError() << endl;
		SDL_Quit();
	}

	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
	{
		cout << "Erreur lors de l'initialisation de SDL_mixer : " << Mix_GetError() << endl;
		SDL_Quit();
	}

	// crée une fenetre puis le rendu associé à cette fenetre

	window = SDL_CreateWindow("AstroJump", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, hauteur, largeur, SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN);
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	// Rempli le tableau d'étoiles
	for (int i = 0; i < 50; i++)
	{
		tableauPosEtoiles.push_back(std::array<float, 3>{static_cast<float>(rand() % hauteur), static_cast<float>(rand() % largeur), static_cast<float>(rand() % 4)});
	}
}

AffichageSDL::~AffichageSDL()
{
	// Clean up buttons
	for (auto& btn : buttons) {
		delete btn;
	}
	buttons.clear();
	
	// Detruit tout
	TTF_CloseFont(font);
	if (text)
	{
		SDL_DestroyTexture(text);
	}
	if (tuto)
	{
		SDL_DestroyTexture(tuto);
	}
	if (bulleTuto)
	{
		SDL_DestroyTexture(bulleTuto);
	}
	if (texJoueur)
		SDL_DestroyTexture(texJoueur);
	if (texPlanetes)
		SDL_DestroyTexture(texPlanetes);
	if (texAccessoires)
		SDL_DestroyTexture(texAccessoires);
	if (musiqueFond)
		Mix_FreeMusic(musiqueFond);
	if (sonPerdu)
		Mix_FreeChunk(sonPerdu);
	if (sonSaut)
		Mix_FreeChunk(sonSaut);
	if (sonFin)
		Mix_FreeChunk(sonFin);
	if (sonJetpack)
		Mix_FreeChunk(sonJetpack);

	Mix_CloseAudio();

	text = NULL;
	tuto = NULL;
	bulleTuto = NULL;
	texPlanetes = NULL;
	texJoueur = NULL;
	texAccessoires = NULL;
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	// Ferme sdl
	TTF_Quit();
	SDL_Quit();
}

SDL_Texture *AffichageSDL::LoadTexture(const char *file, SDL_Renderer *ren)
{
	SDL_Surface *temp = IMG_Load(file);
	if (!temp)
	{
		SDL_Log("Erreur de chargement image: %s", IMG_GetError());
		return nullptr;
	}
	SDL_Texture *tex = SDL_CreateTextureFromSurface(ren, temp);
	SDL_FreeSurface(temp);
	return tex;
}

void AffichageSDL::loadSprites()
{
	// chargement des planètes "normales"
	texPlanetes = LoadTexture("../data/sprites/Planetes.png", renderer);
	if (!texPlanetes)
	{
		cout << "Erreur lors du chargement de la texture de la planete : " << IMG_GetError() << endl;
	}
	recAttraction = {2240, 0, 960, 960};
	// recAttractionAnimm = {2240,0,960,960};
	recPlaneteFin = {(112 + (16 + 96) * 2) * 10, 0, 960, 960};
	recPlaneteEtoile = {1120, 0, 960, 960};
	recPlaneteNormale = {0, 0, 960, 960};
	// chargement du joueur
	texJoueur = LoadTexture("../data/sprites/Astronaute.png", renderer);
	if (!texJoueur)
	{
		cout << "Erreur lors du chargement de la texture de la planete : " << IMG_GetError() << endl;
	}
	recJoueurSol = {0, 0, 23, 40};
	recJoueurImpu = {32, 0, 23, 37};
	recJoueur = {32 * 2, 0, 23, 32};

	texAccessoires = LoadTexture("../data/sprites/Accessoires.png", renderer);
	if (!texAccessoires)
	{

		cout << "Erreur lors du chargement de la texture des accessoires : " << IMG_GetError() << endl;
	}

	flecheDirection = {0, 0, 12, 16};
	flecheJetPack = {0, 16, 12, 16};

	visuelOxygene = {48, 0, 13, 14};
	visuelJetPack = {64, 0, 11, 15};
	visuelJetpackAlume = {64, 16, 11, 15};

	etoile = {16, 0, 15, 15};
	etoile2 = {16, 16, 15, 15};
	etoile3 = {32, 0, 15, 15};
	etoile4 = {32, 16, 15, 15};

	bulleTuto = LoadTexture("../data/sprites/BulleTuto.png", renderer);
	if (!bulleTuto)
	{
		std::cout << "Erreur lors du chargement de la texture de la bulle : " << IMG_GetError() << std::endl;
	}
}

// Button methods implementation
void AffichageSDL::addButton(float x, float y, float width, float height, const string& text) {
    Bouton* btn = new Bouton(x, y, width, height, text);
    btn->createTextTexture(renderer, font);
    buttons.push_back(btn);
}

void AffichageSDL::handleButtonEvents(int mouseX, int mouseY, bool clicked) {
    for (auto& btn : buttons) {
        // Check if mouse is over button
        bool hovered = btn->containsPoint(mouseX, mouseY);
        btn->setHovered(hovered);
        
        // If clicked and hovering over button
        if (clicked && hovered) {
            btn->setClicked(true);
        } else if (!clicked) {
            btn->setClicked(false);
        }
    }
}

void AffichageSDL::renderButtons() {
    for (auto& btn : buttons) {
        btn->render(renderer);
    }
}

void AffichageSDL::loadAudio()
{
	musiqueFond = Mix_LoadMUS("../data/audio/fond.wav");
	if (!musiqueFond)
	{
		cout << "Erreur lors du chargement de la musique de fond : " << Mix_GetError() << endl;
	}
	else
	{
		Mix_VolumeMusic(MIX_MAX_VOLUME / 10);
	}

	sonPerdu = Mix_LoadWAV("../data/audio/sonPerdu.mp3");
	if (!sonPerdu)
	{
		cout << "Erreur lors du chargement du son de mort : " << Mix_GetError() << endl;
	}
	else
	{
		Mix_VolumeChunk(sonPerdu, MIX_MAX_VOLUME / 15);
	}

	sonSaut = Mix_LoadWAV("../data/audio/sonSaut.ogg");
	if (!sonSaut)
	{
		cout << "Erreur lors du chargement du son pour le saut : " << Mix_GetError() << endl;
	}
	else
	{
		Mix_VolumeChunk(sonSaut, MIX_MAX_VOLUME / 10);
	}

	sonFin = Mix_LoadWAV("../data/audio/sonFin.wav");
	if (!sonFin)
	{
		cout << "Erreur lors du chargement du son pour la planète de fin : " << Mix_GetError() << endl;
	}
	else
	{
		Mix_VolumeChunk(sonFin, MIX_MAX_VOLUME / 15);
	}
	sonJetpack = Mix_LoadWAV("../data/audio/jetpack.wav");
	if (!sonJetpack)
	{
		cout << "Erreur lors du chargement du son pour le jetpack : " << Mix_GetError() << endl;
	}
	else
	{
		Mix_VolumeChunk(sonJetpack, MIX_MAX_VOLUME / 10);
	}
}

void AffichageSDL::boucleNiveau()
{
	float fps = 120;
	float tick = 240;
	Uint64 fpscounter = 0, tickcounter = 0;
	float deltatimeFps = 1 / fps, deltatimeTick = 1 / tick;

	bool cancel = false;
	tempImpu = 0;
	gameState = MENU;

	//init des button du menu
	Bouton* buttonMenu = new Bouton(jeu.getLargeur()/2 - 150, 300, 300, 70, "Jouer");
	buttonMenu->createTextTexture(renderer,font);
	buttons.push_back(buttonMenu);

	loadSprites();
	loadAudio();

	if (musiqueFond)
	{
		Mix_PlayMusic(musiqueFond, -1);
	}

	while (!cancel)
	{
		if (jeu.getFinNiveau() && sonFin)
		{
			Mix_PlayChannel(1, sonFin, 0);
		}

		if (jeu.getPerdu() && sonPerdu)
		{
			Mix_PlayChannel(1, sonPerdu, 0);
		}
		getEvent(cancel);

		switch (gameState)
		{
		case MENU:
			break;
			SDL_SetRenderDrawColor(renderer, 0, 10, 20, SDL_ALPHA_OPAQUE);
			SDL_RenderClear(renderer);
			renderButtons();
			SDL_RenderPresent(renderer);
		case JEU:
			if (deltatimeTick >= 1 / tick)
			{
				tickcounter = SDL_GetPerformanceCounter();
				int mousX, mousY;
				SDL_GetMouseState(&mousX, &mousY);
				
				if (jeu.getJoueur().getPosition()[0] > jeu.getLargeur() / 3) 
					mousX = -int(jeu.getLargeur() / 3) + jeu.getJoueur().getPosition()[0] + mousX;
				jeu.getJoueur().JetPack(mousX, mousY); 
				
				jeu.update(cancel, deltatimeTick);
				if (deltatimeFps >= 1 / fps)
				{
					// cout << "Deltatime Fps: " << deltatimeFps << endl;
					fpscounter = SDL_GetPerformanceCounter();
					draw();
				}
				deltatimeFps = (SDL_GetPerformanceCounter() - fpscounter) / (float)SDL_GetPerformanceFrequency();
				deltatimeTick = (SDL_GetPerformanceCounter() - tickcounter) / (float)SDL_GetPerformanceFrequency();
			}
			break;
		case PAUSE:
			break;
		}

		
		
	}
}

void AffichageSDL::getEvent(bool &cancel)
{
	SDL_Event event;
	int mousX, mousY;
	float angleMouse = 0, angle = 0;

	while (SDL_PollEvent(&event))
	{
		// Get mouse position
		SDL_GetMouseState(&mousX, &mousY);
		
		switch (event.type)
		{
		// Event de cliquer sur la croix de la fenetre
		case SDL_QUIT:
			cancel = true;
			break;
		case SDL_MOUSEBUTTONDOWN:
			// Handle button clicks
			handleButtonEvents(mousX, mousY, true);
			
			if (jeu.getJoueur().getSituation() == SUR_PLANETE)
			{
				if (tempImpu == 0)
				{
					debutImpu = chrono::steady_clock::now();
					tempImpu = 1;
				}
			}
			break;
		case SDL_MOUSEBUTTONUP:
			if (jeu.getJoueur().getSituation() == SUR_PLANETE)
			{
				// Handle button releases
				handleButtonEvents(mousX, mousY, false);
				
				if (sonSaut)
				{
					Mix_PlayChannel(1, sonSaut, 0);
				}

				// Si le joueur est sur une planete ou dans l'espace, on prend en compte les actions clavier
				SDL_GetMouseState(&mousX, &mousY);

				int posX = int(jeu.getJoueur().getPosition()[0]);
				int posY = int(jeu.getJoueur().getPosition()[1]);
				float decalX = 0;
				if (posX > jeu.getLargeur() / 3)
				{
					posX = int(jeu.getLargeur() / 3);
					decalX = jeu.getLargeur() / 3 - jeu.getJoueur().getPosition()[0];
				}

				if (tempImpu != 0)
				{
					tempImpu = chrono::duration<float>(chrono::steady_clock::now() - debutImpu).count();
				}
				float fImpu = tempImpu;
				if (fImpu > 1)
				{
					fImpu = 1;
				}

				angleMouse = atan2(mousY - posY, mousX - posX);
				float posPX = jeu.getJoueur().getPlaneteProche()[0]->getPosition()[0] + decalX;
				float posPY = jeu.getJoueur().getPlaneteProche()[0]->getPosition()[1];
				float anglePlanete = atan2(posY - posPY, posX - posPX);
				angle = angleMouse - anglePlanete;
				// Normaliser l'angle
				if (angle > M_PI)
					angle -= 2 * M_PI;
				if (angle < -M_PI)
					angle += 2 * M_PI;

				if (angle >= M_PI * 4 / 9)
				{
					angleMouse = M_PI * 4 / 9 + anglePlanete;
				}
				else if (angle <= -M_PI * 4 / 9)
				{
					angleMouse = -M_PI * 4 / 9 + anglePlanete;
				}

				// Inverser l'angle pour corriger la direction
				angleMouse += M_PI;
				if (angleMouse > M_PI)
					angleMouse -= 2 * M_PI;

				jeu.getJoueur().impulsion(angleMouse, fImpu);
				tempImpu = 0;
			}
			break;
		case SDL_KEYDOWN:
			switch (event.key.keysym.scancode)
			{
			case SDL_SCANCODE_SPACE:
				if (jeu.getJoueur().getSituation() == DANS_ESPACE && jeu.getJoueur().getJetpackActive())
				{
					jeu.getJoueur().setJetpackActif(true);
					if (sonJetpack && !Mix_Playing(2))
					{
						Mix_PlayChannel(2, sonJetpack, -1);
					}
				}else{
					jeu.getJoueur().setJetpackActif(false);
					if(Mix_Playing(2))
						Mix_HaltChannel(2);
				}
				break;
			case SDL_SCANCODE_RIGHT:
				if (jeu.getJoueur().getSituation() == SUR_PLANETE)
				{
					jeu.getJoueur().impulsion(M_PI, 0.5);
				}
				break;
			case SDL_SCANCODE_UP:
				if (jeu.getJoueur().getSituation() == SUR_PLANETE)
				{
					jeu.getJoueur().impulsion(M_PI_2, 0.5);
				}
				break;
			case SDL_SCANCODE_LEFT:
				if (jeu.getJoueur().getSituation() == SUR_PLANETE)
				{
					jeu.getJoueur().impulsion(0, 0.5);
				}
				break;
			case SDL_SCANCODE_DOWN:
				if (jeu.getJoueur().getSituation() == SUR_PLANETE)
				{
					jeu.getJoueur().impulsion(M_PI_2 * 3, 0.5);
				}
				break;
			case SDL_SCANCODE_R:
				jeu.setNumNiveau(jeu.getNumNiveau());
				tempImpu = 0;
				break;
			case SDL_SCANCODE_B:
				jeu.setNumNiveau(jeu.getNumNiveau() - 1);
				tempImpu = 0;
				break;
			case SDL_SCANCODE_N:
				jeu.setNumNiveau(jeu.getNumNiveau() + 1);
				tempImpu = 0;
				break;
			case SDL_SCANCODE_ESCAPE:
				cancel = true;
				break;
			default:
				break;
			}
			break;
		case SDL_KEYUP:
			if (event.key.keysym.scancode == SDL_SCANCODE_SPACE)
			{
				jeu.getJoueur().setJetpackActif(false);
				Mix_HaltChannel(2);
			}
			break;
		}
	}
}

void AffichageSDL::draw()
{
	SDL_SetRenderDrawColor(renderer, 0, 10, 20, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(renderer);
	drawEtoiles();
	float zoom = 1.f;

	// Position relative du joueur
	float posX, posY;
	posX = jeu.getJoueur().getPosition()[0] * zoom;
	posY = jeu.getJoueur().getPosition()[1] * zoom;
	float decalX = 0;
	float decalY = 0;

	// posY = jeu.getHauteur()/2;
	// float decalY = jeu.getHauteur()/2 - jeu.getJoueur().getPosition()[1]*zoom;

	// La caméra suit le joueur
	if (posX > jeu.getLargeur() / 3)
	{
		posX = jeu.getLargeur() / 3;
		decalX = jeu.getLargeur() / 3 - jeu.getJoueur().getPosition()[0] * zoom;
	}

	SDL_Texture *currentTex = nullptr;

	// Pour le rendu des planetes
	for (int i = 0; i < jeu.getNbPlanetes(); i++)
	{
		// Pour redimensionner les planetes selon la taille de la fenetre
		float posPX = (jeu.getPlanete(i).getPosition()[0] * zoom) + decalX;
		float posPY = (jeu.getPlanete(i).getPosition()[1] * zoom) + decalY;
		float rP = jeu.getPlanete(i).getRayon() * zoom;
		float rAP = jeu.getPlanete(i).getRayonAttraction() * zoom;

		currentTex = texPlanetes;
		// Le rection de séléction dans tout les sprites
		SDL_Rect *selection = nullptr;

		if (currentTex)
		{
			SDL_Rect dst = {int(posPX - rAP), int(posPY - rAP), int(rAP * 2), int(rAP * 2)};
			SDL_RenderCopy(renderer, currentTex, &recAttraction, &dst);
		}

		// Affichage avec texture
		switch (jeu.getPlanete(i).getType())
		{
		case ETOILE:
			selection = &recPlaneteEtoile;
			break;
		case FIN:
			selection = &recPlaneteFin;
			break;
		default:
			selection = &recPlaneteNormale;
			break;
		}
		if (currentTex)
		{
			SDL_Rect dst = {int(posPX - rP), int(posPY - rP), int(rP * 2), int(rP * 2)};
			SDL_RenderCopy(renderer, currentTex, selection, &dst);
		}
	}

	// Affichage avec SDL sans texture
	//  switch (jeu.getPlanete(i).getType())
	//  {
	//  	case ETOILE:
	//  	SDL_SetRenderDrawColor(renderer,255, 0, 0,SDL_ALPHA_OPAQUE);
	//  	break;
	//  	case FIN:
	//  	SDL_SetRenderDrawColor(renderer,0, 255, 0,SDL_ALPHA_OPAQUE);
	//  	break;
	//  	default:
	//  	SDL_SetRenderDrawColor(renderer,165, 117, 72,SDL_ALPHA_OPAQUE);
	//  	SDL_SetRenderDrawColor(renderer,255, 0, 255,SDL_ALPHA_OPAQUE);
	//  	break;
	//  }

	// 	drawCircle(rP,posPX,posPY, false);
	// 	SDL_SetRenderDrawColor(renderer,23, 104, 172,SDL_ALPHA_OPAQUE);
	// 	drawCircle(rAP,posPX,posPY, false);
	// 	drawCircle(jeu.getPlanete(i).getRayonAttraction(),jeu.getPlanete(i).getPosition()[0]+decalX,jeu.getPlanete(i).getPosition()[1]+decalY, false);

	SDL_Rect situationJoueur = recJoueurSol;
	float rJ = jeu.getJoueur().getRayon() * zoom;
	currentTex = texJoueur;
	// Voir ou on va
	float anglePlanete = 0;
	float angleMouse = 0;
	float angle = 0;
	if ((jeu.getJoueur().getSituation() == SUR_PLANETE) || ((jeu.getJoueur().getSituation() == DANS_ESPACE) && jeu.getJoueur().getJetpackActive()))
	{
		SDL_Rect *fleche = &flecheJetPack;
		float tempsImpuAffichage = 0;
		int mousX, mousY;
		SDL_GetMouseState(&mousX, &mousY);

		if ((tempImpu != 0))
		{
			tempsImpuAffichage = 10 * chrono::duration<float>(chrono::steady_clock::now() - debutImpu).count();
			if (tempsImpuAffichage > 10)
			{
				tempsImpuAffichage = 10;
			}
			situationJoueur = recJoueurImpu;
		}
		else
		{
			tempsImpuAffichage = 0;
		}

		angleMouse = atan2(mousY - posY, mousX - posX);

		// Faire que l'angle de visée sois reduit à la tangente du cercle
		if (jeu.getJoueur().getSituation() == SUR_PLANETE)
		{
			fleche = &flecheDirection;
			float posPX = jeu.getJoueur().getPlaneteProche()[0]->getPosition()[0] + decalX;
			float posPY = jeu.getJoueur().getPlaneteProche()[0]->getPosition()[1] + decalY;
			anglePlanete = atan2(posY - posPY, posX - posPX);
			angle = angleMouse - anglePlanete;
			// Normaliser l'angle
			if (angle > M_PI)
				angle -= 2 * M_PI;
			if (angle < -M_PI)
				angle += 2 * M_PI;

			if (angle >= M_PI * 4 / 9)
			{
				angleMouse = M_PI * 4 / 9 + anglePlanete;
			}
			else if (angle <= -M_PI * 4 / 9)
			{
				angleMouse = -M_PI * 4 / 9 + anglePlanete;
			}
		}

		#ifdef DEBUG
		SDL_SetRenderDrawColor(renderer, 0, 255, 255, SDL_ALPHA_OPAQUE);
		float X = 10 * tempsImpuAffichage * cos(angleMouse) + posX;
		float Y = 10 * tempsImpuAffichage * sin(angleMouse) + posY;
		SDL_RenderDrawLine(renderer, posX, posY, X, Y);
		#endif

		float longueurF = rJ * 17 / 40;
		float largeurF = longueurF * 17.f / 12.f;
		SDL_FRect dstfleche = {posX - longueurF, posY - largeurF * 4 * (1 + tempsImpuAffichage / 10), longueurF * 2, largeurF * 2}; // Rectangle de destination ajusté pour respecter le ratio 23:40
		SDL_FPoint centerfleche = {longueurF, largeurF * 4 * (1 + tempsImpuAffichage / 10)};										   // Centre de rotation
		SDL_RenderCopyExF(renderer, texAccessoires, fleche, &dstfleche, angleMouse * M_1_PI * 180 + 90, &centerfleche, SDL_FLIP_NONE);
	}

	// Pour le rendu du joueur
	if (currentTex)
	{
		SDL_Rect dst = {int(posX - rJ), int(posY - rJ), int(rJ * 40.0f / 23.0f), int(rJ * 2)}; // Rectangle de destination ajusté pour respecter le ratio 23:40
		SDL_Point center = {int(rJ), int(rJ)};												   // Centre de rotation
		if (jeu.getJoueur().getSituation() == SUR_PLANETE)
		{
			double angleTex = anglePlanete * 180.0 / M_PI + 90;
			SDL_RenderCopyEx(renderer, currentTex, &situationJoueur, &dst, angleTex, &center, SDL_FLIP_NONE);
		}
		else
		{
			dst = {int(posX - rJ), int(posY - rJ), int(rJ * 37.0f / 23.0f), int(rJ * 2)};
			// Recuperation de l'angle selon la vitesse
			double angleTex = atan2(jeu.getJoueur().getVitesse()[1], jeu.getJoueur().getVitesse()[0]) * 180.0 / M_PI + 90;
			SDL_RenderCopyEx(renderer, currentTex, &recJoueur, &dst, angleTex, &center, SDL_FLIP_NONE);
		}
	}

	// Debug panel
	#ifdef DEBUG
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
	drawCircle(rJ, posX, posY, false);

	// Direction fleche acceleration
	SDL_SetRenderDrawColor(renderer, 255, 0, 255, SDL_ALPHA_OPAQUE);
	SDL_RenderDrawLine(renderer, posX, posY, posX + jeu.getJoueur().getAcceleration()[0] / 5.f, posY + jeu.getJoueur().getAcceleration()[1] / 5.f);

	// Direction fleche vitesse
	SDL_SetRenderDrawColor(renderer, 255, 255, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderDrawLine(renderer, posX, posY, posX + jeu.getJoueur().getVitesse()[0] / 5.f, posY + jeu.getJoueur().getVitesse()[1] / 5.f);

	drawDebugPanel(angle, angleMouse, anglePlanete);
	#endif

	// tuto du niveau 1
	if (jeu.getNumNiveau() == 0)
	{
		NiveauTuto();
	}

	drawHud();

	// Render buttons last so they appear on top
	renderButtons();
	
	SDL_RenderPresent(renderer);
}

void AffichageSDL::drawHud()
{
	// Oxygene
	float tBarreX = 30.f;
	float tBarreY = jeu.getHauteur() / 2;
	float poseOxyX = 20.f;
	float poseOxyY = (jeu.getHauteur() - tBarreY) - 100.f;
	float niOxy = jeu.getJoueur().getOxygene().getTempsRestant().count();
	float lerp = niOxy * tBarreY / (jeu.getJoueur().getOxygene().getTempsTotal().count());

	SDL_SetRenderDrawColor(renderer, 0, 40, 89, SDL_ALPHA_OPAQUE);
	SDL_FRect Barreoxygen = {poseOxyX - 5.f, poseOxyY - (lerp - tBarreY) - 5.f, tBarreX + 10.f, lerp + 10.f};
	SDL_RenderFillRectF(renderer, &Barreoxygen);

	SDL_SetRenderDrawColor(renderer, 0, 120, 153, SDL_ALPHA_OPAQUE);
	Barreoxygen = {poseOxyX, poseOxyY - (lerp - tBarreY), tBarreX, lerp};
	SDL_RenderFillRectF(renderer, &Barreoxygen);

	// Logo oxygene et Jetpack
	SDL_FRect LogoOxygene = {10.f, jeu.getHauteur() - 75.f, 65.f, 70.f};
	SDL_RenderCopyExF(renderer, texAccessoires, &visuelOxygene, &LogoOxygene, 0, nullptr, SDL_FLIP_NONE);

	if (jeu.getJoueur().getJetpackActive())
	{
		SDL_Rect *visuelJetPackActif = &visuelJetPack;
		if (jeu.getJoueur().getJetpackActif())
		{
			visuelJetPackActif = &visuelJetpackAlume;
		}
		SDL_FRect LogoJetpack = {85.f, jeu.getHauteur() - 75.f, 11.f * 5.f, 15.f * 5.f};
		SDL_RenderCopyExF(renderer, texAccessoires, visuelJetPackActif, &LogoJetpack, 0, nullptr, SDL_FLIP_NONE);
	}
}

void AffichageSDL::drawEtoiles()
{
	for (int i = 0; i < static_cast<int>(tableauPosEtoiles.size()); i++)
	{
		SDL_FRect dstetoile = {0, 0, 20, 20};
		SDL_Rect *etoile_choisie;
		switch (static_cast<int>(tableauPosEtoiles[i][2]))
		{
		case 0:
			etoile_choisie = &etoile;
			break;
		case 1:
			etoile_choisie = &etoile2;
			break;
		case 2:
			etoile_choisie = &etoile3;
			break;
		case 3:
			etoile_choisie = &etoile4;
			break;
		default:
			etoile_choisie = nullptr;
			break;
		}
		dstetoile.x = tableauPosEtoiles[i][0];
		dstetoile.y = tableauPosEtoiles[i][1];
		dstetoile.w = 20;
		dstetoile.h = 20;
		// Reduire l'alpha de l'affichage des planetes
		SDL_SetTextureAlphaMod(texAccessoires, 138);
		SDL_RenderCopyExF(renderer, texAccessoires, etoile_choisie, &dstetoile, 0, nullptr, SDL_FLIP_NONE);
		SDL_SetTextureAlphaMod(texAccessoires, 255);
	}
}

#ifdef DEBUG
void AffichageSDL::drawDebugPanel(const float angle, const float angleMouse, const float anglePlanete)
{
	SDL_Color color = {255, 255, 255};

	SDL_Rect dest;
	Joueur &j = jeu.getJoueur();
	string joueurText =
		"Niveau: " + to_string(jeu.getNumNiveau()) +
		"\nPosition: " + to_string(int(j.getPosition()[0])) + " | " + to_string(int(j.getPosition()[1])) +
		"\nVitesse: " + to_string(int(j.getVitesse()[0])) + " | " + to_string(int(j.getVitesse()[1])) +
		"\nAcceleration: " + to_string(int(j.getAcceleration()[0])) + " | " + to_string(int(j.getAcceleration()[1])) +
		"\nSituation: " + to_string(j.getSituation());

	string angleText = "";
	if (jeu.getJoueur().getSituation() == SUR_PLANETE)
	{
		angleText =
			"\nAnglePlanete: " + to_string(int(anglePlanete * M_1_PI * 180)).substr(0, 4) +
			"\nAngleMouse: " + to_string(int(angleMouse * M_1_PI * 180)).substr(0, 4) +
			"\nAngle: " + to_string(int(angle * M_1_PI * 180));
	}

	SDL_Surface *surface = TTF_RenderText_Solid_Wrapped(font, (joueurText + angleText).c_str(), color, 0);
	if (surface != nullptr)
	{
		dest.x = 0;
		dest.y = 0;
		dest.w = surface->w / 4;
		dest.h = surface->h / 4;

		if (text != nullptr)
		{
			SDL_DestroyTexture(text); // Destroy the previous texture to prevent memory leaks
		}
		text = SDL_CreateTextureFromSurface(renderer, surface);
		SDL_FreeSurface(surface); // Free the surface to prevent memory leaks
		if (text != nullptr)
		{
			SDL_RenderCopy(renderer, text, NULL, &dest);
		}
	}
}
#endif

void AffichageSDL::NiveauTuto()
{
	if (!(jeu.getJoueur().getSituation() == SUR_PLANETE))
		return;

	if (!(jeu.getJoueur().getPlaneteProche().empty()) && *(jeu.getJoueur().getPlaneteProche()[0]) == jeu.getPlanete(0))
	{
		string texte = "Bienvenue \nPour donner une impulsion a ton joueur, \nfais un clic sur ta souris puis relaches";
		drawTuto(texte);
	}

	if (!(jeu.getJoueur().getPlaneteProche().empty()) && *(jeu.getJoueur().getPlaneteProche()[0]) == jeu.getPlanete(1))
	{
		if (jeu.getJoueur().getPosition()[0] >= *(jeu.getJoueur().getPlaneteProche()[0]->getPosition()))
		{
			string texte = "Tu es un vrai champion \nMais fais attention, pour passer sur \nla prochaine planete, tu dois eviter l'etoile \nqui te tueras a son contact ! ";
			drawTuto(texte);
		}
		else
		{
			string texte = "Bravo ! \nTu peux maintenant essayer de te mettre en orbite \nou d'atteindre l'autre cote de la \nplanete en un seul clic grace a la gravite!";
			drawTuto(texte);
		}
	}

	if (!(jeu.getJoueur().getPlaneteProche().empty()) && *(jeu.getJoueur().getPlaneteProche()[0]) == jeu.getPlanete(3))
	{
		if (jeu.getJoueur().getPosition()[0] >= *(jeu.getJoueur().getPlaneteProche()[0]->getPosition()))
		{
			if(!jeu.getJoueur().getJetpackActive())
				jeu.getJoueur().setJetpackActive(true);
			string texte = "Atteins la derniere planete en utilisant ton \njet Pack. \nPour cela, appuie sur espace lorsque \ntu es dans l'espace. Attention, cette option \nn'est pas disponible pour tous les niveaux.\nEt elle utilise beaucoup d'oxygene";
			drawTuto(texte);
		}
		else
		{
			string texte = "Tu es bientot pres a jouer, utilise les \nfleches du clavier pour marcher autour de la planete.";
			drawTuto(texte);
		}
	}
}

void AffichageSDL::drawTuto(const string &texte)
{
	SDL_Color color = {0, 0, 0};
	SDL_Rect dest;
	SDL_Rect destText;

	// Taille et position de la bulle
	dest.w = 600;
	dest.h = 200;
	dest.x = (jeu.getLargeur() - dest.w) / 2;
	dest.y = jeu.getHauteur() - dest.h - 50;

	if (bulleTuto)
	{
		SDL_RenderCopy(renderer, bulleTuto, NULL, &dest);
	}

	SDL_Surface *surface = TTF_RenderText_Solid_Wrapped(font, texte.c_str(), color, 0);
	if (surface != nullptr)
	{

		destText.w = dest.w - 55;  // Largeur du texte (avec marges)
		destText.h = dest.h - 100; // Hauteur du texte (avec marges)
		destText.x = dest.x + 30;  // Décalage horizontal pour centrer le texte dans la bulle
		destText.y = dest.y + 30;  // Décalage vertical pour centrer le texte dans la bulle

		if (tuto != nullptr)
		{
			SDL_DestroyTexture(tuto);
		}
		// SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
		// SDL_RenderFillRect(renderer, &dest);
		tuto = SDL_CreateTextureFromSurface(renderer, surface);
		SDL_FreeSurface(surface);

		if (tuto != nullptr)
		{
			SDL_RenderCopy(renderer, tuto, NULL, &destText);
		}
	}
}

#ifdef DEBUG
void AffichageSDL::drawCircle(float rayon, const float posX, const float posY, bool plein)
{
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

	while (x >= y)
	{
		//  Each of the following renders an octant of the circle
		points[drawCount + 0] = {posX + x, posY - y};
		points[drawCount + 1] = {posX + x, posY + y};
		points[drawCount + 2] = {posX - x, posY - y};
		points[drawCount + 3] = {posX - x, posY + y};
		points[drawCount + 4] = {posX + y, posY - x};
		points[drawCount + 5] = {posX + y, posY + x};
		points[drawCount + 6] = {posX - y, posY - x};
		points[drawCount + 7] = {posX - y, posY + x};
		drawCount += 8;

		if (error <= 0)
		{
			++y;
			error += ty;
			ty += 2;
		}
		if (error > 0)
		{
			--x;
			tx += 2;
			error += (tx - diametre);
		}
	}
	vector<SDL_Vertex> verts;
	verts.clear();
	// Ne marche pas pour l'instant
	if (plein)
	{
		Uint8 r, g, b, a;
		SDL_GetRenderDrawColor(renderer, &r, &g, &b, &a);

		verts.reserve(drawCount);
		for (int i = 0; i < drawCount; i++)
		{
			verts.push_back({points[i], SDL_Color{r, g, b, a}, SDL_FPoint{0, 0}});
		}
		SDL_RenderGeometry(renderer, nullptr, verts.data(), verts.size(), nullptr, 0);
	}
	else
	{
		SDL_RenderDrawPointsF(renderer, points, drawCount);
	}
}
#endif