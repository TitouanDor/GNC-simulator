#include <cstdlib>
#include <iostream>
#include <gnc/rocket.hpp>

int main(int argc, char *argv[]){
    const std::string config_path = (argc > 1) ? argv[1] : GNC_DEFAULT_CONFIG;
    Rocket rocket = Rocket(config_path);
    std::cout << rocket.toString() << std::endl;

    std::cout << "Running simulation ..." << std::endl;
    double dt = 0.5;
    double time = 0;
    while(time < 6000){
        rocket.update(dt, 101325);
        std::cout << rocket.getStatus() << std::endl;
        std::cout << rocket.getSpeed() << std::endl;
        time += dt;
    }

    return EXIT_SUCCESS;
}