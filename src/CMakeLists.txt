add_library(
    gnc_core
    rocket.cpp
    stage.cpp
    engine.cpp
    )

add_library(gnc::core ALIAS gnc_core)

target_include_directories(
    gnc_core
    PUBLIC ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(gnc_core 
    PUBLIC Eigen3::Eigen
    PRIVATE yaml-cpp::yaml-cpp
    )

target_compile_options(gnc_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:-W4>
)