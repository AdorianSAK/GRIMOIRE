#include <cstdlib>
#include <iostream>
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

int main()
{
    CollectionManager manager;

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
    auto& Third = manager.createCollection("Third");

    std::cout << manager.getCollectionAt(0)->getName() << '\n';
    std::cout << manager.getCollectionAt(1)->getName() << '\n';
    std::cout << manager.getCollectionAt(2)->getName() << '\n';

    std::cout << (manager.getCollectionAt(3) == nullptr) << '\n';
    std::cout << (manager.getCollectionAt(999) == nullptr) << '\n';

    const CollectionManager& constManager = manager;
    const Collection* collection = constManager.getCollectionAt(0);

    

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