/**
 * @file engine.hpp
 * @brief Rocket engine model.
 */
#pragma once

#include <string>

/// Standard gravity [m/s²], used to convert between specific impulse and mass flow.
constexpr double G0 = 9.80665;

/**
 * @brief Model of a single rocket engine.
 *
 * The engine is defined by its vacuum performance (thrust and specific impulse)
 * and its nozzle exit area. It is commanded with start() / stop() and a throttle
 * setting between 0.0 (closed) and 1.0 (full open).
 */
class Engine{
    public:
        /**
         * @brief Create a shut-down engine with its throttle closed.
         * @param F_vac    Vacuum thrust at full throttle [N].
         * @param Isp_vac  Vacuum specific impulse [s].
         * @param A_nozzle Nozzle exit area [m²].
         */
        Engine(double F_vac, double Isp_vac, double A_nozzle, double maxAngle);

        /// @brief Destructor.
        ~Engine();

        /// @brief Ignite the engine.
        void start();

        /// @brief Shut the engine down.
        void stop();

        /**
         * @brief Tell whether the engine is running.
         * @return true while the engine is ignited.
         */
        bool isIgnited() const ;

        /**
         * @brief Propellant mass flow at the current throttle.
         *
         * @f$ \dot{m} = \frac{throttle \cdot F_{vac}}{Isp_{vac} \cdot g_0} @f$
         *
         * @return Mass flow [kg/s], or 0 when the engine is shut down.
         */
        double massFlow();

        /**
         * @brief Thrust at the current throttle and ambient pressure.
         *
         * @f$ F = throttle \cdot F_{vac} - p_{atm} \cdot A_{nozzle} @f$, never below 0.
         *
         * @param p_atm Ambient pressure [Pa] (0 in vacuum).
         * @return Thrust [N], or 0 when the engine is shut down.
         */
        double thrust(double p_atm);

        /**
         * @brief Effective specific impulse at the current throttle and ambient pressure.
         *
         * @f$ Isp = \frac{F}{\dot{m} \cdot g_0} @f$. Equal to Isp_vac in vacuum,
         * lower in the atmosphere.
         *
         * @param p_atm Ambient pressure [Pa] (0 in vacuum).
         * @return Specific impulse [s], or 0 when there is no mass flow.
         */
        double isp(double p_atm);

        /**
         * @brief Set the throttle.
         * @param new_throttle Throttle setting, clamped into [0.0, 1.0].
         */
        void setThrottle(double new_throttle);

        /**
         * @brief Text description of the engine (parameters and throttle), one value per line.
         * @param numberTab Number of tabs used to indent each line.
         * @return The description.
         */
        std::string const toString(int numberTab = 0) const ;

        double getAngle() const;

        void setAngle(double newAngle);

    private:
        double F_vac;     ///< Vacuum thrust at full throttle [N].
        double Isp_vac;   ///< Vacuum specific impulse [s].
        double A_nozzle;  ///< Nozzle exit area [m²].
        double throttle;  ///< Throttle setting, from 0.0 (closed) to 1.0 (full open).
        bool ignited;     ///< True while the engine is running.
        double maxAngleTuyere;
        double tuyereAngle;

        /// @brief Clamp the throttle into [0.0, 1.0].
        void checkThrottle();
};
