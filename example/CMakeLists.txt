add_executable(NatureFractureExample main.cpp)

target_link_libraries(NatureFractureExample PRIVATE NatureFractureGeneration)

# Set output directory (Optional, but good for consistency)
set_target_properties(NatureFractureExample PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
