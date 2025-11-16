cmake_minimum_required(VERSION 3.16)
project(RestaurantReservationSystem VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler-specific options
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/DateTime.cpp
    src/Customer.cpp
    src/Table.cpp
    src/Reservation.cpp
    src/Restaurant.cpp
    src/Menu.cpp
    src/RestaurantLicense.cpp
    src/main.cpp
)

# Header files (for IDE support)
set(HEADERS
    include/DateTime.h
    include/Customer.h
    include/Table.h
    include/Reservation.h
    include/Restaurant.h
    include/Menu.h
    include/BadExamples.h
    include/RestaurantLicense.h
)

# Create executable
add_executable(restaurant_system ${SOURCES} ${HEADERS})

# Set target properties
set_target_properties(restaurant_system PROPERTIES
    OUTPUT_NAME "restaurant_reservation_system"
    DEBUG_POSTFIX "_debug"
)

# Enable debug information for debug builds
target_compile_definitions(restaurant_system PRIVATE
    $<$<CONFIG:Debug>:DEBUG>
    $<$<CONFIG:Release>:NDEBUG>
)

# Platform-specific settings
if(WIN32)
    # Windows-specific settings
    target_compile_definitions(restaurant_system PRIVATE WIN32_LEAN_AND_MEAN)
endif()

# Installation (optional)
install(TARGETS restaurant_system
    RUNTIME DESTINATION bin
)

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")

# Custom targets for development
add_custom_target(run
    COMMAND restaurant_system
    DEPENDS restaurant_system
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running Restaurant Reservation System"
)

add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}
    COMMENT "Removing all build files"
)