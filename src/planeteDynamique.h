#include <iostream>
#include "planete.h"

/**
 * @class Planete dynamique
 *  
 * @brief Classe fille de Planete qui leur permet de bouger récursivement 
 * */
class PlaneteDynamique : public Planete {
    private:
        float positionDepart[2];
        float positionArrivee[2];
        float vitesse;
        double tmp;

    public:
        PlaneteDynamique(float posDepartX, float posDepartY, float posArriveeX, float posArriveeY, float vitesse, float posX, float posY, float mas, float ray, float rayAtt, Type t);
        ~PlaneteDynamique();
        const float* getPositionDepart() const;
        const float* getPositionArrivee() const;
        const float getVitesse() const;

        void setPositionDepart(float posX, float posY);
        void setPositionArrivee(float posX, float posY);

        void setPosition(float posX, float posY);
        void setTemps(float t);
        float getTemps() const;
        void AvancerTemps(float deltatime);
};
        