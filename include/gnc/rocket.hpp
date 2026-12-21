/**
 * @file rocket.hpp
 * @brief Launch vehicle model.
 */
#pragma once
#include "gnc/stage.hpp"
#include <Eigen/Core>
#include <Eigen/Geometry>
#include <vector>

/**
 * @brief The launch vehicle: a list of stages built from a YAML configuration file.
 */
class Rocket{
    public:

        /**
         * @brief Build the rocket from the given YAML configuration file.
         * @param path_to_yaml Path to the configuration file.
         */
        Rocket(std::string path_to_yaml);

        /// @brief Destructor.
        ~Rocket();

        /**
         * @brief Text description of the rocket and all its stages.
         * @param numberTab Number of tabs used to indent each line.
         * @return The description.
         */
        std::string const toString(int numberTab = 0) const;

    private:
        /**
         * @brief Read the YAML file and create the stages.
         *
         * Creates one Stage per `stageN` entry, with N from 1 to `rocket.nbstage`.
         *
         * @param path Path to the configuration file.
         */
        void init_yaml(std::string path);

        std::vector<Stage> stages;  ///< Stages of the rocket, in order (first stage first).

};
