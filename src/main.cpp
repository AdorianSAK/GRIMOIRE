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
#include <nlohmann/json.hpp>    //  Tempral library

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
    nlohmann::json data;

    data["name"] = "Goblin";
    data["description"] = "A small, cunning humanoid.";
    data["level"] = 1;

    std::cout << data.dump(4) << '\n';

    //  Deserialize

    std::string jsonText = data.dump(4);

    nlohmann::json restored = nlohmann::json::parse(jsonText);

    std::string name = restored["name"];
    int level = restored["level"];

    std::cout << "\nRestored values:\n";
    std::cout << "Name: " << name << '\n';
    std::cout << "Level: " << level << '\n';

    //  Recovering
    CollectionManager manager;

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
    };

    /*
    TestDefinition original(
        "Goblin",
        "A small, cunning humanoid."
    );

    TestDefinition restored(
        original.getId(),
        original.getName(),
        original.getDescription(),
        original.getCreatedAt(),
        original.getProvenance(),
        original.getImage()
    );

    std::cout << "Original ID: " << original.getId().toString() << '\n';
    std::cout << "Restored ID: " << restored.getId().toString() << '\n';

    std::cout << std::boolalpha
              << "Same ID? " << (original.getId() == restored.getId()) << '\n';

    std::cout << "Same timestamp? "
              << (original.getCreatedAt() == restored.getCreatedAt()) << '\n';

    const auto someId = Id::generate();

    std::cout << "ID " << someId.toString()
              << " was created.\n";

    //const auto someIdCopy = 
    const auto someIdCopy = Id::fromString(someId.toString());

    std::cout << "Copied " << someIdCopy.toString()
              << " was created.\n";

    std::cout << std::boolalpha
              << "Same identity? " << (someId == someIdCopy)
              << '\n';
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