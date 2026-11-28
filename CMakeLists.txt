cmake_minimum_required(VERSION 3.20)

project(mlc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

find_package(FLEX REQUIRED)
flex_target(Lexer src/lexer.l "${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp"
  COMPILE_FLAGS "--noyywrap")

add_executable(mlc src/main.cpp ${FLEX_Lexer_OUTPUTS})
target_compile_options(mlc PRIVATE -Wall -Wextra -Wpedantic)
