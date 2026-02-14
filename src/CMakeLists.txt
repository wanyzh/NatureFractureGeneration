file(GLOB_RECURSE SRC_DIR_LIST "*.cpp" "*.c")

add_library(NatureFractureGeneration SHARED ${SRC_DIR_LIST})

target_include_directories(NatureFractureGeneration
	PUBLIC ${CMAKE_SOURCE_DIR}/include
    PUBLIC ${CMAKE_SOURCE_DIR}/common
    PUBLIC ${CMAKE_SOURCE_DIR}/common/eigen-3.4.0
)

# Set export macro
target_compile_definitions(NatureFractureGeneration PRIVATE 
    $<$<BOOL:${WIN32}>:NATURE_FRACS_LIBRARY_EXPORTS>
)

# Set output directory
set_target_properties(NatureFractureGeneration PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

install(TARGETS NatureFractureGeneration
RUNTIME DESTINATION bin
LIBRARY DESTINATION bin
ARCHIVE DESTINATION lib/static
)
