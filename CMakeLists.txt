cmake_minimum_required(VERSION 3.15)

project(AirportFlightControl
    VERSION 1.0
    DESCRIPTION "Console-based airport flight scheduling system built on a custom templated sorted linked list"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(airport_flight_control src/AirportFlightControl.cpp)

if(MSVC)
    target_compile_options(airport_flight_control PRIVATE /W3 /permissive-)
else()
    target_compile_options(airport_flight_control PRIVATE -Wall -Wextra)
endif()

# The program reads `flights.txt` from its working directory,
# so copy the sample data next to the executable after every build.
add_custom_command(TARGET airport_flight_control POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/data/flights.txt
            $<TARGET_FILE_DIR:airport_flight_control>/flights.txt)
