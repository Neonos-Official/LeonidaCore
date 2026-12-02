cmake_minimum_required(VERSION 3.20)
project(LeonidaCore VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(leonida main.cpp config.cpp)
target_include_directories(leonida PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
if(NOT MSVC)
  target_compile_options(leonida PRIVATE -Wall -Wextra)
endif()
