#ifndef JOUEUR_H
#define JOUEUR_H

//Penser à faire la doc
class joueur{
private:
    float positionX;
    float poxitionY;
    float vitesseX;
    float vitesseY;
    float orientation;
    float masse;
    float rayon;
    //Oxygene moduleOxygene
public:
    joueur(/* args */);
    ~joueur();
    void setVitesse(float vitX, float vitY);
    void appliquerGravite();
};

#endif