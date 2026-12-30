cmake_minimum_required(VERSION 4.2)
project(fun_using_computational_chemistry)

set(CMAKE_CXX_STANDARD 26)

# --- Eigen ---
find_package(Eigen3 REQUIRED NO_MODULE)

# --- inputlib ---
add_library(inputlib STATIC
        src/inputlib/readinp.cpp
        src/inputlib/readinp.hpp
        src/inputlib/readmat.cpp
        src/inputlib/readmat.hpp
        src/inputlib/readbas.cpp
        src/inputlib/readbas.hpp
        src/inputlib/readcoord.cpp
        src/inputlib/readcoord.hpp
)
target_include_directories(inputlib PUBLIC src/inputlib)
target_link_libraries(inputlib PUBLIC Eigen3::Eigen)

# --- huckellib ---
add_library(huckellib STATIC
        src/huckellib/diagmat.cpp
        src/huckellib/diagmat.hpp
        src/huckellib/huckelout.cpp
        src/huckellib/huckelout.hpp
)
target_include_directories(huckellib PUBLIC src/huckellib)
target_link_libraries(huckellib PUBLIC Eigen3::Eigen)

# --- Hückel executable ---
add_executable(huckel
        src/huckellib/huckel_driver.cpp
)
target_link_libraries(huckel PRIVATE
        inputlib
        huckellib
        Eigen3::Eigen
)

# --- Basis test driver executable ---
add_executable(testbasis
        src/testlib/testbasis.cpp
)
target_link_libraries(testbasis PRIVATE
        inputlib
)