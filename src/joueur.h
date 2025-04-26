#ifndef JOUEUR_H
#define JOUEUR_H
#include "oxygene.h"
#include <vector>
#include "planete.h"
#include <math.h>

/**
 * @enum OuEstJoueur Enumération pour la situation du joueur (SUR_PLANETE, DANS_ATTRACTION, DANS_ESPACE)
 */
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
     * @param lastPosition : La postion précédente du joueur
     * @param vitesse : vitesse du joueur
     * @param acceleration : acceleration du joueur
     * @param orientation : orientation du joueur
     * @param masse : masse du joueur
     * @param rayon : rayon du joueur
     * @param firstTimOnPlanet : booléen a vrai si c'est la première fois que le joueur se pose sur la planète
     * @param oxygene : oxygene du joueur
     * @param jetPack : booléen a vrai si le jetPack peut etre utilisé 
     * @param situation : situation du joueur
     * @param pProche : tableau des planetes proches du joueur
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
    bool jetPackActif;
    OuEstJoueur situation;
    vector<Planete *> pProche;

public:
    /**
     * @brief Constructeur de la classe Joueur
     *
     * @param mas : masse du joueur (par défaut 100)
     * @param ray : rayon du joueur (par défaut 20)
     */
    Joueur(float mas = 100, float ray = 20);

    /**
     * @brief Destructeur de la classe Joueur
     */
    ~Joueur();

    /**
     * @brief Met a jour la position du joueur
     * @param posX : nouvelle position en x
     * @param posY : nouvelle position en y
     */
    void setPosition(const float &posX, const float &posY);

    /**
     * @brief Met a jour la vitesse du joueur
     * @param vitX : nouvelle vitesse en x
     * @param vitY : nouvelle vitesse en y
     */
    void setVitesse(const float &vitX, const float &vitY);

    /**
     * @brief Met a jour l'acceleration du joueur
     * @param accX : nouvelle acceleration en x
     * @param accY : nouvelle acceleration en y
     */
    void setAcceleration(const float &accX, const float &accY);

    /**
     * @brief Met a jour l'orientation du joueur
     * @param angle : nouvelle orientation du joueur
     */
    void setOrientation(const float &angle);

    /**
     * @brief Met a jour la situation du joueur
     * @param situation : nouvelle situation du joueur
     */
    void setSituation(const OuEstJoueur &situation);

    /**
     * @brief Met a jour la derniere position du joueur
     */
    void setLastPosition(const float &posX, const float &posY);

    /**
     * @brief Rempli le tableau de planete proche
     * @param p : Une référence sur une planète proche du joueur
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

    /**
     * @return Un booléen
     */
    bool getFirstTimeOnPlanet() const;

    /**
     * @brief Met a jour FirstTimeOnPlanet
     * @param value : nouvelle valeur booléenne de FirstTimeOnPlanet
     */
    void setFirstTimeOnPlanet(const bool &value);

    /**
     * @return La postion précedente du joueur
     */
    const float *getLastPosition() const;

    /**
     * @return L'oxygene du joueur
     */
    Oxygene &getOxygene();

    /**
     * @brief Permet de récuperer le tableau de planete proche du joueur
     * @return Un tableau de pointeur vers des planetes
     */
    vector<Planete *> getPlaneteProche() const;

    /**
     * @return Si le jetPack est activé
     */
    bool getJetpackActive() const;

    /**
     * @brief Met a jour si le jetPack est activé
     * @param etat : Etat du jetPack (activé ou désactivé)
     */
    void setJetpackActive(const bool &etat);

    /**
     * @return Si le jetPack est actif
     */
    bool getJetpackActif() const;

    /**
     * @brief Met a jour si le jetPack est actif
     * @param etat : Etat du jetPack (actif ou non)
     */
    void setJetpackActif(bool etat);

    /**
     * @brief Permet de diminuer l'oxygene lorsque l'utilisateur utilise son JetPack et de donner une impulsion
     */
    void JetPack(float directionX, float directionY);

    /**
     * @brief Met a jour la position du joueur
     * @param deltatime : Temps depuis la dernière mise a jour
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
     * @brief Fonction de test de régression de la classe Joueur
     */
    static void testRegression();
};

#endif