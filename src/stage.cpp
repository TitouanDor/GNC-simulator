#include <Eigen/Core>
#include <gnc/stage.hpp>


Stage::Stage(Engine engine, double mass, double dry_mass) : engine(engine), initial_mass(mass), mass(mass),dry_mass(dry_mass), state(ENGINE_OFF) {}

void Stage::update(double dt){
    if(this->state == ENGINE_ON){
        this->mass = std::max(0.0,this->mass-this->engine.massFlow()*dt);
        
        if(this->mass <= 0.0){
            this->setStateTo(NO_RESOURCES);
        }
    }
}

void Stage::startEngine(){
    if(this->state == NO_RESOURCES || this->state == DECOUPLED || this->mass <= 0.0){
        return;
    }
    this->engine.start();
    if(this->engine.isIgnited()){
        this->setStateTo(ENGINE_ON);
    }
}

void Stage::stopEngine(){
    this->engine.stop();
    if(!this->engine.isIgnited()){
        this->setStateTo(ENGINE_OFF);
    }
}

void Stage::setStateTo(int state){
    this->state = state;
    if(state == NO_RESOURCES){
        this->engine.stop();
    }
}

std::string const Stage::toString(int numberTab) const {
    std::string tabs = "\n";
    for(int i = 0; i < numberTab; ++i){
        tabs += "\t";
    }
    std::string result = 
        tabs + "stage" + 
        tabs + "\tmass: " + std::to_string(this->mass) + 
        tabs + this->engine.toString(numberTab+1);

    return result;
}

int Stage::getState(){
    return this->state;
}

double Stage::getThrust(double p_atm){
    if(this->state == ENGINE_ON){
        return this->engine.thrust(p_atm);
    } else {
        return 0.0;
    }
    
}

double Stage::getMass(){
    return this->mass+this->dry_mass;
}

double Stage::getErgolLeft(){
    return this->mass;
}

void Stage::decouple(){
    this->setStateTo(DECOUPLED);
}

void Stage::setEngineThrottle(double x){
    this->engine.setThrottle(x);
}