#include <Eigen/Core>
#include <gnc/stage.hpp>


Stage::Stage(Engine engine, double mass, double dry_mass) : engine(engine), initial_mass(mass), mass(mass),dry_mass(dry_mass), state(ENGINE_OFF) {}

void Stage::update(){
    if(this->state == ENGINE_ON){
        if(this->state != NO_RESOURCES){
            this->mass -= this->engine.massFlow();
        }

        if(this->mass <= 0.0){
            this->setStateTo(NO_RESOURCES);
        }
    }
}

void Stage::startEngine(){
    if(this->state == NO_RESOURCES){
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