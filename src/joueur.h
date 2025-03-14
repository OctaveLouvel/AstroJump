#ifndef JOUEUR_H
#define JOUEUR_H

//Penser à faire la doc
class Joueur{
private:
    float position[2];
    float vitesse[2];
    float acceleration[2];
    float orientation;
    float masse;
    float rayon;
    //Oxygene moduleOxygene
public:
    Joueur();
    ~Joueur();

    //muttateur
    void setPosition(float posX,float posY);
    void setVitesse(float vitX,float vitY);
    void setAcceleration(float accX,float accY);
    void setOrientation(float angle);
    //asseceur
    void getPosition(float pos[])const;
    void getVitesse(float vit[])const;
    void getAcceleration(float acc[])const;
    float getMasse()const;
    float getRayon()const;
};
 
#endif