cmake_minimum_required(VERSION 3.21)
project(autodeco-ai LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(geode GIT_REPOSITORY https://github.com/geode-sdk/geode.git GIT_TAG v3.4.1)
FetchContent_MakeAvailable(geode)

add_library(autodeco-ai SHARED src/main.cpp src/AutoDeco.hpp src/AIParser.hpp)
target_link_libraries(autodeco-ai PRIVATE Geode::Geode)
