#include <iostream>
#include <assert.h>
#include <nlohmann/json.hpp>
using json = nlohmann::json;
using namespace std;

// Gravitational constant
const double G = 10e2;

#include "jeu.h"
#include "affichageTxt.h"
#include "joueur.h"


Jeu::Jeu(int l, int h) : j(100,20){
    numNiveau = 0;
    largeur = l;
    hauteur = h;
    nbPlanete = 0;
    nbPlaneteDynamique = 0;
    tab_p.clear();
    tab_p_dynamique.clear();
    //pProche.clear();
}

Jeu::~Jeu(){
    tab_p.clear();
    tab_p_dynamique.clear();
    //pProche.clear();
}

int Jeu::getNbPlanetes() const
{
    return nbPlanete;
}

int Jeu::getNbPlanetesDynamique()const
{
    return nbPlaneteDynamique;
}

Joueur& Jeu::getJoueur(){
    return j;
}

const Planete& Jeu::getPlanete(int indice)const{
    assert(indice>=0 && indice<nbPlanete);
    return tab_p[indice];
}

PlaneteDynamique& Jeu::getPlaneteDynamique(int indice) {
    assert(indice>=0 && indice<nbPlaneteDynamique);
    return tab_p_dynamique[indice];
}

int Jeu::getNumNiveau() const{
    return numNiveau;
}

void Jeu::setNumNiveau(int num){
    cout << num << endl;
    numNiveau = num<0 ? maxNumNiveau + (num % maxNumNiveau): num % maxNumNiveau;
    cout << numNiveau << endl;
    chargerNiveau();
}

int Jeu::getLargeur()const{
    return largeur;
}

int Jeu::getHauteur()const{
    return hauteur;
}

void Jeu::chargerNiveau(){
    string path = "../levels/levels.json";
    ifstream file(path);
    if(!file.is_open()){
        cerr << "Unable to open level file: " << path << endl;
        return;
    }
    
    
    json data;
    file >> data;
    const auto& leveldata = data["Niveaux"][numNiveau];
    // Recuperation de maxNumNiveau avec le nombre de data["Niveaux"]
    maxNumNiveau = data["Niveaux"].size();
    cout << "maxNumNiveau: " << maxNumNiveau << endl;

    //planetes
    tab_p.clear();
    tab_p_dynamique.clear();

    for(const auto& p : leveldata["planetes"]){
        if(p.contains("vitessex")){
            Planete plan(p["x"],p["y"],p["masse"],p["rayon"],p["rayonAttraction"],p["type"], p["vitessex"], p["vitessey"]);
            tab_p.push_back(plan);
        }else{
            Planete plan(p["x"],p["y"],p["masse"],p["rayon"],p["rayonAttraction"],p["type"]);
            tab_p.push_back(plan);
        }
    }
    nbPlanete= tab_p.size();
    
    if(leveldata.contains("planetesDynamiques")){
        for (const auto& p : leveldata["planetesDynamiques"]) {
            PlaneteDynamique pdyn(
                p["depX"], p["depY"], p["arrX"], p["arrY"], p["vitesse"],
                p["x"], p["y"], p["masse"], p["rayon"], p["rayonAttraction"], p["type"]
            );
            tab_p_dynamique.push_back(pdyn);
        }
    }
    nbPlaneteDynamique = tab_p_dynamique.size();


    auto jdata = leveldata["joueur"];
    j.setPosition(jdata["x"],jdata["y"]);
    j.getOxygene().start(jdata["oxygene"]); 

    j.setVitesse(0,0);
    j.setAcceleration(0,0);
}

// void Jeu::playerPosDyn(float deltatime, PlaneteDynamique* p){
//     if((j.getPosDyn()[0] == 0 && j.getPosDyn()[1]) == 0){
//         j.setPosDyn((j.getPosition()[0]-p->getPosition()[0]),(j.getPosition()[1]-p->getPosition()[1]));
//     }
    
//     j.setPosition(
//         j.getPosDyn()[0] +  p->getPosition()[0],
//         j.getPosDyn()[1] +  p->getPosition()[1]
//     );
//     cout << (p->getPositionDepart()[0] + p->getTemps()*(p->getPositionArrivee()[0] - p->getPositionDepart()[0])) << ',' << (p->getPositionDepart()[1] + p->getTemps()*(p->getPositionArrivee()[1] - p->getPositionDepart()[1]));
//     cout << "|" <<  p->getPosition()[0] << ',' << p->getPosition()[1] << endl;
// }

void Jeu::update(bool& demander, bool& finDuJeu, float deltatime) {
    // Vérification si le joueur a perdu tout son oxygène
    if (j.getOxygene().perdu()) {
        chargerNiveau(); // Recharge le niveau
        demander = false; // Réinitialise l'état de demande
        return; // Sortie immédiate
    }

    // Mise à jour des positions des planètes statiques
    for (int i = 0; i < nbPlanete; i++) {
        tab_p[i].updatePos(deltatime);
    }

    // Mise à jour de la position du joueur
    j.updatePos(deltatime);

    // Mise à jour de la situation du joueur (SUR_PLANETE, DANS_ATTRACTION, DANS_ESPACE)
    updateSituation();

    // Gestion des différentes situations du joueur
    if (j.getSituation() == SUR_PLANETE) {
        // Calcul de l'intersection avec la planète
        calculateIntersection(j.getPlaneteProche());

        // Gestion selon le type de planète
        switch (j.getPlaneteProche()[0]->getType()) {
            case ETOILE:
                chargerNiveau(); // Réinitialise le niveau
                demander = false;
                break;

            case FIN:
                numNiveau++; // Passe au niveau suivant
                setNumNiveau(numNiveau);
                demander = false;
                break;

            default:
                // Synchronise la vitesse du joueur avec celle de la planète
                j.setVitesse(
                    j.getPlaneteProche()[0]->getVitesse()[0],
                    j.getPlaneteProche()[0]->getVitesse()[1]
                );
                demander = true;
                break;
        }
    } else if (j.getSituation() == DANS_ATTRACTION) {
        // Applique la gravité si le joueur n'est pas en train de demander une action
        if (!demander) {
            gravite();
        }
    } else if (j.getSituation() == DANS_ESPACE) {
        // Rien à faire pour l'instant
        demander = false;
    }

    // Vérifie si le joueur est hors des limites de l'écran
    if ((j.getPosition()[0] < 0) ||
        (j.getPosition()[1] < 0) || (j.getPosition()[1] > hauteur)) {
        chargerNiveau(); // Recharge le niveau si le joueur sort des limites
    }

    // Met à jour la dernière position du joueur
    j.setLastPosition(j.getPosition()[0], j.getPosition()[1]);
}

void Jeu::updatePosPlaneteDynamique(float deltatime){
    for (int i=0; i< nbPlaneteDynamique; i++){
        float posDepartX = getPlaneteDynamique(i).getPositionDepart()[0];
        float posDepartY = getPlaneteDynamique(i).getPositionDepart()[1];
        float posArriveeX = getPlaneteDynamique(i).getPositionArrivee()[0];
        float posArriveeY = getPlaneteDynamique(i).getPositionArrivee()[1];
        float t = getPlaneteDynamique(i).getTemps();

        if (t >= 1){
            getPlaneteDynamique(i).setTemps(0.f);
            float posTempX = posDepartX;
            float posTempY = posDepartY;
            getPlaneteDynamique(i).setPositionDepart(posArriveeX, posArriveeY);
            getPlaneteDynamique(i).setPositionArrivee(posTempX, posTempY);
        }
        getPlaneteDynamique(i).AvancerTemps(deltatime);
        t = getPlaneteDynamique(i).getTemps();
       

        getPlaneteDynamique(i).setPosition(
            (posDepartX + t*(posArriveeX - posDepartX)),
            (posDepartY + t*(posArriveeY - posDepartY))
        );
    }
}

float Jeu::cubicDistance(const Planete& p)const{
    return pow(j.getPosition()[0] - p.getPosition()[0],2) + pow(j.getPosition()[1] - p.getPosition()[1],2);
}

void Jeu::gravite(){
    //double G = 6.67* pow(10,3); // Surement à changer
    vector<float> distance;
    vector<double> force;
    for(long unsigned int i =0;i<j.getPlaneteProche().size();i++){
        distance.push_back(cubicDistance(*j.getPlaneteProche()[i]));
    }

    for(long unsigned int i =0;i<j.getPlaneteProche().size();i++){
        force.push_back(-G*(j.getPlaneteProche()[i]->getMasse() * j.getMasse()) / distance[i]);
    }
    
    float accX = 0, accY = 0;
    for(long unsigned int i =0;i<j.getPlaneteProche().size();i++){
        accX += (j.getPosition()[0]-j.getPlaneteProche()[i]->getPosition()[0])/sqrt(distance[i])*force[i];
        accY += (j.getPosition()[1]-j.getPlaneteProche()[i]->getPosition()[1])/sqrt(distance[i])*force[i];
    }
    
    j.setAcceleration(accX,accY);
}

//Marche bien
void Jeu::updateSituation(){
    bool space = true;
    float distance;
    j.clearPlaneteProche();
    for(int i =0; i<nbPlanete;i++){
        distance = cubicDistance(tab_p[i]);
        if(distance <= pow(tab_p[i].getRayon() + j.getRayon(),2)){
            j.setSituation(SUR_PLANETE);
            j.clearPlaneteProche();
            //j.getPlaneteProche().push_back(&tab_p[i]);
            j.setPlaneteProche(tab_p[i]);
            return;
        }
        else if(distance <= pow(tab_p[i].getRayonAttraction(),2)){
            j.setSituation(DANS_ATTRACTION);
            j.setPlaneteProche(tab_p[i]);
            space = false;
        }

    }
    for(int i=0; i<nbPlaneteDynamique;i++){
        distance = cubicDistance(tab_p_dynamique[i]);
        if(distance <= pow(tab_p_dynamique[i].getRayon() + j.getRayon(),2)){
            j.setSituation(SUR_PLANETE);
            j.clearPlaneteProche();
            //j.setPlaneteProche().push_back(&tab_p_dynamique[i]);
            j.setPlaneteProche(tab_p_dynamique[i]);
            return;
        }
        else if(distance <= pow(tab_p_dynamique[i].getRayonAttraction(),2)){
            j.setSituation(DANS_ATTRACTION);
            j.setPlaneteProche(tab_p_dynamique[i]);
            space = false;
        }
    }
    if(space){
        j.setSituation(DANS_ESPACE);
        j.setAcceleration(0,0);
    }
}

void Jeu::calculateIntersection(const vector<Planete*> p) {
    float lastPosX = j.getLastPosition()[0];
    float lastPosY = j.getLastPosition()[1];
    float posX = j.getPosition()[0];
    float posY = j.getPosition()[1];
    float planetePosX = p[0]->getPosition()[0];
    float planetePosY = p[0]->getPosition()[1];
    float planeteRayon = p[0]->getRayon() + j.getRayon();
    double x, y;

    if(posX == lastPosX){
        x = posX;
        double deltaY = sqrt(planeteRayon * planeteRayon - (x - planetePosX) * (x - planetePosX));
        y = (lastPosY < posY) ? planetePosY - deltaY : planetePosY + deltaY; // Choisir le bon y
    }else{
        double a = (posY - lastPosY) / (posX - lastPosX);
        double b = posY - a * posX;
        double A = 1 + a * a;
        double B = 2 * (a * (b - planetePosY) - planetePosX);
        double C = planetePosX * planetePosX - planeteRayon * planeteRayon + (b - planetePosY) * (b - planetePosY);
        double discriminant = (B * B - 4 * A * C);

        // Vérification du discriminant
        if (discriminant < 0) {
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
            (lastPosX - x2) * (lastPosX - x2) + (lastPosY - y2) * (lastPosY - y2)) {
            x = x1;
            y = y1;
        } else {
            x = x2;
            y = y2;
        }

        // Debugging output
        // cout << "Posplanete: " << planetePosX << ',' << planetePosY << " Rayon:" << planeteRayon << endl;
        // cout << "Coef: " << a << ',' << b << endl;
        // cout << "A: " << A << " B: " << B << " C: " << C << endl;
        // cout << "Discriminant: " << discriminant << endl;
        // cout << "Premiers points: " << x1 << ',' << y1 << endl;
        // cout << "Deuxiemes points: " << x2 << ',' << y2 << endl;
        // cout << "Point finaux: " << x << ',' << y << endl;
    }
    

    // Limiter les valeurs pour éviter des positions aberrantes
    if (abs(x - planetePosX) > 1000 || abs(y - planetePosY) > 1000) {
        cerr << "Erreur : position calculée trop éloignée de la planète" << endl;
        return;
    }

    // Petite marge d'erreur
    double alpha = 0.001;
    x = x * (1 + alpha) - alpha * planetePosX;
    y = y * (1 + alpha) - alpha * planetePosY;

    j.setPosition(x,y);
    j.setVitesse(0,0);
    j.setAcceleration(0,0);
}

/* 
void Jeu:: testRegression()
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