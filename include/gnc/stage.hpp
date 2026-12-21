/**
 * @file stage.hpp
 * @brief Rocket stage model.
 */
#pragma once

#include "gnc/engine.hpp"

/// @brief Possible states of a stage.
enum STG_STATUS {
    ENGINE_ON,      ///< Engine running, propellant is being burned.
    ENGINE_OFF,     ///< Engine shut down.
    NO_RESOURCES,   ///< No propellant left: the engine cannot be restarted.
    DECOUPLED       ///< Stage separated from the rocket.
};

/**
 * @brief One stage of the rocket: an engine plus its mass.
 *
 * The stage tracks its own state (see ::STG_STATUS) and loses mass
 * while its engine is running.
 */
class Stage{
    public:
        /**
         * @brief Create a stage.
         * @param engine The stage's engine (copied into the stage).
         * @param mass   Initial mass of the stage [kg].
         */
        Stage(Engine engine, double mass, double dry_mass);

        /**
         * @brief Advance the stage by one step.
         *
         * While the engine is on, removes the burned propellant from the mass,
         * and switches to ::NO_RESOURCES when the mass reaches 0.
         */
        void update();

        /**
         * @brief Ignite the stage's engine and switch to ::ENGINE_ON.
         *
         * Does nothing if the stage has no propellant left.
         */
        void startEngine();

        /// @brief Shut the stage's engine down and switch to ::ENGINE_OFF.
        void stopEngine();

        /**
         * @brief Text description of the stage (mass and engine), one value per line.
         * @param numberTab Number of tabs used to indent each line.
         * @return The description.
         */
        std::string const toString(int numberTab = 0) const ;


    private:
        Engine engine;          ///< Engine of this stage.
        double initial_mass;    ///< Mass at creation [kg].
        double mass;            ///< Current mass [kg].
        double dry_mass;
        int state;              ///< Current state, one of ::STG_STATUS.

        /**
         * @brief Change the current state of the stage.
         * @param state New state, one of ::STG_STATUS.
         */
        void setStateTo(int state);


};
