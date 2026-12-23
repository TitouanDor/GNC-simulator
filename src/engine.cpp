#include <gnc/engine.hpp>
#include <string>
#include <algorithm>
#include <Eigen/Core>
#include <string>
#include <yaml-cpp/yaml.h>

Engine::Engine(double F_vac, double Isp_vac, double A_nozzle, double maxAngle) : F_vac(F_vac), Isp_vac(Isp_vac), A_nozzle(A_nozzle), throttle(0.0), ignited(false), maxAngleTuyere(maxAngle), tuyereAngle(0.0){
}

Engine::~Engine(){}

void Engine::start(){
    this->ignited = true;
}

void Engine::stop(){
    this->ignited = false;
}

bool Engine::isIgnited() const {
    return this->ignited;
}

double Engine::massFlow() {
    // A shut-down engine burns no propellant
    if(!this->isIgnited()){
        return 0.0;
    }

    this->checkThrottle();

    return this->throttle*this->F_vac/(this->Isp_vac*G0);
}

double Engine::thrust(double p_atm) {
    // A shut-down engine produces no thrust
    if(!this->isIgnited()){
        return 0.0;
    }

    this->checkThrottle();

    double thrust = this->throttle*this->F_vac-(p_atm*this->A_nozzle);

    return std::max(0.0, thrust);
}

double Engine::isp(double p_atm){
    double mdot = this->massFlow();
    return mdot > 0.0 ? this->thrust(p_atm)/(mdot*G0) : 0.0;
}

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

double Engine::getAngle() const {
    return this->tuyereAngle;
}

void Engine::setAngle(double newAngle){
    if(newAngle < -this->maxAngleTuyere){
        newAngle = -this->maxAngleTuyere;
    } else if (newAngle > this->maxAngleTuyere) {
        newAngle = this->maxAngleTuyere;
    }

    this->tuyereAngle = newAngle;
}
