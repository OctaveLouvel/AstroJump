#ifndef OXYGENE_H
#define OXYGENE_H

#include <chrono>

/**
 * @class Oxygene
 *
 * @brief Une classe pour gérer l'oxygène
 */
class Oxygene{

    private: 
    std::chrono::time_point<std::chrono::system_clock> StartTime;
    std::chrono::time_point<std::chrono::system_clock> EndTime;
    bool Running = false;

    public: 

        Oxygene ();

        ~Oxygene();
        
        void start();

        void stop();

        bool perdu(std::chrono::duration<double> duree);

};

#endif