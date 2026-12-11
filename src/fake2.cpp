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

    CollectionManager manager;

    Collection& dnd = manager.createCollection(
        "DnD_5e",
        "Dungeons & Dragons 5th Edition"
    );

    const auto dndId = dnd.getId();

    Collection& mySystem = manager.createCollection(
        "My_own_System",
        "Just kidding, I have no own system"
    );

    const auto mySystemId = mySystem.getId();

    auto goblin = std::make_unique<TestDefinition>(
        "Goblin",
        "A small, cunning humanoid."
    );
    auto orc = std::make_unique<TestDefinition>(
        "Orc",
        "A brutish humanoid."
    );
    auto anotherGoblin = std::make_unique<TestDefinition>(
        "Goblin",
        "A small, cunning humanoid."
    );
    auto thirdGoblin = std::make_unique<TestDefinition>(
        "Goblin (3)",
        "A small, cunning humanoid."
    );

    const auto goblinId = goblin->getId();
    const auto anotherGoblinId = anotherGoblin->getId();
    const auto orcId = orc->getId();
    const auto thirdGoblinId = thirdGoblin->getId();

    grimoire::core::Provenance provenance{
        goblin->getId(),
        dndId,
        goblin->getName(),
        dnd.getName(),
        std::chrono::system_clock::now()
    };

    auto goblinCopy = goblin->clone(
        "Goblin (1)",
        provenance
    );

    std::cout << "Original ID: "
              << goblin->getId().toString() << '\n';

    std::cout << "Copy ID: "
              << goblinCopy->getId().toString() << '\n';

    std::cout << "Copy type: "
              << goblinCopy->getType() << '\n';

    std::cout << "Copy name: "
              << goblinCopy->getName() << '\n';

    mySystem.addDefinition(std::move(anotherGoblin));
    dnd.addDefinition(std::move(goblin));
    dnd.addDefinition(std::move(orc));
    dnd.addDefinition(std::move(goblinCopy));
    dnd.addDefinition(std::move(thirdGoblin));

    const auto fakeDefinitionId = Id::generate();

    std::cout << "Source " << dnd.getDefinitionCount() << '\n';
    std::cout << "destination " << mySystem.getDefinitionCount() << '\n';

    //  Transfers

    bool result = manager.transferDefinition(
        fakeDefinitionId,
        dndId,
        mySystemId
    );

    std::cout << "Transfer successful? " << result << '\n';

    const auto fakeSourceCollectionId = Id::generate();
    const auto fakeDestinationId = Id::generate();

    result = manager.transferDefinition(
        goblinId,
        dndId,
        fakeDestinationId
    );

    std::cout << "Tranfer to a fake destination successful? " << result << '\n';

    result = manager.transferDefinition(
        goblinId,
        dndId,
        dndId
    );

    std::cout << "Transfer from source to source successful? " << result << '\n';

    try
    {
        result = manager.transferDefinition(
            goblinId,
            dndId,
            mySystemId
        );
    }catch(const std::invalid_argument& e)
    {
        std::cout << "Duplicate rejected "
                  << e.what() << '\n';
    }

    std::cout << "Transfer of repeated names successful?? " << result << '\n';

    result = manager.transferDefinition(
        goblinId,
        fakeSourceCollectionId,
        mySystemId
    );

    std::cout << "Transfer from fake source sucessful? " << result << '\n';

    //  Successfull transfer

    result = manager.transferDefinition(
        orcId,
        dndId,
        mySystemId
    );

    std::cout << "Transfer Orc to My System successful? " << result << '\n';

    //  End of Transfers

    std::cout << "Source " << dnd.getDefinitionCount() << '\n';
    std::cout << "destination " << mySystem.getDefinitionCount() << '\n';

    //copy Definition

    std::cout << "Definitions at " << dnd.getName() << " collection:\n";
    for(std::size_t i = 0; i < dnd.getDefinitionCount(); i ++)
    {
        auto* definition = dnd.getDefinitionAt(i);

        if(definition)
            std::cout << definition->getName() << '\n';
    }

    manager.copyDefinition(goblinId, dndId, dndId);

    std::cout << "Definitions at " << dnd.getName() << " collection:\n";
    for(std::size_t i = 0; i < dnd.getDefinitionCount(); i ++)
    {
        auto* definition = dnd.getDefinitionAt(i);

        if(definition)
            std::cout << definition->getName() << '\n';
    }

    std::cout << "Definitions at " << mySystem.getName() << " collection:\n";
    for(std::size_t i = 0; i < mySystem.getDefinitionCount(); i ++)
    {
        auto* definition = mySystem.getDefinitionAt(i);

        if(definition)
            std::cout << definition->getName() << '\n';
    }

    manager.copyDefinition(goblinId, dndId, mySystemId);

    std::cout << "Definitions at " << mySystem.getName() << " collection:\n";
    for(std::size_t i = 0; i < mySystem.getDefinitionCount(); i ++)
    {
        auto* definition = mySystem.getDefinitionAt(i);

        if(definition)
            std::cout << definition->getName() << '\n';
    }

    auto* copiedGoblin = mySystem.findByName("Goblin (1)");

    //

    if(copiedGoblin)
    {
        const auto copiedGoblinId = copiedGoblin->getId();
       
        Collection* owner =
        manager.findCollectionContainingDefinition(copiedGoblinId);
    
        if(owner)
        {
           std::cout << copiedGoblin->getName() << " is on "
                     << owner->getName() << '\n';
        }
    
        showProvenance(*copiedGoblin);
    }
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