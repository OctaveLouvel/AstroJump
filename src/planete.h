#ifndef PLANETE_H
#define PLANETE_H

enum Type
{
    NORMALE,
    ETOILE,
    RADIOACTIVE,
    FIN
};

/**
 * @class Planete
 *
 * @brief Une classe pour créer des Planetes
 */
class Planete
{
private:
    /**
     * @param position : position de la planete
     * @param vitesse : vitesse de la planete
     * @param acceleration : acceleration de la planete
     * @param masse : masse de la planete
     * @param rayon : rayon de la planete
     * @param rayonAttraction : rayon d'attraction de la planete
     * @param type : type de la planete (NORMALE, ETOILE, RADIOACTIVE)
     */
    float position[2];
    float vitesse[2];
    float acceleration[2];
    float masse;
    float rayon;
    float rayonAttraction;
    Type type;

public:
    /**
     * @brief Constructeur sans paramètre de la classe Planète
     */
    Planete();

    /**
     * @brief Constructeur de la classe Planete
     *
     * @param positionX : position en x de la planete
     * @param positionY : position en y de la planete
     * @param masse : masse de la planete
     * @param rayon : rayon de la planete
     * @param rayonAttraction : rayon à partir duquel est attiré vers la planète
     * @param type : type de la planete (NORMALE, ETOILE, RADIOACTIVE)
     * @param dynamique : si la planete est dynamique ou non
     */
    Planete(float positionX, float positionY, float masse, float rayon, float rayonAttraction,
            int type = 0, float vitesseX = 0.f, float vitesseY = 0.f, float accelerationX = 0.f, float accelerationY = 0.f);

    /**
     * @brief Destructeur de la classe Planete
     */
    virtual ~Planete();

    bool operator==(const Planete &autrePlanete) const;

    /**
     * @brief Getter de la position de la planete
     * @return Un tableau de deux réels qui représente la position de la planète
     */
    const float *getPosition() const;

    /**
     * @brief Getter de la vitesse de la planete
     * @return Un tableau de deux réels qui représente la vitesse de la planète
     */
    const float *getVitesse() const;

    /**
     * @brief Getter de l'acceleration de la planete
     * @return Un tableau de deux réels qui représente l'acceleration de la planète
     */
    const float *getAcceleration() const;

    /**
     * @brief Getter de la masse de la planete
     * @return Un réel qui représente la masse de la planète
     */
    float getMasse() const;

    /**
     * @brief Getter du rayon de la planete
     * @return Un réel qui représente le rayon de la planète
     */
    float getRayon() const;

    /**
     * @brief Getter du rayon d'attraction de la planete
     * @return Un réel qui représente le rayon d'attraction de la planète
     */
    float getRayonAttraction() const;

    /**
     * @brief Getter du type de la planete
     * @return Un entier qui représente le type de la planète
     */
    Type getType() const;

    /**
     * @brief Getter de la dynamique de la planete
     * @return Un booléen qui représente si la planète est dynamique ou non
     SUPPRIMERRRRRRRRRRRRRRRRRRRRR
     */
    bool getDynamique() const;

    /**
     * @brief Met a jour la position de la planète en fonction de sa vitesse et de son acceleration
     * @param deltatime : le temps écoulé depuis la dernière mise à jour
     */
    void updatePos(float deltatime);

    /**
     * @brief Setter de la position de la planete
     * @param posX : position en x de la planete
     * @param posY : position en y de la planete
     */
    void setPosition(float posX, float posY);

    /**
     * @brief Fonction de test de régression de la classe Planète
     */
    static void testRegression();
};

#endif
