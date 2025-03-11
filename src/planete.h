#ifndef PLANETE_H
#define PLANETE_H

class Planete {
    /**
    * @class Planete
    *
    * @brief Une classe pour créer des Planete avec leur position, masse, rayon et rayon d'attraction
    */

    private:
    /**
     * @param positionX : position en x de la planete
     * @param positionY : position en y de la planete
     * @param masse : masse de la planete
     * @param rayon : rayon de la planete
     * @param rayonAttraction : rayon d'attraction de la planete
     */
    float positionX;
    float positionY;
    float masse;
    float rayon;
    float rayonAttraction;

    public:
    /**
    * @brief Constructeur de la classe Planete
    *
    * @param positionX : position en x de la planete
    * @param positionY : position en y de la planete
    * @param masse : masse de la planete
    * @param rayon : rayon de la planete
    * @param rayonAttraction : rayon
    */
    Planete (float positionX, float positionY, float masse, float rayon, float rayonAttraction);

    /**
     * @brief Destructeur de la classe Planete
     */
    ~Planete();

    /**
     * @brief Getter de la position en x de la planete
     * @return Un réel qui représente la position X de la planète
     */
    float getPositionX();

    /**
     * @brief Getter de la position en y de la planete
     * @return Un réel qui représente la position Y de la planète
     */
    float getPositionY();

    /**
     * @brief Getter de la masse de la planete
     * @return Un réel qui représente la masse de la planète
     */
    float getMasse();

    /**
     * @brief Getter du rayon de la planete
     * @return Un réel qui représente le rayon de la planète
     */
    float getRayon();

    /**
     * @brief Getter du rayon d'attraction de la planete
     * @return Un réel qui représente le rayon d'attraction de la planète
     */
    float getRayonAttraction();
}


#endif