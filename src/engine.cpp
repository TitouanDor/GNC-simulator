#include <gnc/engine.hpp>

Engine::Engine(double F_vac, double Isp_vac, double A_exit) : F_vac(F_vac), Isp_vac(Isp_vac), A_exit(A_exit), throttle(0.0), ignited(false){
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

double Engine::massFlow() const {
    return this->throttle*this->F_vac/(this->Isp_vac*G0);
}

double Engine::thrust() {
    if(this->throttle <= 0.0){
        return 0.0;
    }

    if(this->throttle > 1.0){
        this->throttle = 1.0;
    }


    return this->throttle*this->F_vac*A_exit;
}

double Engine::isp(){
    double mdot = this->massFlow();
    return mdot > 0.0 ? this->thrust()/(mdot*G0) : 0.0;
}