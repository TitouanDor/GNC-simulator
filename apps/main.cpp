#include <cstdlib>
#include <iostream>
#include <gnc/rocket.hpp>

int main(int argc, char *argv[]){
    const std::string config_path = (argc > 1) ? argv[1] : GNC_DEFAULT_CONFIG;
    std::cout << "Hello world" << std::endl;
    Rocket rocket = Rocket(config_path);
    std::cout << rocket.toString() << std::endl;

    return EXIT_SUCCESS;
}