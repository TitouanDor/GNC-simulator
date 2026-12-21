add_executable(
    gnc
    main.cpp
)

target_compile_definitions(gnc PRIVATE
  GNC_DEFAULT_CONFIG="${PROJECT_SOURCE_DIR}/config/config.yaml"
)

target_link_libraries(gnc PRIVATE gnc::core)