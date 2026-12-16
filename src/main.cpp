#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <ios>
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
#include "grimoire/persistence/collection_serializer.hpp"
//#include <nlohmann/json.hpp>    //  Tempral library
#include "grimoire/persistence/definition_factory.hpp"

using grimoire::core::Id;
using grimoire::collections::ImageFormat;
using grimoire::collections::ImageAsset;
using grimoire::collections::Definition;
using grimoire::collections::Collection;
using grimoire::collections::CollectionManager;
using grimoire::persistence::CollectionSerializer;

void showProvenance(const Definition& definition);
void checkDefinitionOwner(
    const CollectionManager& manager,
    const grimoire::core::Id& definitionId,
    const std::string& expectedCollection
);
std::chrono::system_clock::time_point restoreTimestamp(
    std::int64_t timestamp
);

int main()
{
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

    grimoire::persistence::DefinitionFactory factory;

    factory.registerType(
        "Type",
        [](const nlohmann::json& data)
            -> std::unique_ptr<grimoire::collections::Definition>
        {
            //  Reconstruction will go here.
            const auto id = grimoire::core::Id::fromString(
                data.at("id").get<std::string>()
            );
            const auto name = data.at("name").get<std::string>();
            const auto description = data.at("description").get<std::string>();
            const auto createdAt = restoreTimestamp(
                data.at("created_at").get<std::int64_t>()
            );
            std::optional<grimoire::core::Provenance> provenance;

            const auto& provenanceData = data.at("provenance");

            if(!provenanceData.is_null())
            {
                provenance = grimoire::core::Provenance{
                    grimoire::core::Id::fromString(
                        provenanceData.at("source_id").get<std::string>()
                    ),
                    grimoire::core::Id::fromString(
                        provenanceData.at("source_collection_id").get<std::string>()
                    ),
                    provenanceData.at("source_name").get<std::string>(),
                    provenanceData.at("source_collection_name").get<std::string>(),
                    restoreTimestamp(
                        provenanceData.at("copied_at").get<std::int64_t>()
                    )
                };
            }

            std::optional<grimoire::collections::ImageAsset> image;

            const auto& imageData = data.at("image");

            if(!imageData.is_null())
            {
                const auto format = imageData.at("format").get<std::string>();

                grimoire::collections::ImageFormat imageFormat;

                if(format == "png")
                    imageFormat = grimoire::collections::ImageFormat::PNG;
                else if(format == "jpeg")
                    imageFormat = grimoire::collections::ImageFormat::JPEG;
                else if(format == "webp")
                    imageFormat = grimoire::collections::ImageFormat::WEBP;
                else
                    throw std::invalid_argument("Unknown image format.");

                image = grimoire::collections::ImageAsset{
                    imageFormat
                };
            }

            return std::make_unique<TestDefinition>(
                id,
                name,
                description,
                createdAt,
                provenance,
                image
                );
        }
    );

    CollectionManager manager;

    Collection& original = manager.createCollection(
        "DnD_5e",
        "Dungeons & Dragons 5th Edition"
    );


    /*

    auto json = grimoire::persistence::CollectionSerializer::serialize(original);

    auto restored = grimoire::persistence::CollectionSerializer::deserialize(json);

    std::cout << std::boolalpha
              << "Are the original and restored same Created at? "
              << (original.getCreatedAt() == restored->getCreatedAt())
              << '\n';

    std::cout << std::boolalpha
              << "Are the original and restored same ID? "
              << (original.getId() == restored->getId())
              << '\n';

    std::cout << std::boolalpha
              << "Are the original and restored same Name? "
              << (original.getName() == restored->getName())
              << '\n';

    std::cout << std::boolalpha
              << "Are the original and restored same Description? "
              << (original.getDescription() == restored->getDescription())
              << '\n';

    const auto originalMs =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            original.getCreatedAt().time_since_epoch()
        ).count();

    const auto restoredMs =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            restored->getCreatedAt().time_since_epoch()
        ).count();

    std::cout << "Original milliseconds " << originalMs << '\n';
    std::cout << "Restored milliseconds " << restoredMs << '\n';

    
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
    
    */

    //

    auto goblin = std::make_unique<TestDefinition>(
        "Goblin",
        "A small, cunning humanoid."
    );

    auto orc = std::make_unique<TestDefinition>(
        "Orc",
        "A brutish humanoid."
    );

    const auto goblinId = goblin->getId();

    original.addDefinition(std::move(goblin));
    original.addDefinition(std::move(orc));

    
    //  Goblin (1) was copied
    bool copyPossible = 
        manager.copyDefinition(
            goblinId,
            original.getId(),
            original.getId()
        );

    auto json = grimoire::persistence::CollectionSerializer::serialize(original);

    auto restored =
        grimoire::persistence::CollectionSerializer::deserialize(
            json,
            factory
        );

    std::cout << json.dump(4) << '\n';

    std::cout << "=== " << restored->getName() << " Data ===\n";

    std::cout << "ID: " << restored->getId().toString() << '\n';
    std::cout << "Description: " << restored->getDescription() << '\n';

    for(size_t i = 0; i < restored->getDefinitionCount(); i ++)
    {
        std::cout << "Definition " << restored->getDefinitionAt(i)->getName()
                  << ":\n";
        std::cout << "\tID: " << restored->getDefinitionAt(i)->getId().toString()
                  << '\n';
        std::cout << "\tDescription: " << restored->getDefinitionAt(i)->getDescription()
                  << '\n';

        const auto& provenance = restored->getDefinitionAt(i)->getProvenance();

        if(provenance)
        {
            std::cout << "\tCopied from: " << provenance->sourceName << '\n';
            std::cout << "\tSource Collection: "
                      << provenance->sourceCollectionName << '\n';
            std::cout << "\tSource Definition ID: "
                      << provenance->sourceId.toString() << '\n';
        }else
        {
            std::cout << "\tProvenance: Original Definition\n";
        }
    }

    auto copiedDeserializedGoblin =
        restored->findByName("Goblin (1)"); 

    auto copiedDeserializedGoblinId = copiedDeserializedGoblin->getId();

    std::cout << "\nCopied goblin info directly.\n";
    std::cout << copiedDeserializedGoblinId.toString() << '\n';
    showProvenance(*copiedDeserializedGoblin);

    const auto& provenance = copiedDeserializedGoblin->getProvenance();

    if(provenance)
    {
        const auto copiedAt = provenance->copiedAt;

        const auto timestamp =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                copiedAt.time_since_epoch()
            ).count();

        std::cout << "Copied at (Unix milliseconds): "
                  << timestamp << '\n';
    }

    /*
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

std::chrono::system_clock::time_point restoreTimestamp(
    std::int64_t timestamp
)
{
    return std::chrono::system_clock::time_point{
        std::chrono::duration_cast<
            std::chrono::system_clock::duration
        >(std::chrono::milliseconds{timestamp})
    };
}