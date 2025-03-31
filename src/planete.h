#ifndef PLANETE_H
#define PLANETE_H

enum Type{
    NORMALE,
    ETOILE,
    RADIOACTIVE,
    FIN
};

/**
    * @class Planete
    *
    * @brief Une classe pour créer des Planete avec leur position, masse, rayon et rayon d'attraction
    */
class Planete {

    private:
    /**
     * @param position : position de la planete
     * @param masse : masse de la planete
     * @param rayon : rayon de la planete
     * @param rayonAttraction : rayon d'attraction de la planete
     */
    float position[2];
    float masse;
    float rayon;
    float rayonAttraction;
    Type type;

    public:
    /**
    * @brief Constructeur de la classe Planete
    *
    * @param positionX : position en x de la planete
    * @param positionY : position en y de la planete
    * @param masse : masse de la planete
    * @param rayon : rayon de la planete
    * @param rayonAttraction : rayon à partir duquel est attiré vers la planète
    */
    Planete (float positionX,float positionY , float masse, float rayon, float rayonAttraction, Type type = NORMALE);

    /**
     * @brief Destructeur de la classe Planete
     */
    ~Planete();

    /**
     * @brief Getter de la position de la planete
     * @return Un tableau de deux réels qui représente la position X de la planète
     */
    const float* getPosition() const;
   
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
    Type getType()const;

    /**
     * @brief Fonction de test de régression de la classe Planète
     */
    static void testRegression();
};


#endif
