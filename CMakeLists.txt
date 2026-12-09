cmake_minimum_required(VERSION 3.16)

Project(GRIMOIRE
VERSION 0.1.0
LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(grimoire
src/main.cpp
src/core/id.cpp
src/collections/definition.cpp
src/collections/collection.cpp
src/collections/collection_manager.cpp
)

target_include_directories(grimoire PRIVATE include)
