#include "grimoire/collections/collection.hpp"
#include "test_support/test_runner.hpp"

#include <chrono>

void registerCollectionTests(test::TestRunner& runner)
{
    runner.add(
        "Collection created with valid initial properties",
        []()
        {
            grimoire::collections::Collection collection(
                "D&D 5e",
                "Dungeons and Dragons fifth edition."
            );

            const auto anotherId = grimoire::core::Id::generate();

            REQUIRE(collection.getId() != anotherId);

            REQUIRE(collection.getName() == "D&D 5e");
            REQUIRE(
                collection.getDescription() ==
                "Dungeons and Dragons fifth edition."
            );
            REQUIRE(
                collection.getCreatedAt() <=
                std::chrono::system_clock::now()
            );
            REQUIRE(collection.getDefinitionCount() == 0);
        }
    );

    runner.add(
        "Collectiond created with invalid empty names.",
        []()
        {


            REQUIRE_THROWS_AS(
                grimoire::collections::Collection(""),
                std::invalid_argument
            );
        }
    );
}