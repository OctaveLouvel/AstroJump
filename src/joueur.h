#ifndef JOUEUR_H
#define JOUEUR_H

/**
* @class Joueur
*
* @brief Une classe pour créer un joeur
*/
class Joueur{
private:
    /**
    * @param position : position du joueur
    * @param vitesse : vitesse du joueur
    * @param acceleration : acceleration du joueur
    * @param orientation : orientation du joueur
    * @param masse : masse du joueur
    * @param rayon : rayon du joueur
    */
    float position[2];
    float vitesse[2];
    float acceleration[2];
    float orientation;
    float masse;
    float rayon;
    //Oxygene moduleOxygene

public:
    /**
     * @brief Constructeur de la classe Joueur
     * 
     * @param mas : masse du joueur (par défaut 1)
     * @param ray : rayon du joueur (par défaut 1)
     */
    Joueur(float mas, float ray);
    /**
     * @brief Destructeur de la classe Joueur
     */
    ~Joueur();

    /**
     * @brief Setter de la position du joueur
     * 
     * @param posX : position en x
     * @param posY : position en y
     */
    void setPosition(float posX, float posY); 

    /**
     * @brief Setter de la vitesse du joueur
     * 
     * @param vitX : vitesse en x
     * @param vitY : vitesse en y
     */
    void setVitesse(float vitX, float vitY);
    
    /**
     * @brief Setter de l'acceleration du joueur
     * 
     * @param accX : acceleration en x
     * @param accY : acceleration en y
     */
    void setAcceleration(float accX, float accY);

    /**
     * @brief Setter de l'orientation du joueur
     * 
     * @param angle : orientation du joueur
     */
    void setOrientation(float angle);

    /**
     * @brief Getter de la position du joueur
     * 
     * @return Un tableau de deux réels qui représente la position du joueur
     */
    float* getPosition();

    /**
     * @brief Getter de la vitesse du joueur
     * 
     * @return Un tableau de deux réels qui représente la vitesse du joueur
     */
    float* getVitesse();

    /**
     * @brief Getter de l'acceleration du joueur
     * 
     * @return Un tableau de deux réels qui représente l'acceleration du joueur
     */
    float* getAcceleration();

    /**
     * @brief Getter de la masse du joueur
     * 
     * @return Un réel qui représente la masse du joueur
     */
    float getMasse() const;

    /**
     * @brief Getter du rayon du joueur
     * 
     * @return Un réel qui représente le rayon du joueur
     */
    float getRayon() const;

    /**
     * @brief Fonction de test de régression de la classe Joueur
     */
    static void testRegressionJoueur();

};
 
#endif