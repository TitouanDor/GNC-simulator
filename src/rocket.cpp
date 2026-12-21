#include "gnc/rocket.hpp"
#include <string>
#include <vector>
#include <yaml-cpp/yaml.h>

Rocket::Rocket(std::string path_to_yaml){
    this->init_yaml(path_to_yaml);
}
Rocket::~Rocket(){

}

void Rocket::init_yaml(std::string path){
    YAML::Node cfg = YAML::LoadFile(path);
    int nbStage = cfg["rocket"]["nbstage"].as<int>();
    this->stages.clear();
    this->stages.reserve(nbStage);
    std::string stage;
    double mass,dry_mass,F_vac,Isp_vac,A_nozzle;
    for(int i = 0; i < nbStage; ++i){
        stage = "stage" + std::to_string(i + 1); // stages are numbered from 1 in the YAML
        mass = cfg["rocket"][stage]["mass"].as<double>();
        dry_mass = cfg["rocket"][stage]["dry_mass"].as<double>();
        F_vac = cfg["rocket"][stage]["engine"]["F_vac"].as<double>();
        Isp_vac = cfg["rocket"][stage]["engine"]["Isp_vac"].as<double>();
        A_nozzle = cfg["rocket"][stage]["engine"]["A_nozzle"].as<double>();
        this->stages.emplace_back(Engine(F_vac,Isp_vac,A_nozzle), mass, dry_mass);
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