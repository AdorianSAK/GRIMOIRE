cmake_minimum_required(VERSION 3.16)

Project(GRIMOIRE
VERSION 0.1.0
LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(nlohmann_json)

add_executable(grimoire
  src/main.cpp
  src/core/id.cpp
  src/collections/definition.cpp
  src/collections/collection.cpp
  src/collections/collection_manager.cpp
  src/persistence/collection_serializer.cpp
  src/persistence/definition_factory.cpp
)

target_include_directories(grimoire PRIVATE include)

target_link_libraries(grimoire PRIVATE nlohmann_json::nlohmann_json)
