/**
 * @file rocket.hpp
 * @brief Launch vehicle model.
 */
#pragma once
#include "gnc/stage.hpp"
#include <Eigen/Core>
#include <Eigen/Geometry>
#include <vector>

/**
 * @brief The launch vehicle: a list of stages built from a YAML configuration file.
 */
class Rocket{
    public:

        /**
         * @brief Build the rocket from the given YAML configuration file.
         * @param path_to_yaml Path to the configuration file.
         */
        Rocket(std::string path_to_yaml);

        /// @brief Destructor.
        ~Rocket();

        /**
         * @brief Text description of the rocket and all its stages.
         * @param numberTab Number of tabs used to indent each line.
         * @return The description.
         */
        std::string const toString(int numberTab = 0) const;

        /**
         * @brief Advance the simulation by one time step.
         *
         * Ignites the active stage if its engine is off. When the active stage runs
         * out of propellant, decouples it and ignites the next one (the last stage
         * is never decoupled). Then integrates thrust and gravity with an explicit
         * Euler step and keeps the rocket above the ground.
         *
         * @param dt    Time step [s].
         * @param p_atm Ambient pressure [Pa].
         */
        void update(const double dt, const double p_atm);

        /**
         * @brief Stage currently flying the rocket.
         * @return The first stage that is not ::DECOUPLED.
         */
        Stage& getActiveStage();

        /**
         * @brief Mass of the rocket.
         * @return Sum of the masses of all stages that are not ::DECOUPLED [kg].
         */
        double getTotalMass();

        /**
         * @brief Position of the rocket.
         * @return Position (x: horizontal, y: altitude) [m].
         */
        Eigen::Vector2d getPosition();

        /**
         * @brief Velocity of the rocket.
         * @return Velocity (x: horizontal, y: vertical) [m/s].
         */
        Eigen::Vector2d getSpeed();

        /**
         * @brief One-line summary of the flight: altitude and propellant left in the active stage.
         * @return The summary.
         */
        std::string getStatus();

        double getLeverArm();

        double getInertia();

    private:
        /**
         * @brief Read the YAML file and create the stages.
         *
         * Creates one Stage per `stageN` entry, with N from 1 to `rocket.nbstage`.
         *
         * @param path Path to the configuration file.
         */
        void init_yaml(std::string path);

        std::vector<Stage> stages;  ///< Stages of the rocket, in order (first stage first).

        Eigen::Vector2d position;   ///< Position (x: horizontal, y: altitude) [m].
        Eigen::Vector2d speed;      ///< Velocity (x: horizontal, y: vertical) [m/s].
        double angle;               ///< Thrust direction from the horizontal [rad] (pi/2 = straight up).
        double q;                   ///< Angular speed;

};
