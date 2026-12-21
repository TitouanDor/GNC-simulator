#pragma once

// Standard gravity [m/s²], used to convert between specific impulse and mass flow
constexpr double G0 = 9.80665;

// Model of a single rocket engine.
// The engine is defined by its vacuum performance (thrust and specific impulse)
// and its nozzle exit area. It is commanded with start()/stop() and a throttle
// setting between 0.0 (closed) and 1.0 (full open).
class Engine{
    public:
        // Create a shut-down engine with its throttle closed.
        //   F_vac   : vacuum thrust at full throttle [N]
        //   Isp_vac : vacuum specific impulse [s]
        //   A_nozzle  : nozzle exit area [m²]
        Engine(double F_vac, double Isp_vac, double A_nozzle);
        ~Engine();

        // Ignite the engine
        void start();

        // Shut the engine down
        void stop();

        // Return true while the engine is ignited
        bool isIgnited() const ;

        // Propellant mass flow at the current throttle [kg/s].
        // Returns 0 when the engine is shut down.
        double massFlow();

        // Thrust at the current throttle and ambient pressure [N].
        // Returns 0 when the engine is shut down.
        //   p_atm : ambient pressure [Pa] (0 in vacuum)
        double thrust(double p_atm);

        // Effective specific impulse at the current throttle and ambient pressure [s].
        // Equal to Isp_vac in vacuum, lower in the atmosphere.
        // Returns 0 when there is no mass flow.
        //   p_atm : ambient pressure [Pa] (0 in vacuum)
        double isp(double p_atm);

        // Set the throttle. Values outside [0.0, 1.0] are clamped into that range.
        void setThrottle(double new_throttle);

    private:
        double F_vac;     // Vacuum thrust at full throttle [N]
        double Isp_vac;   // Vacuum specific impulse [s]
        double A_nozzle;  // Nozzle exit area [m²]
        double throttle;  // Throttle setting, from 0.0 (closed) to 1.0 (full open)
        bool ignited;     // True while the engine is running

        // Clamp the throttle into [0.0, 1.0]
        void checkThrottle();
};
