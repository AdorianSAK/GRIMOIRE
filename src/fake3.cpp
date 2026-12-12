#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include "grimoire/core/id.hpp"
#include "grimoire/collections/definition.hpp"
#include "grimoire/collections/image_asset.hpp"
#include "grimoire/collections/collection.hpp"
#include "grimoire/collections/collection_manager.hpp"

using grimoire::core::Id;
using grimoire::collections::ImageFormat;
using grimoire::collections::ImageAsset;
using grimoire::collections::Definition;
using grimoire::collections::Collection;
using grimoire::collections::CollectionManager;

void showProvenance(const Definition& definition);
void checkDefinitionOwner(
    const CollectionManager& manager,
    const grimoire::core::Id& definitionId,
    const std::string& expectedCollection
);

int main()
{
    CollectionManager manager;

    /*
    auto& testCollection = manager.createCollection(
        "Test_Collection",
        "Collection used for testing."
    );

    std::cout << "Created: "
              << testCollection.getName() << '\n';

    auto* foundById = manager.findById(testCollection.getId());
    auto* foundByName = manager.findByName("Test_Collection");

    std::cout << "Found by ID: " << (foundById != nullptr) << '\n';
    std::cout << "Found by name: " << (foundByName != nullptr) << '\n';

    try
    {
        auto& test2Collection = manager.createCollection(
            "Test_Collection",
            "Collection used for testing."
        );
    }catch(const std::invalid_argument& e)
    {
        std::cout << "Duplicate rejected "
                  << e.what() << '\n';
    }

    const auto randomId = Id::generate();

    auto* collectionAttemp = manager.findById(randomId);

    std::cout << "nonexistent ID returns a Collection from "
              << testCollection.getName() << "? "
              << (collectionAttemp != nullptr) << '\n';

    std::string newName = "Modified_Test_Collection";

    std::cout << testCollection.getName() << " name was changed to "
              << newName << '\n';

    manager.renameCollection(
        testCollection.getId(),
        newName
    );

    std::cout << testCollection.getName() << '\n';

    std::string secondTestingName = "Collecion_one";

    auto& anotherCollection = manager.createCollection(
        secondTestingName,
        "Collection used for testing."
    );

    try
    {
        manager.renameCollection(
            testCollection.getId(),
            secondTestingName
        );
    }catch(const std::invalid_argument& e)
    {
        std::cout << "Duplicate rejected "
                  << e.what() << '\n';
    }

    auto removed = manager.removeCollection(anotherCollection.getId());

    if(removed)
    {
        std::cout << "Removed: " << removed->getName() << '\n';
        std::cout << "ID " << removed->getId().toString() << '\n';
    }

    auto anotherRemove = manager.removeCollection(anotherCollection.getId());
    auto finalRemove = manager.removeCollection(testCollection.getId());

    std::cout << "Trying to remove nonexistent collection, "
              << "was possible? "
              << (anotherRemove != nullptr) << '\n';

    auto& first = manager.createCollection("First");
    auto& second = manager.createCollection("Second");
    auto& third = manager.createCollection("Third");

    //const auto secondId = second.getId();

    std::cout << manager.getCollectionAt(0)->getName() << '\n';
    std::cout << manager.getCollectionAt(1)->getName() << '\n';
    std::cout << manager.getCollectionAt(2)->getName() << '\n';

    std::cout << (manager.getCollectionAt(3) == nullptr) << '\n';
    std::cout << (manager.getCollectionAt(999) == nullptr) << '\n';

    const CollectionManager& constManager = manager;
    const Collection* collection = constManager.getCollectionAt(0);
    */

    class TestDefinition : public grimoire::collections::Definition
    {
    public:
        using Definition::Definition;

        std::string getType() const override
        {
            return "Type";
        }

        std::unique_ptr<Definition> clone(
            const std::string& newName,
            const grimoire::core::Provenance& provenance
        ) const override
        {
            return std::make_unique<TestDefinition>(
                newName,
                getDescription(),
                provenance,
                getImage()
            );
        }

        ~TestDefinition() override
        {
            std::cout << "TestDefinition destroyed: "
                      << getName() << '\n';
        }
    };

    auto& first = manager.createCollection("First");
    auto& second = manager.createCollection("Second");
    auto& third = manager.createCollection("Third");

    auto goblin = std::make_unique<TestDefinition>("Goblin");
    const auto goblinId = goblin->getId();

    first.addDefinition(std::move(goblin));

    checkDefinitionOwner(manager, goblinId, "First");

    manager.transferDefinition(
        goblinId,
        first.getId(),
        second.getId()
    );

    checkDefinitionOwner(manager, goblinId, "Second");

    manager.copyDefinition(
        goblinId,
        second.getId(),
        third.getId()
    );

    Definition* copiedGoblin = third.findByName("Goblin");

    if(!copiedGoblin)
    {
        std::cout << "Copy was not found!\n";
        return 0;
    }

    const auto copiedGoblinId = copiedGoblin->getId();

    checkDefinitionOwner(manager, goblinId, "Second");
    checkDefinitionOwner(manager, copiedGoblinId, "Third");

    auto removed = second.removeDefinition(goblinId);

    checkDefinitionOwner(manager, goblinId, "None");
    checkDefinitionOwner(manager, copiedGoblinId, "Third");

    auto removedCopy = third.removeDefinition(copiedGoblinId);

    checkDefinitionOwner(manager, copiedGoblinId, "None");

    //  END LONG LONG TEST
    /*
    auto goblin = std::make_unique<TestDefinition>("Goblin");
    const auto goblinId = goblin->getId();
    auto& first = manager.createCollection("First");
    auto& second = manager.createCollection("Second");
    second.addDefinition(std::move(goblin));

    for(std::size_t i = 0; i < manager.getCollectionCount(); i ++)
    {
        std::cout << "Number of definitions at "
                  << manager.getCollectionAt(i)->getName()
                  << ": "
                  << manager.getCollectionAt(i)->getDefinitionCount() << '\n';
    }

    Definition* original = second.findById(goblinId);

    if(!original)
    {
        std::cout << "Program failed to create \"original\" Definition\n";
        return 0;
    }

    const auto originalName = original->getName();
    const auto originalId = original->getId();

    Collection* originalOwner = 
        manager.findCollectionContainingDefinition(original->getId());

    std::cout << "ID of " << original->getName() << " at "
              << originalOwner->getName() << ": "
              << original->getId().toString() << '\n';

    Definition* beforeCopy = original;

    //  Copy being made

    manager.copyDefinition(
        goblinId,
        second.getId(),
        first.getId()
    );

    //  Questions

    std::cout << "Copy was made, is original goblin still on it's collection? "
              << (second.findById(originalId) != nullptr) << '\n';

    std::cout << "Does the first goblin created ID still matches the one at Second? "
              << (goblinId == second.findByName("Goblin")->getId()) << '\n';

    std::cout << "Does the definition still has its address? "
              << (original == beforeCopy) << '\n';

    Definition* foundCopied = nullptr;

    for(std::size_t i = 0; i < first.getDefinitionCount(); i ++)
    {
        if("Goblin" == first.getDefinitionAt(i)->getName())
        {
            foundCopied = first.findByName("Goblin");
            break;
        }
    }

    if(foundCopied)
    {
        const grimoire::core::Id copiedId = foundCopied->getId();

        std::cout << "Was the copy found at first? "
                  << (foundCopied != nullptr) << '\n';

        std::cout << "Are the original and the copy the same ID? "
                  << (originalId == copiedId) << '\n';
    }

    //  END LONG LONG TEST

    
    auto& first = manager.createCollection("First");
    auto& second = manager.createCollection("Second");

    auto goblin1 = std::make_unique<TestDefinition>("Goblin");
    auto goblin2 = std::make_unique<TestDefinition>("Goblin");

    const auto goblin1Id = goblin1->getId();
    const auto goblin2Id = goblin2->getId();

    first.addDefinition(std::move(goblin1));
    second.addDefinition(std::move(goblin2));

    try
    {
        manager.transferDefinition(
            goblin1Id,
            first.getId(),
            second.getId()
        );
    }catch(const std::invalid_argument& e)
    {
        std::cout << "Transfer rejected " << e.what() << '\n';
    }

    std::cout << "First still has Goblin "
              << (first.findById(goblin1Id) != nullptr)
              << '\n';

    std::cout << "Second still has its Goblin: "
              << (second.findById(goblin2Id) != nullptr)
              << '\n';

    std::cout << "First count: "
              << first.getDefinitionCount() << '\n';

    std::cout << "Second count: "
              <<second.getDefinitionCount() << '\n';

    //  Test 3

    
    auto goblin = std::make_unique<TestDefinition>(
        "Goblin",
        "A small, cunning humanoid."
    );

    const auto goblinId = goblin->getId();
    first.addDefinition(std::move(goblin));
    

    //  Some test

    const auto invalidId = Id::generate();

    //std::cout << (second.findById(goblin2Id) != nullptr) << '\n';

    const bool result = manager.transferDefinition(
        goblin2Id,
        second.getId(),
        invalidId
    );

    std::cout << "Transfer succeeded? " << result << '\n';
    std::cout << "Second still has Goblin: "
              << (second.findById(goblin2Id) != nullptr)
              << '\n';

    const bool intoSame = manager.transferDefinition(
        goblin2Id,
        second.getId(),
        second.getId()
    );

    std::cout << "Transfer from Second to Second was possible? "
              << intoSame << '\n';

    bool invalidCheck = manager.copyDefinition(
        goblin2Id,
        invalidId,
        second.getId()
    );

    std::cout << "Was possible to copy from Invalid Source? "
              << invalidCheck << '\n';

    invalidCheck = manager.copyDefinition(
        goblin2Id,
        second.getId(),
        invalidId
    );

    std::cout << "Was possible to copy to Invalid Destination? "
              << invalidCheck << '\n';

    invalidCheck = manager.copyDefinition(
        invalidId,
        second.getId(),
        first.getId()
    );

    std::cout << "Was possible to copy to Invalid Definition? "
              << invalidCheck << '\n';
    */

    return 0;
}

void showProvenance(const Definition& definition)
{
    const auto& provenance = definition.getProvenance();

    if(!provenance)
    {
        std::cout << "No provenance available.\n";
        return;
    }

    std::cout << "=== Provenance ===\n"
              << "Source Definition ID: "
              << provenance->sourceId.toString() << '\n'
              << "Source Collection Id: "
              << provenance->sourceCollectionId.toString() << '\n'
              << "Source Definition: "
              << provenance->sourceName << '\n'
              << "Source Collection: "
              << provenance->sourceCollectionName << '\n';
}

void checkDefinitionOwner(
    const CollectionManager& manager,
    const grimoire::core::Id& definitionId,
    const std::string& expectedCollection
)
{
    const Collection* owner =
        manager.findCollectionContainingDefinition(definitionId);

    if(!owner)
    {
        std::cout << "Definition has no owner.\n";
        return;
    }

    std::cout << "Definition owner: "
              << owner->getName()
              << " | Expected: "
              << expectedCollection
              << " | Correct "
              << (owner->getName() == expectedCollection)
              << '\n';
}