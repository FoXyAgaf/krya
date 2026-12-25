cmake_minimum_required(VERSION 3.14)
project(lab05 LANGUAGES CXX)
add_executable(app main.cpp cipher.cpp)
target_compile_features(app PRIVATE cxx_std_17)
add_custom_target(clang-format
    COMMAND clang-format -i main.cpp cipher.cpp cipher.hpp
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
