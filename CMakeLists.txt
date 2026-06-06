cmake_minimum_required(VERSION 3.16)
project(vectordb_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(vectordb STATIC
  src/distances.cpp
  src/store.cpp
)
target_include_directories(vectordb PUBLIC include)
