#include <iostream>
#include <assert.h>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
using namespace std;

#include "jeu.h"
#include "affichageTxt.h"
#include "joueur.h"

//Constructeur du jeu
Jeu::Jeu(int l, int h) : j(100, 20)
{
    numNiveau = 0;
    largeur = l;
    hauteur = h;
    nbPlanete = 0;
    tab_p.clear();
    finNiveau = false;
    perdu = false;

    string path = "../levels/levels.json";
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Unable to open level file: " << path << endl;
        return;
    }
    json data;
    file >> data;

    // Recuperation de maxNumNiveau avec le nombre de data["Niveaux"]
    maxNumNiveau = data["Niveaux"].size();
}

//Destructeur du Jeu
Jeu::~Jeu()
{
    tab_p.clear();
}

//Retourne le nombre de planète dans le niveau
int Jeu::getNbPlanetes() const
{
    return nbPlanete;
}

//Retourne une référence sur le joueur
Joueur &Jeu::getJoueur()
{
    return j;
}

//Retourne une référence sur indice-ième planète du niveau
const Planete &Jeu::getPlanete(int indice) const
{
    assert(indice >= 0 && indice < nbPlanete);
    return tab_p[indice];
}

//Retourne le numéro du niveau en cours
int Jeu::getNumNiveau() const
{
    return numNiveau;
}

//Retourne le nombre de niveau total du jeu
int Jeu::getNombreNiveau() const
{
    return maxNumNiveau;
}

//Met a jour le numéro du niveau en cours
void Jeu::setNumNiveau(int num)
{
    numNiveau = num < 0 ? maxNumNiveau + (num % maxNumNiveau) : num % maxNumNiveau;
    chargerNiveau();
}

//Met a jour FinNiveau
void Jeu::setFinNiveau(bool fin)
{
    finNiveau = fin;
}

//Met a jour Perdu
void Jeu::setPerdu(bool perd)
{
    perdu = perd;
}

//Renvoie si le Niveau est fini
bool Jeu::getFinNiveau() const
{
    return finNiveau;
}

//Renvoie si le joueur a perdu
bool Jeu::getPerdu() const
{
    return perdu;
}

//Renvoie la largeur de la fenetre de jeu
int Jeu::getLargeur() const
{
    return largeur;
}

//Renvoie la hauteur de la fenetre de jeu
int Jeu::getHauteur() const
{
    return hauteur;
}

//Charge les données du niveau
void Jeu::chargerNiveau()
{
    //récupère les données stockés dans le fichier levels.json
    string path = "../levels/levels.json";
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Unable to open level file: " << path << endl;
        return;
    }

    json data;
    file >> data;
    const auto &leveldata = data["Niveaux"][numNiveau];

    // Recuperation de maxNumNiveau avec le nombre de data["Niveaux"]
    maxNumNiveau = data["Niveaux"].size();

    // On enlève les ancienne données du tableau de planète
    tab_p.clear();

    //On rempli avec les nouvelles données les planètes du niveau et le tableau de planète
    for (const auto &p : leveldata["planetes"])
    {
        if (p.contains("vitessex"))
        {
            Planete plan(p["x"], p["y"], p["masse"], p["rayon"], p["rayonAttraction"], p["type"], p["vitessex"], p["vitessey"]);
            tab_p.push_back(plan);
        }
        else
        {
            Planete plan(p["x"], p["y"], p["masse"], p["rayon"], p["rayonAttraction"], p["type"]);
            tab_p.push_back(plan);
        }
    }
    nbPlanete = tab_p.size();

    //On recupère et on met a jour les données du joueur
    auto jdata = leveldata["joueur"];
    j.setPosition(jdata["x"], jdata["y"]);
    j.setLastPosition(jdata["x"], jdata["y"]);
    j.getOxygene().start(jdata["oxygene"]);
    j.setVitesse(0, 0);
    j.setAcceleration(0, 0);
    j.setSituation(DANS_ESPACE);
    j.setFirstTimeOnPlanet(true);
    j.setJetpackActif(false);
    j.setJetpackActive(false);

    //Si l'utilisation du jetPack est autorisé pendant se niveau, on met JetPackActive a vrai, sinon a faux
    if (jdata.contains("jetpack"))
        j.setJetpackActive(true);
    
}

//Appelé a chaque frame, met a jour toutes les données du joueur et de la planète
void Jeu::update(bool &finDuJeu, float deltatime)
{
    // Remet a false perdu et finNiveau pour que les sons s'arretent s'il ont été activés
    setPerdu(false);
    setFinNiveau(false);

    // Vérification si le joueur a perdu tout son oxygène
    if (j.getOxygene().perdu())
    {
        setPerdu(true);
        chargerNiveau(); // Recharge le niveau
        return; // Sortie immédiate
    }

    // Mise à jour des positions des planètes 
    for (int i = 0; i < nbPlanete; i++)
    {
        tab_p[i].updatePos(deltatime);
    }

    // Mise à jour de la position du joueur
    j.updatePos(deltatime);

    

    // Gestion des différentes situations du joueur
    if (j.getSituation() == SUR_PLANETE)
    {
        // Calcul de l'intersection avec la planète
        if (j.getFirstTimeOnPlanet())
        {
            calculateIntersection(j.getPlaneteProche()[0]); //On remet le joueur sur le bord d'une planète
            j.setFirstTimeOnPlanet(false);
        }

        // Gestion selon le type de planète
        switch (j.getPlaneteProche()[0]->getType())
        {
        case ETOILE:
            setPerdu(true);
            setNumNiveau(numNiveau); // Réinitialisation du niveau
            return;
            break;

        case FIN:
            setFinNiveau(true);
            numNiveau++; // Passe au niveau suivant
            setNumNiveau(numNiveau);
            return;
            break;

        default:
            // Synchronise la vitesse du joueur avec celle de la planète
            j.setVitesse(
                j.getPlaneteProche()[0]->getVitesse()[0],
                j.getPlaneteProche()[0]->getVitesse()[1]);
            break;
        }
    }
    else if (j.getSituation() == DANS_ATTRACTION)
    {
        updateSituation();  //On remet a jour sa situation 
        j.setFirstTimeOnPlanet(true);
        gravite();  //On applique la gravite au joueur
    }
    else if (j.getSituation() == DANS_ESPACE)
    {
        updateSituation(); //On remet a jour sa situation 
        j.setFirstTimeOnPlanet(true);
    }

    // Vérification si le joueur est hors des limites de l'écran
    if ((j.getPosition()[0] < 0) ||
        (j.getPosition()[1] < 0) || (j.getPosition()[1] > hauteur))
    {
        chargerNiveau(); // Recharge le niveau si le joueur sort des limites
        setPerdu(true);
    }

    // Met à jour la dernière position du joueur
    j.setLastPosition(j.getPosition()[0], j.getPosition()[1]);
}

void Jeu::ImpuJetPack(int mousX, int mousY){
    if (j.getJetpackActif()) // Corrected from jeu.getJoueur() to j
	{
		if (j.getPosition()[0] > getLargeur() / 3) // Corrected from jeu.getJoueur() to j
		{
			mousX = -int(getLargeur() / 3) + j.getPosition()[0] + mousX; // Corrected from jeu.getJoueur() to j
		}
		j.JetPack(mousX, mousY); // Corrected from jeu.getJoueur() to j
	}
}

//Calcul la distance au carre entre le joueur et une planète
float Jeu::cubicDistance(const Planete &p) const
{
    return pow(j.getPosition()[0] - p.getPosition()[0], 2) + pow(j.getPosition()[1] - p.getPosition()[1], 2);
}

//Calcul de la gravite a appliquer au joueur
void Jeu::gravite()
{
    const double G = 10e2;
    vector<float> distance;
    vector<double> force;

    //Calcul de la distance entre le joueur et chaque planète du niveau
    for (long unsigned int i = 0; i < j.getPlaneteProche().size(); i++)
    {
        distance.push_back(cubicDistance(*j.getPlaneteProche()[i]));
    }

    //Calcul de la force de chaque planète du niveau
    for (long unsigned int i = 0; i < j.getPlaneteProche().size(); i++)
    {
        force.push_back(-G * (j.getPlaneteProche()[i]->getMasse() * j.getMasse()) / distance[i]);
    }

    //Calcul de la nouvelle accélération du joueur 
    float accX = 0, accY = 0;
    for (long unsigned int i = 0; i < j.getPlaneteProche().size(); i++)
    {
        accX += (j.getPosition()[0] - j.getPlaneteProche()[i]->getPosition()[0]) / sqrt(distance[i]) * force[i];
        accY += (j.getPosition()[1] - j.getPlaneteProche()[i]->getPosition()[1]) / sqrt(distance[i]) * force[i];
    }

    //Mise a jour de l'acceleration du joueur
    j.setAcceleration(accX, accY);
}

//Met a jour la situation du joueur
void Jeu::updateSituation()
{
    bool space = true;
    float distance;

    //On enleve toutes les anciennes planètes proche du joueur pour les recalculer
    j.clearPlaneteProche();

    //On parcours chaque planète pour savoir si elle est proche du joueur
    for (int i = 0; i < nbPlanete; i++)
    {
        //On calcul la distance entre le joueur et la i-ème planète
        distance = cubicDistance(tab_p[i]);

        // Si sur planete, on enleve les planètes proche pour que la seule planète proche du joueur soit celle sur laquelle il est posé
        if (distance <= pow(tab_p[i].getRayon() + j.getRayon(), 2))
        {
            j.setSituation(SUR_PLANETE);
            j.clearPlaneteProche();
            j.setPlaneteProche(tab_p[i]);
            return;
        }
        // Si dans l'attraction, on ajoute la planète a p_proche
        else if (distance <= pow(tab_p[i].getRayonAttraction(), 2))
        {
            j.setSituation(DANS_ATTRACTION);
            j.setPlaneteProche(tab_p[i]);
            space = false;
        }
    }
    //Si aucune des planètes n'a été proche du joueur, le joueur est dans l'espace
    if (space)
    {
        j.setSituation(DANS_ESPACE);
        j.setAcceleration(0, 0);
    }
}

//Calcul la position du joueur sur la surface de la planète ou il s'est posé
void Jeu::calculateIntersection(const Planete* p)
{
    float lastPosX = j.getLastPosition()[0];
    float lastPosY = j.getLastPosition()[1];
    float posX = j.getPosition()[0];
    float posY = j.getPosition()[1];
    float planetePosX = p->getPosition()[0];
    float planetePosY = p->getPosition()[1];
    float planeteRayon = p->getRayon() + j.getRayon();
    double x, y;

    //Si le joueur arrive verticalement sur la planète
    if (posX == lastPosX)
    {
        x = posX;
        double deltaY = sqrt(planeteRayon * planeteRayon - (x - planetePosX) * (x - planetePosX));
        y = (lastPosY < posY) ? planetePosY - deltaY : planetePosY + deltaY; // Choisir le bon y
    }
    //Sinon
    else
    {
        double a = (posY - lastPosY) / (posX - lastPosX);
        double b = posY - a * posX;
        double A = 1 + a * a;
        double B = 2 * (a * (b - planetePosY) - planetePosX);
        double C = planetePosX * planetePosX - planeteRayon * planeteRayon + (b - planetePosY) * (b - planetePosY);
        double discriminant = (B * B - 4 * A * C);

        // Vérification du discriminant
        if (discriminant < 0)
        {
            cerr << "Erreur : discriminant négatif dans calculateIntersection" << endl;
            return;
        }

        double sqrtD = sqrt(discriminant);
        double x1 = (-B + sqrtD) / (2 * A);
        double x2 = (-B - sqrtD) / (2 * A);

        double y1 = a * x1 + b;
        double y2 = a * x2 + b;

        // Choix de la solution
        if ((lastPosX - x1) * (lastPosX - x1) + (lastPosY - y1) * (lastPosY - y1) <
            (lastPosX - x2) * (lastPosX - x2) + (lastPosY - y2) * (lastPosY - y2))
        {
            x = x1;
            y = y1;
        }
        else
        {
            x = x2;
            y = y2;
        }
    }

    // Limiter les valeurs pour éviter des positions aberrantes
    if (abs(x - planetePosX) > 1000 || abs(y - planetePosY) > 1000)
    {
        cerr << "Erreur : position calculée trop éloignée de la planète" << endl;
        return;
    }

    // Petite marge d'erreur
    double alpha = 0.001;
    x = x * (1 + alpha) - alpha * planetePosX;
    y = y * (1 + alpha) - alpha * planetePosY;

    j.setPosition(x, y);
    j.setVitesse(0, 0);
    j.setAcceleration(0, 0);
}


void Jeu:: testRegression()
{
    cout<<endl<<"test de regression de la classe Jeu"<<endl;
}
/*
{
    //Test du constructeur
    cout<<"Test de la creation du jeu"<<endl;
    Jeu jeu(100,100);
    assert(jeu.getHauteur()==100);
    assert(jeu.getLargeur()==100);
    assert(jeu.getNbPlanetes()==0);
    assert (jeu.tab_p.empty());

    cout<<"Test de la fonction getNbPlanetes"<<endl;
    jeu.nbPlanete = 5;
    assert(jeu.getNbPlanetes()==5);

    cout<<"Test de la fonction getJoueur"<<endl;
    jeu.j.setPosition(1,2);
    jeu.j.setLastPosition(3,4);
    jeu.j.setVitesse(5,6);
    jeu.j.setAcceleration(7,8);
    jeu.j.setOrientation(9);
    jeu.j.setSituation(SUR_PLANETE);
    assert(jeu.getJoueur().getPosition()[0]==1);
    assert(jeu.getJoueur().getPosition()[1]==2);
    assert(jeu.getJoueur().getLastPosition()[0]==3);
    assert(jeu.getJoueur().getLastPosition()[1]==4);
    assert(jeu.getJoueur().getVitesse()[0]==5);
    assert(jeu.getJoueur().getVitesse()[1]==6);
    assert(jeu.getJoueur().getAcceleration()[0]==7);
    assert(jeu.getJoueur().getAcceleration()[1]==8);
    assert(jeu.getJoueur().getSituation()==SUR_PLANETE);

    cout<<"Test de la fonction getPlanete"<<endl;
    Planete p1(1,2,3,4,5);
    Planete p2(6,7,8,9,10);
    jeu.tab_p.push_back(p1);
    jeu.tab_p.push_back(p2);
    assert(jeu.getPlanete(0).getPosition()[0]==1);
    assert(jeu.getPlanete(0).getPosition()[1]==2);
    assert(jeu.getPlanete(0).getMasse()==3);
    assert(jeu.getPlanete(0).getRayon()==4);
    assert(jeu.getPlanete(0).getRayonAttraction()==5);
    assert(jeu.getPlanete(1).getPosition()[0]==6);
    assert(jeu.getPlanete(1).getPosition()[1]==7);
    assert(jeu.getPlanete(1).getMasse()==8);
    assert(jeu.getPlanete(1).getRayon()==9);
    assert(jeu.getPlanete(1).getRayonAttraction()==10);

    cout<<"Test de la fonction getHauteur"<<endl;
    assert(jeu.getHauteur()==100);

    cout<<"Test de la fonction getLargeur"<<endl;
    assert(jeu.getLargeur()==100);

    cout<<"Test de la fonction chargerNiveau"<<endl;
    //a faire quand la fonction sera implémenté

    cout<<"Test de la fonction updatePos"<<endl;
    jeu.j.setPosition(1,2);
    jeu.j.setVitesse(3,4);
    jeu.j.setAcceleration(5,6);
    jeu.updatePos(1/60);
    assert(jeu.getJoueur().getPosition()[0]==9);
    assert(jeu.getJoueur().getPosition()[1]==12);
    assert(jeu.getJoueur().getVitesse()[0]==8);
    assert(jeu.getJoueur().getVitesse()[1]==10);


    cout<<"Test de la fonction impulsion"<<endl;
    jeu.j.setVitesse(1, 2);
    jeu.impulsion(1, 1);
    float expectedVitesseX = 1 + cos(1 * (M_PI / 180));
    float expectedVitesseY = 2 + sin(1 * (M_PI / 180));
    float tolerance = 1e-5; // Tolérance pour la comparaison des valeurs flottantes
    assert((jeu.getJoueur().getVitesse()[0] - expectedVitesseX) < tolerance);
    assert((jeu.getJoueur().getVitesse()[1] - expectedVitesseY) < tolerance);

    cout<<"Test de la fonction cubicDistance"<<endl;
    Planete p3(1,2,0,0,0);
    jeu.j.setPosition(5,6);
    assert(jeu.cubicDistance(p3)==32);

    cout << "Test de la fonction gravite" << endl;
    Planete p4(10, 10, 100, 5, 20);
    vector<Planete*> planetes = {&p4};
    jeu.j.setPosition(15, 15);
    jeu.gravite(planetes);
    float expectedAccX = (jeu.getJoueur().getPosition()[0] - p4.getPosition()[0]) / sqrt(jeu.cubicDistance(p4)) * (-6.67 * pow(10, -1) * (p4.getMasse() * jeu.getJoueur().getMasse()) / jeu.cubicDistance(p4));
    float expectedAccY = (jeu.getJoueur().getPosition()[1] - p4.getPosition()[1]) / sqrt(jeu.cubicDistance(p4)) * (-6.67 * pow(10, -1) * (p4.getMasse() * jeu.getJoueur().getMasse()) / jeu.cubicDistance(p4));
    assert((jeu.getJoueur().getAcceleration()[0] - expectedAccX) < tolerance);
    assert((jeu.getJoueur().getAcceleration()[1] - expectedAccY) < tolerance);

    cout << "Test de la fonction updateSituation - SUR_PLANETE" << endl;
    jeu.j.setPosition(50, 50);
    jeu.tab_p.clear();
    Planete p5(50, 50, 10, 5, 20);
    jeu.tab_p.push_back(p5);
    vector<Planete*> situation = jeu.updateSituation();
    assert(jeu.getJoueur().getSituation() == SUR_PLANETE);
    assert(situation.size() == 1);
    assert(situation[0] == &jeu.getPlanete(0));

    cout << "Test de la fonction updateSituation - DANS_ATTRACTION" << endl;
    jeu.j.setPosition(60, 60);
    jeu.tab_p.clear();
    Planete p6(50, 50, 0, 5, 20);
    jeu.tab_p.push_back(p6);
    situation = jeu.updateSituation();
    assert(jeu.getJoueur().getSituation() == DANS_ATTRACTION);
    assert(situation[0] == &jeu.getPlanete(0));

    // Test de la situation DANS_ESPACE
    cout << "Test de la fonction updateSituation - DANS_ESPACE" << endl;
    jeu.j.setPosition(100, 100);
    jeu.tab_p.clear();
    Planete p7(50, 50, 0, 0, 0);
    jeu.tab_p.push_back(p7);
    jeu.nbPlanete = 1;
    situation = jeu.updateSituation();
    assert(jeu.getJoueur().getSituation() == DANS_ESPACE);

    // cout << "Test de la fonction calculateIntersection" << endl;
    // jeu.j.setPosition(55, 55);
    // jeu.j.setLastPosition(60, 60);
    // jeu.tab_p.clear();
    // Planete p8(50, 50, 0, 0, 0);
    // jeu.tab_p.push_back(p8);
    // jeu.nbPlanete = 1;
    // vector<Planete*> planetes8 = {&p8};
    // jeu.calculateIntersection(planetes8);

    // cout << "Test de la fonction update" << endl;
    // bool demander = false;
    // bool finDuJeu = false;

    cout << "Tous les tests ont réussi." << endl;
} */