cmake_minimum_required(VERSION 3.14)
project(GNC LANGUAGES CXX)

#To stop from creating the build into the source code
if(PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "Cannot use the source dir to create the build")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#Depedences
find_package(Eigen3 REQUIRED NO_MODULE)
find_package(yaml-cpp REQUIRED)

add_subdirectory(src)
add_subdirectory(apps)