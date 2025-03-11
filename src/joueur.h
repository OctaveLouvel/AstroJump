#ifndef JOUEUR_H
#define JOUEUR_H

//Penser à faire la doc
class Joueur{
private:
    float position[2];
    float vitesse[2];
    float orientation;
    float masse;
    float rayon;
    //Oxygene moduleOxygene
public:
    Joueur(float pos[], float ori, float mas, float ray);
    ~Joueur();
    void seDeplacer(); // void Vitesse(args)
    void setPosition();
    void setOrientation(float angle);
    float getMasse();
    float getRayon();
};
 
#endif