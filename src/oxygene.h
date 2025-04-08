#ifndef OXYGENE_H
#define OXYGENE_H

#include <chrono>

/**
 * @class Oxygene
 *
 * @brief Une classe pour gérer l'oxygène 
 */
class Oxygene{
    /**
     * @param StartTime : le temps de début
     * @param EndTime : le temps de fin
     * @param TempsTotal : le niveau d'oxygène total
     * @param TempsRestant : le niveau d'oxygène restant
     */
    private: 
    std::chrono::time_point<std::chrono::steady_clock> StartTime;
    std::chrono::time_point<std::chrono::steady_clock> EndTime;
    std::chrono::duration<double> TempsTotal;
    std::chrono::duration<double> TempsRestant;

    public: 

        /**
         * @brief Constructeur de la classe Oxygene
         */
        Oxygene ();

        /**
         * @brief Destructeur de la classe Oxygene
         */
        ~Oxygene();

        /**
         * @return Le temps restant de l'oxygène
         */
        std::chrono::duration<double> getTempsRestant();
        
        /**
         * @brief Permet de changer le temps restant de l'oxygène
         * 
         * @param duree : nouvelle durée de l'oxygène
         */
        void setTempsRestant(std::chrono::duration<double> duree);

        /**
         * @return Un temps qui correspond au niveau total de l'oxygène
         */
        std::chrono::duration<double> getTempsTotal();

        /**
         * @brief Permet de démarrer le timer
         */
        void start(int temps);

        /**
         * @brief Permet d'arrêter le timer
         */
        void stop();

        /**
         * @brief Permet de savoir si le joueur a perdu et de mettre a jour le temps restant
         * 
         * @return true si le joueur a perdu, false sinon
         */
        bool perdu();

        /**
         * @brief Fonction de test de régression de la classe Oxygene
         */
        static void testRegression();
};

#endif