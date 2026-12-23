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
 * @brief One stage of the rocket: an engine, its propellant and its dry mass.
 *
 * The stage tracks its own state (see ::STG_STATUS) and burns propellant
 * while its engine is running.
 */
class Stage{
    public:
        /**
         * @brief Create a stage, with its engine off.
         * @param engine   The stage's engine (copied into the stage).
         * @param mass     Initial propellant mass [kg].
         * @param dry_mass Mass of the empty stage (structure and engine) [kg].
         */
        Stage(Engine engine, double mass, double dry_mass, double height);

        /**
         * @brief Advance the stage by one time step.
         *
         * While the engine is on, removes the propellant burned during @p dt,
         * and switches to ::NO_RESOURCES (engine stopped) when none is left.
         *
         * @param dt Time step [s].
         */
        void update(double dt);

        /**
         * @brief Ignite the stage's engine and switch to ::ENGINE_ON.
         *
         * Does nothing if the stage has no propellant left or is ::DECOUPLED.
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

        /**
         * @brief Current state of the stage.
         * @return One of ::STG_STATUS.
         */
        int getState();

        /**
         * @brief Thrust of the stage's engine.
         * @param p_atm Ambient pressure [Pa].
         * @return Thrust [N], or 0 when the stage is not ::ENGINE_ON.
         */
        double getThrust(double p_atm);

        /**
         * @brief Total mass of the stage.
         * @return Propellant left plus dry mass [kg].
         */
        double getMass();

        /**
         * @brief Propellant left in the stage.
         * @return Propellant mass [kg].
         */
        double getErgolLeft();

        /// @brief Separate the stage from the rocket (switch to ::DECOUPLED).
        void decouple();

        /**
         * @brief Set the throttle of the stage's engine.
         * @param x Throttle setting, clamped into [0.0, 1.0].
         */
        void setEngineThrottle(double x);

        double getEngineAngle() const;

        void setEngineAngle(double newAngle);

        double getHeight();

        double localCg();

        double localInertia();

    private:
        Engine engine;          ///< Engine of this stage.
        double initial_mass;    ///< Initial propellant mass [kg].
        double mass;            ///< Propellant left [kg].
        double dry_mass;        ///< Mass of the empty stage [kg].
        int state;              ///< Current state, one of ::STG_STATUS.
        double height;

        /**
         * @brief Change the current state of the stage.
         *
         * Switching to ::NO_RESOURCES also stops the engine.
         *
         * @param state New state, one of ::STG_STATUS.
         */
        void setStateTo(int state);


};
