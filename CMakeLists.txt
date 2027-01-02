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

add_library(grimoire_core
  src/core/id.cpp
  src/collections/definition.cpp
  src/collections/collection.cpp
  src/collections/collection_manager.cpp
  src/persistence/collection_serializer.cpp
  src/persistence/definition_factory.cpp
)

target_include_directories(grimoire_core PUBLIC include)

target_link_libraries(grimoire_core PUBLIC
  nlohmann_json::nlohmann_json
)

add_executable(grimoire
  src/main.cpp
)

target_link_libraries(grimoire PRIVATE grimoire_core)

include(CTest)

if(BUILD_TESTING)
  add_executable(grimoire_tests
    tests/test_main.cpp
    tests/persistence/collection_serializer_test.cpp
    tests/persistence/definition_factory_test.cpp
    tests/collections/collection_test.cpp
    tests/collections/collection_manager_test.cpp
  )

  target_link_libraries(grimoire_tests PRIVATE grimoire_core)

  target_include_directories(grimoire_tests PRIVATE
    tests
  )

  add_test(
    NAME grimoire_tests
    COMMAND grimoire_tests

  )
endif()

