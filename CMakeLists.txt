cmake_minimum_required(VERSION 4.4)
project(COE_openMP_project)

set(CMAKE_CXX_STANDARD 23)
find_package(OpenMP REQUIRED)
add_executable(COE_openMP_project main.cpp
        Page_Rank.cpp
        Page_Rank.h)
target_link_options(COE_openMP_project PRIVATE -fopenmp)
target_link_libraries(COE_openMP_project PRIVATE OpenMP::OpenMP_CXX)