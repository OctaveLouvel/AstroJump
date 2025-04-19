#ifndef JOUEUR_H
#define JOUEUR_H
#include "oxygene.h"
#include <vector>
#include "planete.h"
#include <math.h>

enum OuEstJoueur
{
    SUR_PLANETE,
    DANS_ATTRACTION,
    DANS_ESPACE
};

/**
 * @class Joueur
 *
 * @brief Une classe pour créer un joueur
 */
class Joueur
{
private:
    /**
     * @param position : position du joueur
     * @param lastPosition : La postion juste précédente du joueur
     * @param vitesse : vitesse du joueur
     * @param acceleration : acceleration du joueur
     * @param orientation : orientation du joueur
     * @param masse : masse du joueur
     * @param rayon : rayon du joueur
     */
    float position[2];
    float lastPosition[2];
    float vitesse[2];
    float acceleration[2];
    float orientation;
    float masse;
    float rayon;
    bool firstTimeOnPlanet;
    Oxygene oxygene;
    bool jetPackActive;
    /**
     * @param situation : situation du joueur
     * @param pProche : tableau de planete proche
     */
    OuEstJoueur situation;
    vector<Planete *> pProche;

public:
    /**
     * @brief Constructeur de la classe Joueur
     *
     * @param mas : masse du joueur (par défaut 1)
     * @param ray : rayon du joueur (par défaut 1)
     */
    Joueur(float mas = 100, float ray = 20);
    /**
     * @brief Destructeur de la classe Joueur
     */
    ~Joueur();

    /**
     * @param posX : nouvelle position en x
     * @param posY : nouvelle position en y
     */
    void setPosition(float posX, float posY);

    /**
     * @param vitX : nouvelle vitesse en x
     * @param vitY : nouvelle vitesse en y
     */
    void setVitesse(float vitX, float vitY);

    /**
     * @param accX : nouvelle acceleration en x
     * @param accY : nouvelle acceleration en y
     */
    void setAcceleration(float accX, float accY);

    /**
     * @param angle : nouvelle orientation du joueur
     */
    void setOrientation(float angle);

    /**
     * @param sit : nouvelle situation du joueur
     */
    void setSituation(OuEstJoueur sit);

    /**
     * @brief Utilisée dans les calculs pour l'intersection
     */
    void setLastPosition(float posX, float posY);

    /**
     * @brief Rempli le tableau de planete proche
     * @param p : tableau de planete proche
     */
    void setPlaneteProche(Planete &p);

    /**
     * @brief Vide le tableau de planete proche
     */
    void clearPlaneteProche();

    /**
     * @return Un tableau de deux réels qui représente la position du joueur
     */
    const float *getPosition() const;

    /**
     * @brief update la position du joueur
     */
    void updatePos(float deltatime);

    /**
     * @brief Donne une impulsion au joueur selon un angle et avec une certaine force
     *
     * @param orientation : entre 0 et 2pi en radian
     * @param intensite : entre 0 et 10
     */
    void impulsion(float orientation, float intensite);

    /**
     * @return Un tableau de deux réels qui représente la vitesse du joueur
     */
    const float *getVitesse() const;

    /**
     * @return Un tableau de deux réels qui représente l'acceleration du joueur
     */
    const float *getAcceleration() const;

    /**
     * @return Un réel qui représente la masse du joueur
     */
    float getMasse() const;

    /**
     * @return Un réel qui représente le rayon du joueur
     */
    float getRayon() const;

    /**
     * @return La situation du joueur
     */
    OuEstJoueur getSituation() const;

    bool getFirstTimeOnPlanet() const;

    void setFirstTimeOnPlanet(bool value);

    /**
     * @brief Permet de récuperer la postion précedente du joueur
     */
    const float *getLastPosition() const;

    /**
     * @brief Permet de récuperer l'oxygene du joueur
     */
    Oxygene &getOxygene();

    /**
     * @brief Permet de récuperer le tableau de planete proche du joueur
     * @return Un tableau de pointeur vers des planetes
     */
    vector<Planete *> getPlaneteProche() const;

    bool getJetpackActive() const;

    void setJetpackActive(bool etat);

    /**
     * @brief Permet de diminuer l'oxygene lorsque l'utilisateur utilise son JetPack et de donner une impulsion
     */
    void JetPack(float directionX, float directionY);

    /**
     * @brief Fonction de test de régression de la classe Joueur
     */
    static void testRegression();
};

#endif