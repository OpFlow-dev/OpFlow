cmake_minimum_required(VERSION 3.20)
project(opflow_consumer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT DEFINED OPFLOW_EXPECTED_VERSION OR OPFLOW_EXPECTED_VERSION STREQUAL "")
    message(FATAL_ERROR "Set OPFLOW_EXPECTED_VERSION to the package version under test")
endif()
find_package(opflow ${OPFLOW_EXPECTED_VERSION} EXACT CONFIG REQUIRED)

add_executable(opflow_smoke main.cpp)
target_link_libraries(opflow_smoke PRIVATE opflow::opflow)

