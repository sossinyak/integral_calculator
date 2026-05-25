cmake_minimum_required(VERSION 3.14)
project(integral_mpi LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Поиск MPI
find_package(MPI REQUIRED)
find_package(GSL REQUIRED)

# 2. Сборка основного проекта
set(SOURCES
    src/main.cpp
    src/integral_calculator.cpp
    src/mpi_helpers.cpp
)

add_executable(integral_mpi ${SOURCES})

target_include_directories(integral_mpi PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(integral_mpi PRIVATE 
    MPI::MPI_CXX 
    GSL::gsl 
    GSL::gslcblas
)

target_compile_options(integral_mpi PRIVATE 
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:RelWithDebInfo>:-O2 -g>
)

install(TARGETS integral_mpi DESTINATION bin)
