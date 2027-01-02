#include "grimoire/collections/collection.hpp"
#include "test_support/test_runner.hpp"
#include "test_support/test_definition.hpp"

#include <chrono>
#include <locale>
#include <memory>
#include <ratio>
#include <stdexcept>
#include <utility>
#include <optional>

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
        "Collection created with invalid empty names.",
        []()
        {
            REQUIRE_THROWS_AS(
                grimoire::collections::Collection(""),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection created with invalid spaces as a name.",
        []()
        {
            REQUIRE_THROWS_AS(
                grimoire::collections::Collection("   "),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection description modified.",
        []()
        {
            grimoire::collections::Collection collection(
                "D&D 5e",
                "Dungeons and Dragons fifth edition."
            );

            collection.setDescription("A collection of fantasy creatures.");

            REQUIRE(
                collection.getDescription() ==
                "A collection of fantasy creatures."
            );
        }
    );

    runner.add(
        "Collection can update its name through rename().",
        []()
        {
            grimoire::collections::Collection collection(
                "D&D 5e",
                "Dungeons and Dragons fith edition."
            );

            collection.rename("Pathfinder 2e");

            REQUIRE(
                collection.getName() ==
                "Pathfinder 2e"
            );
        }
    );

    runner.add(
        "Collection fails to rename itself to an invalid empty string name.",
        []()
        {
            grimoire::collections::Collection collection(
                "D&D 5e",
                "Dungeons and Dragons fith edition."
            );

            REQUIRE_THROWS_AS(
                collection.rename(""),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection fails to rename itself to invalid spaces name.",
        []()
        {
            grimoire::collections::Collection collection(
                "D&D 5e",
                "Dungeons and Dragons fith edition."
            );

            REQUIRE_THROWS_AS(
                collection.rename("   "),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection adds a definition.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");

            collection.addDefinition(std::move(definition));

            auto* found = collection.findByName("Goblin");

            REQUIRE(collection.getDefinitionCount() == 1);
            REQUIRE(found != nullptr);
            REQUIRE(found->getName() == "Goblin");
        }
    );

    runner.add(
        "Collection cannot add duplicated definition name.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");

            auto duplicatedDefinition =
                std::make_unique<test::TestDefinition>("Goblin");

            collection.addDefinition(std::move(definition));

            REQUIRE_THROWS_AS(
                collection.addDefinition(std::move(duplicatedDefinition)),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection cannot add duplicated name with different capitalization.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");

            auto duplicatedDefinition =
                std::make_unique<test::TestDefinition>("goblin");

            collection.addDefinition(std::move(definition));

            REQUIRE_THROWS_AS(
                collection.addDefinition(std::move(duplicatedDefinition)),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection fails to add a definition with duplicated ID.",
        []()
        {
            const auto sharedId = grimoire::core::Id::generate();
            const auto sharedTimetamp = std::chrono::system_clock::now();

            auto definition = std::make_unique<test::TestDefinition>(
                sharedId,
                "Goblin",
                "",
                sharedTimetamp,
                std::nullopt,
                std::nullopt
            );

            auto duplicatedDefinition = std::make_unique<test::TestDefinition>(
                sharedId,
                "Hobgoblin",
                "",
                sharedTimetamp,
                std::nullopt,
                std::nullopt
            );

            grimoire::collections::Collection collection("D&D 5e");

            collection.addDefinition(std::move(definition));

            REQUIRE_THROWS_AS(
                collection.addDefinition(std::move(duplicatedDefinition)),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection orders definitions in natural order.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto goblinA =
                std::make_unique<test::TestDefinition>("Goblin 10");

            auto goblinB =
                std::make_unique<test::TestDefinition>("Goblin 2");

            auto goblinC =
                std::make_unique<test::TestDefinition>("Goblin 1");

            collection.addDefinition(std::move(goblinA));
            collection.addDefinition(std::move(goblinB));
            collection.addDefinition(std::move(goblinC));

            REQUIRE(collection.getDefinitionAt(0)->getName() == "Goblin 1");
            REQUIRE(collection.getDefinitionAt(1)->getName() == "Goblin 2");
            REQUIRE(collection.getDefinitionAt(2)->getName() == "Goblin 10");
        }
    );

    runner.add(
        "Collection returns nullptr for out-of-bounds indices.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            REQUIRE(collection.getDefinitionAt(0) == nullptr);

            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");

            collection.addDefinition(std::move(definition));

            REQUIRE(collection.getDefinitionAt(1) == nullptr);
        }
    );

    runner.add(
        "Collection can remove its definitions.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");

            auto definitionId = definition->getId();

            collection.addDefinition(std::move(definition));

            auto removedGoblin = collection.removeDefinition(definitionId);

            REQUIRE(removedGoblin != nullptr);
            REQUIRE(removedGoblin->getName() == "Goblin");
            REQUIRE(collection.getDefinitionCount() == 0);
        }
    );

    runner.add(
        "Collection cannot remove a nonexistent definition.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            const auto noDefinitionId = grimoire::core::Id::generate();

            auto removedDefinition =
                collection.removeDefinition(noDefinitionId);

            REQUIRE(removedDefinition == nullptr);
        }
    );

    runner.add(
        "Collection can change its own definition name.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");
        
            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");
        
            const auto definitionId = definition->getId();
        
            collection.addDefinition(std::move(definition));
            
            REQUIRE(collection.renameDefinition(definitionId, "Hobgoblin"));
            REQUIRE(collection.findById(definitionId)->getName() == "Hobgoblin");
        }
    );

    runner.add(
        "Collection cannot change its definitions names to an existent one.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto goblin =
                std::make_unique<test::TestDefinition>("Goblin");
            const auto goblinId = goblin->getId();
            auto hobgoblin =
                std::make_unique<test::TestDefinition>("Hobgoblin");
            const auto hobgoblinId = hobgoblin->getId();

            collection.addDefinition(std::move(goblin));
            collection.addDefinition(std::move(hobgoblin));

            REQUIRE_THROWS_AS(
                collection.renameDefinition(hobgoblinId, "Goblin"),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection cannot change the name of a nonexistent Definition.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            const auto someID = grimoire::core::Id::generate();

            REQUIRE(!collection.renameDefinition(someID, "Some Name"));
        }
    );

    runner.add(
        "Collection cannot rename its definitions to spaces.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");
            const auto definitionId = definition->getId();

            collection.addDefinition(std::move(definition));

            REQUIRE_THROWS_AS(
                collection.renameDefinition(definitionId, "   "),
                std::invalid_argument
            );
        }
    );

    runner.add(
        "Collection can show info from a read-only variable.",
        []()
        {
            grimoire::collections::Collection collection("D&D 5e");

            auto definition =
                std::make_unique<test::TestDefinition>("Goblin");

            const auto definitionId = definition->getId();

            collection.addDefinition(std::move(definition));

            const grimoire::collections::Collection& readOnly = collection;

            REQUIRE(readOnly.findByName("Goblin") != nullptr);
            REQUIRE(readOnly.findById(definitionId) != nullptr);
            REQUIRE(readOnly.getDefinitionAt(0) != nullptr);
        }
    );
}