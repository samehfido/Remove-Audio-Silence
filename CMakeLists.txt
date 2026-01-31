cmake_minimum_required(VERSION 3.20)
project(AutoJumper)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add the executable
add_executable(AutoJumper main.cpp)

# Add nlohmann/json header-only library
find_package(nlohmann_json 3.2.0 QUIET)
if(NOT nlohmann_json_FOUND)
    # If not found via find_package, include from current directory
    # You can download nlohmann/json from: https://github.com/nlohmann/json/releases
    # Extract and place json.hpp in include/nlohmann/
    target_include_directories(AutoJumper PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
endif()

target_link_libraries(AutoJumper nlohmann_json::nlohmann_json)

# Set output directory
set_target_properties(AutoJumper PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
