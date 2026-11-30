cmake_minimum_required(VERSION 4.0.2)
project(opflow_hdf5_consumer LANGUAGES CXX)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

find_package(opflow CONFIG REQUIRED)

foreach(selector IN ITEMS HDF5_ROOT HDF5_DIR HDF5_C_COMPILER_EXECUTABLE
        HDF5_NO_FIND_PACKAGE_CONFIG_FILE)
    if(DEFINED EXPECT_${selector} AND NOT "${${selector}}" STREQUAL "${EXPECT_${selector}}")
        message(FATAL_ERROR "${selector} changed from '${EXPECT_${selector}}' to '${${selector}}'")
    endif()
endforeach()

if(EXPECT_HDF5_CONFIG_SEARCH_UNSET AND DEFINED HDF5_NO_FIND_PACKAGE_CONFIG_FILE)
    message(FATAL_ERROR "HDF5_NO_FIND_PACKAGE_CONFIG_FILE was left defined")
endif()

if(DEFINED EXPECT_HDF5_INCLUDE_DIR AND NOT EXPECT_HDF5_INCLUDE_DIR IN_LIST HDF5_INCLUDE_DIRS)
    message(FATAL_ERROR "HDF5 headers came from '${HDF5_INCLUDE_DIRS}'")
endif()

add_executable(opflow_hdf5_consumer main.cpp)
target_link_libraries(opflow_hdf5_consumer PRIVATE opflow::opflow)
enable_testing()
add_test(NAME hdf5_round_trip COMMAND opflow_hdf5_consumer)
