#include <gnc/engine.hpp>
#include <string>
#include <algorithm>

// Store the engine's vacuum performance and nozzle area.
// The engine starts shut down, with the throttle closed.
Engine::Engine(double F_vac, double Isp_vac, double A_nozzle) : F_vac(F_vac), Isp_vac(Isp_vac), A_nozzle(A_nozzle), throttle(0.0), ignited(false){
}

Engine::~Engine(){}

// Ignite the engine
void Engine::start(){
    this->ignited = true;
}

// Shut the engine down
void Engine::stop(){
    this->ignited = false;
}

// Return true while the engine is ignited
bool Engine::isIgnited() const {
    return this->ignited;
}

// Propellant mass flow [kg/s]: mdot = throttle * F_vac / (Isp_vac * g0)
double Engine::massFlow() {
    // A shut-down engine burns no propellant
    if(!this->isIgnited()){
        return 0.0;
    }

    this->checkThrottle();

    return this->throttle*this->F_vac/(this->Isp_vac*G0);
}

// Thrust at the current throttle and ambient pressure [N]:
// F = throttle * F_vac - p_atm * A_nozzle
// The ambient pressure pushing on the nozzle exit reduces the thrust
// compared to vacuum.
double Engine::thrust(double p_atm) {
    // A shut-down engine produces no thrust
    if(!this->isIgnited()){
        return 0.0;
    }

    this->checkThrottle();

    double thrust = this->throttle*this->F_vac-(p_atm*this->A_nozzle);

    return std::max(0.0, thrust);
}

// Effective specific impulse [s], computed from thrust and mass flow:
// Isp = F / (mdot * g0). Equal to Isp_vac when p_atm = 0.
// Returns 0 when there is no mass flow, which also avoids a division by zero.
double Engine::isp(double p_atm){
    double mdot = this->massFlow();
    return mdot > 0.0 ? this->thrust(p_atm)/(mdot*G0) : 0.0;
}

// Clamp the throttle into [0.0, 1.0]
void Engine::checkThrottle(){
    // Below 0: close the throttle
    if(this->throttle <= 0.0){
        this->throttle = 0.0;
    }

    // Above 1: limit to full open
    if(this->throttle > 1.0){
        this->throttle = 1.0;
    }
}

// Set the throttle, then clamp it into [0.0, 1.0]
void Engine::setThrottle(double new_throttle){
    this->throttle = new_throttle;
    this->checkThrottle();
}

std::string const Engine::toString(int numberTab) const {
    std::string tabs = "\n";
    for(int i = 0; i < numberTab; ++i){
        tabs += "\t";
    }
    std::string result = 
        tabs + "engine:" + 
        tabs + "\tF_vac: " + std::to_string(this->F_vac) + 
        tabs + "\tIsp_vac: " + std::to_string(this->Isp_vac) + 
        tabs + "\tA_nozzle: " + std::to_string(this->A_nozzle) + 
        tabs + "\tthrottle: " + std::to_string(this->throttle);

    return result;
}
