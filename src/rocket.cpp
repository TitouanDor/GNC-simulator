#include "gnc/rocket.hpp"
#include "gnc/stage.hpp"
#include <Eigen/Core>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>
#include <yaml-cpp/yaml.h>

Rocket::Rocket(std::string path_to_yaml) : angle(M_PI/2.0), q(0.0) {
    this->init_yaml(path_to_yaml);
    this->position = Eigen::Vector2d::Zero();
    this->speed = Eigen::Vector2d::Zero();
}

Rocket::~Rocket(){}

void Rocket::init_yaml(std::string path){
    YAML::Node cfg = YAML::LoadFile(path);
    int nbStage = cfg["rocket"]["nbstage"].as<int>();
    if(nbStage <= 0){
        throw std::invalid_argument("Need to have at least 1 stage");
    }
    this->stages.clear();
    this->stages.reserve(nbStage);
    std::string stage;
    double mass,dry_mass,F_vac,Isp_vac,A_nozzle,maxAngle,height;
    for(int i = 0; i < nbStage; ++i){
        stage = "stage" + std::to_string(i + 1); // stages are numbered from 1 in the YAML
        mass = cfg["rocket"][stage]["mass"].as<double>();
        dry_mass = cfg["rocket"][stage]["dry_mass"].as<double>();
        height = cfg["rocket"][stage]["height"].as<double>();
        F_vac = cfg["rocket"][stage]["engine"]["F_vac"].as<double>();
        Isp_vac = cfg["rocket"][stage]["engine"]["Isp_vac"].as<double>();
        A_nozzle = cfg["rocket"][stage]["engine"]["A_nozzle"].as<double>();
        maxAngle = cfg["rocket"][stage]["engine"]["MaxAngle"].as<double>();
        this->stages.emplace_back(Engine(F_vac,Isp_vac,A_nozzle, maxAngle), mass, dry_mass, height);
    }
}

std::string const Rocket::toString(int numberTab) const {
    std::string tabs = "";
    for(int i = 0; i < numberTab; ++i){
        tabs += "\t";
    }
    std::string result = tabs + "rocket\n";

    for(size_t i = 0; i < this->stages.size();++i){
        result+= this->stages[i].toString(numberTab+1);
    }

    return result;
}

void Rocket::update(const double dt, const double p_atm){
    Stage& active = this->getActiveStage();
    if(active.getState() == ENGINE_OFF){
        active.startEngine();
        active.setEngineThrottle(1.0);
    } else if(active.getState() == NO_RESOURCES && &active != &stages.back()){
        active.decouple();
        Stage& active = this->getActiveStage();
        active.startEngine();
        active.setEngineThrottle(1.0);
    }
    double alt = this->position[1];
    (void)alt;
    double thrust = active.getThrust(p_atm);
    double mass = this->getTotalMass();

    double engineAngle = active.getEngineAngle();

    this->q += (-thrust*this->getLeverArm()*sin(engineAngle))*dt/this->getInertia();

    this->angle += this->q*dt;

    Eigen::Vector2d F_thrust(cos(this->angle+engineAngle) * thrust, sin(this->angle+engineAngle) * thrust);
    Eigen::Vector2d F_gravity(0.0, -mass * G0);
    Eigen::Vector2d F = F_thrust + F_gravity;
    this->speed += (F/mass)*dt;
    this->position += this->speed*dt;
    if(this->position[1] <= 0){
        this->position[1] = 0;
        this->speed.setZero();
    }
    active.update(dt);
}

Stage& Rocket::getActiveStage(){
    for(size_t i = 0; i < this->stages.size(); ++i){
        if(this->stages[i].getState() != DECOUPLED){
            return this->stages[i];
        }
    }
    return this->stages[0];
}

double Rocket::getTotalMass(){
    double result = 0;
    for(size_t i = 0; i < this->stages.size(); ++i){
        if(this->stages[i].getState() != DECOUPLED){
            result += this->stages[i].getMass();
        }
    }
    return result;
}

Eigen::Vector2d Rocket::getPosition(){
    return this->position;
}

Eigen::Vector2d Rocket::getSpeed(){
    return this->speed;
}

std::string Rocket::getStatus(){
    Stage& s = this->getActiveStage();
    std::string result = "Alt : " + std::to_string(this->position[1]) +
    "|Ergol left : " + std::to_string(s.getErgolLeft());


    return result;
}

double Rocket::getLeverArm(){
    double totalMass = 0.0;
    double moment = 0.0;
    double totalHeight = 0.0;

    for(size_t i = 0; i < this->stages.size(); ++i){
        if(this->stages[i].getState() != DECOUPLED){
            totalMass += this->stages[i].getMass();
            moment += this->stages[i].getMass() * (totalHeight + this->stages[i].localCg());
            totalHeight += this->stages[i].getHeight();
        }
    }
    return moment/totalMass;
}

double Rocket::getInertia(){
    double cg = this->getLeverArm();
    double inertia = 0.0;
    double base = 0.0;
    for(size_t i = 0; i < this->stages.size(); ++i){
        if(this->stages[i].getState() != DECOUPLED){
            const double d = base + this->stages[i].localCg() - cg;
            inertia += this->stages[i].localInertia() + this->stages[i].getMass() * d * d;
            base += this->stages[i].getHeight();
        }
    }
    return inertia;
}