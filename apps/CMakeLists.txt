add_executable(
    gnc
    main.cpp
)

target_link_libraries(gnc PRIVATE gnc::core)