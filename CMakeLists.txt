cmake_minimum_required(VERSION 4.4.4)
project(ctrlcpp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()
if(MSVC)
    add_compile_options(/W4 /permissive- /EHsc /Zc:__cplusplus)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include(FetchContent)
FetchContent_Declare(eigen
    URL https://gitlab.com/libeigen/eigen/-/release/5.0.1/eigen-5.0.1.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR cmake_not_used)
FetchContent_MakeAvailable(eigen)

add_library(eigen INTERFACE)
add_library(Eigen3::Eigen ALIAS eigen)
target_include_directories(eigen INTERFACE
    $<BUILD_INTERFACE:${eigen_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>)

add_library(ctrlcpp STATIC
    src/simulation/ODESolver.cpp
    src/plot/CSV.cpp)
add_library(ctrlcpp::ctrlcpp ALIAS ctrlcpp)

target_include_directories(ctrlcpp PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
target_compile_features(ctrlcpp PUBLIC cxx_std_20)
target_link_libraries(ctrlcpp PUBLIC Eigen3::Eigen)

option(CTRLCPP_BUILD_EXAMPLES "Build example programs" ON)
if(CTRLCPP_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()