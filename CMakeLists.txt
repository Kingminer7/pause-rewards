cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(QuestsinPauseMenu VERSION 1.7.0)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS src/*.cpp)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

set(EMERALD_SKIP_ACTIONS ON)
if (DEFINED ENV{EMERALD_GEODE_LIB})
    message(STATUS "Found Emerald: $ENV{EMERALD_GEODE_LIB}")
    add_subdirectory($ENV{EMERALD_GEODE_LIB} ${CMAKE_CURRENT_BINARY_DIR}/emerald)
else()
    message(STATUS "Fetching Emerald via CPM")
    CPMAddPackage("gh:kingminer7/emerald#32f0c16")
endif()

setup_geode_mod(${PROJECT_NAME})

target_link_libraries(${PROJECT_NAME} Emerald)
