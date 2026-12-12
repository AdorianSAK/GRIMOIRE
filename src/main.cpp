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

    const auto someId = Id::generate();

    std::cout << "ID " << someId.toString()
              << " was created.\n";

    //const auto someIdCopy = 
    const auto comeIdCopy = Id::fromString(someId.toString());

    std::cout << "Copied " << comeIdCopy.toString()
              << " was created.\n";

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