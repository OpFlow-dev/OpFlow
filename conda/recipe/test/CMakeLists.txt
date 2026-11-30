cmake_minimum_required(VERSION 3.20)
if(CMAKE_HOST_APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "13.3" CACHE STRING "Minimum macOS version for the installed consumer")
endif()
project(opflow_consumer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED OPFLOW_EXPECTED_VERSION OR OPFLOW_EXPECTED_VERSION STREQUAL "")
    message(FATAL_ERROR "Set OPFLOW_EXPECTED_VERSION to the package version under test")
endif()
find_package(opflow ${OPFLOW_EXPECTED_VERSION} EXACT CONFIG REQUIRED)

add_executable(opflow_smoke main.cpp)
target_link_libraries(opflow_smoke PRIVATE opflow::opflow)

