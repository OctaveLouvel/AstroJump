#include <iostream>
#include "planete.h"

class PlaneteDynamique : public Planete {
    private:
        float positionDepart[2];
        float positionArrivee[2];
    public:
        PlaneteDynamique(float positionDepart[], float positionArrivee[], float posX, float posY, float mas, float ray, float rayAtt, Type t);
        ~PlaneteDynamique();
        const float* getPositionDepart() const;
        const float* getPositionArrivee() const;
};
        