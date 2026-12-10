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

int main()
{
    //std::cout << "GRIMOIRE v0.1.0\n";

    CollectionManager manager;

    //const CollectionManager& constManager = manager;

    Collection& dnd = manager.createCollection(
        "DnD_5e",
        "Dungeons & Dragons 5th Edition"
    );

    /*
    std::cout << dnd.getName()
              << " ID is " << dnd.getId().toString() << '\n';
    std::cout << dnd.getDescription() << '\n';
    */
    const auto dndId = dnd.getId();

    //manager.findById(dndId);

    Collection& mySystem = manager.createCollection(
        "My_own_System",
        "Just kidding, I have no own system"
    );

    auto* dndPtr = manager.findById(dndId);

    const auto mySystemId = mySystem.getId();

    class TestDefinition : public grimoire::collections::Definition
    {
    public:
        using Definition::Definition;

        std::string getType() const override
        {
            return "Type";
        }
    };

    auto goblin = std::make_unique<TestDefinition>(
        "Goblin",
        "A small, cunning humanoid."
    );

    const auto goblinId = goblin->getId();

    dnd.addDefinition(std::move(goblin));

    auto* goblinPtr = dnd.findById(goblinId);

    std::cout << "Source: " << dnd.getDefinitionCount() << '\n';
    std::cout << "Destination " << mySystem.getDefinitionCount() << '\n';

    manager.transferDefinition(goblinId, dndId, mySystemId);

    for(std::size_t i = 0; i < mySystem.getDefinitionCount(); i ++)
    {
        auto* definition = mySystem.getDefinitionAt(i);

        if(definition)
            std::cout << definition->getName() << '\n';
    }

    auto* transferred = mySystem.findById(goblinId);

    std::cout << "ID preserved: "
              << (transferred != nullptr) << '\n';

    //std::cout << ":D\n";

    std::cout << "Source: " << dnd.getDefinitionCount() << '\n';
    std::cout << "Destination " << mySystem.getDefinitionCount() << '\n';

    //=========

    if(dndPtr)
    {
        manager.renameCollection(dndPtr->getId(), "De_y_De_cinco_e");
        std::cout << dndPtr->getName() << '\n';
        std::cout << "It's ID is: " << dndPtr->getId().toString() << '\n';
    }

    try
    {

       manager.renameCollection(mySystem.getId(), "De_y_De_cinco_e");
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "Duplicate rejected "
                  << e.what() << '\n';
    }

    try
    {

       manager.renameCollection(mySystem.getId(), " ");
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "No imput was given "
                  << e.what() << '\n';
    }

    for(std::size_t i = 0; i < manager.getCollectionCount(); i ++)
    {
        const Collection* collection = manager.getCollectionAt(i);

        if(collection)
            std::cout << i << ": " << collection->getName() << "\n";
    }

    auto* invalid = manager.getCollectionAt(999);

    std::cout << (invalid == nullptr) << '\n';

    /*
    auto removed = manager.removeCollection(mySystem.getId());

    if(removed)
    {
        std::cout << "Removed: " << removed->getName() << '\n';
        std::cout << "ID " << removed->getId().toString() << '\n';
    }

    std::cout << "Remaining collections: "
              << manager.getCollectionCount() << '\n';

    auto* missing = manager.findById(removed->getId());

    std::cout << (missing == nullptr) << '\n';

    auto* foundCollection = manager.findByName("DnD_5e");

    if(foundCollection)
    {
        std::cout << "Found " << foundCollection->getName() << '\n';
    }else
    {
        std::cout << "Collection not found.\n";
    }

    Id first = Id::generate();
    Id second = Id::generate();

    std::cout << "First ID: " << first.toString() << '\n';
    std::cout << "Second ID: " << second.toString() << '\n';
    std::cout << "Are equal? " << (first == second) << '\n';
    */

    //  ===     WARNING!    ===
    //  === TESTING CLASS   ===

    grimoire::collections::Collection bestiary(
        "DnD_5e",
        "Dungeons & Dragons 5th Edition"
    );

    /*
    std::cout << "Collection ID: "
              << bestiary.getId().toString() << '\n';

    std::cout << "Name: "
              << bestiary.getName() << '\n';

    std::cout << "Description: "
              << bestiary.getDescription() << '\n';

    std::cout << "Definitions: "
              << bestiary.getDefinitionCount() << '\n';
    */
    
    bestiary.addDefinition(std::move(goblin));

//    auto* goblinPtr = bestiary.findById(goblinId);

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Orc", "A brutish humanoid.")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Dragon", "A mighty reptile.")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Bandit", "A common criminal.")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Goblin 1")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Goblin 10")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Goblin 2")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Goblin 02")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Goblin 000")
    );

    bestiary.addDefinition(
        std::make_unique<TestDefinition>("Goblin 00")
    );

    //for(const auto& definition : bestiary.getDefinitions())
    //{
    //    std::cout << definition->getName() << '\n';
    //}

    for(std::size_t i = 0; i < bestiary.getDefinitionCount(); i ++)
    {
        auto* definition = bestiary.getDefinitionAt(i);

        if(definition)
            std::cout << definition->getName() << '\n';
    }

    if(goblinPtr)
    {
        /*
        goblinPtr->setDescription(
            "A cunning humanoid that inhabits dark places."
        );
        */

        bestiary.renameDefinition(
            goblinPtr->getId(), "A goblin"
        );

        std::cout << "Definition with ID "
                  << goblinPtr->getId().toString()
                  << " was changed.\n";

        /*
        std::cout << goblinPtr->getName()
                  << " description is: "
                  << goblinPtr->getDescription() << '\n';
    
        goblinPtr->setDescription("Nothing.");
    
        std::cout << "Description changed to: "
                  << goblinPtr->getDescription() << '\n';

        goblinPtr->setDescription("");
        std::cout << "Description changed to: "
                  << goblinPtr->getDescription() << '\n';

        std::cout << "Is " << goblinPtr->getName()
                  << " description empty? "
                  << goblinPtr->getDescription().empty()
                  << '\n';
        */
    }

    for(std::size_t i = 0; i < bestiary.getDefinitionCount(); i ++)
    {
        auto* definition = bestiary.getDefinitionAt(i);

        if(definition)
            std::cout << definition->getName() << '\n';
    }

    /*
    auto* invalid = bestiary.getDefinitionAt(
        bestiary.getDefinitionCount()
    );

    std::cout << "Invalid index? " << (invalid == nullptr) << '\n';

    //for(const auto& definition : bestiary.getDefinitions())
    //{
    //    std::cout << definition->getName() << '\n';
    //}


    bestiary.renameDefinition(goblinId, "Hobgoblin");

    auto* renamed = bestiary.findById(goblinId);

    if(renamed)
    {
        std::cout << "Renamed: " << renamed->getName() << '\n';
        std::cout << "ID preserved: "
                  << (renamed->getId() == goblinId) << '\n';
    }

    bestiary.renameDefinition(goblinId, "HOBGOBLIN");

    std::cout << "Definitions: "
              << bestiary.getDefinitionCount() << '\n';

    std::cout << "Goblin pointer is empty: "
              << (goblin == nullptr) << '\n';

    std::cout << "Looking for 'gObLiN'.\n";

    if(auto* goblin = bestiary.findByName("gObLiN"))
    {
        std::cout << goblin->getName() << " was found.\n";
    }else
    {
        std::cout << "Definition not found.\n";
    }

    auto* goblinById = bestiary.findById(goblinId);

    if(goblinById != nullptr)
    {
        std::cout << goblinId.toString() << " was found!\n";
        std::cout << "Name: " << goblinById->getName() << '\n';
    }else
    {
        std::cout << "Definition not found.\n";
    }

    auto removedGoblin = bestiary.removeDefinition(goblinId);

    if(removedGoblin)
    {
        std::cout << "Removed: "
                  << removedGoblin->getName() << '\n';
    }

    std::cout << "Definitions: "
              << bestiary.getDefinitionCount() << '\n';

    auto missingGoblin = bestiary.removeDefinition(goblinId);

    if(!missingGoblin)
        std::cout << "Definition not found.\n";         

    try
    {
        auto anotherGoblin = std::make_unique<TestDefinition>(
            "GOBLIN",
            "Another goblin."
        );

        bestiary.addDefinition(std::move(anotherGoblin));
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "Duplicate rejected "
                  << e.what() << '\n';
    }

    try
    {
        std::unique_ptr<Definition> emptyDefinition;

        bestiary.addDefinition(std::move(emptyDefinition));
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "Null rejected: " << e.what() << '\n';
    }

    std::cout << "Definitions: "
              << bestiary.getDefinitionCount() << '\n';

    TestDefinition goblin(
        "Goblin",
        "A small, cunning humanoid.",
        std::nullopt,
        ImageAsset{ImageFormat::PNG}
    );

    std::cout << "ID: " << goblin.getId().toString() << '\n';
    std::cout << "Name: " << goblin.getName() << '\n';
    std::cout << "Description: " << goblin.getDescription() << '\n';
    std::cout << "Type: " << goblin.getType() << '\n';

    std::cout << "Has provenance: "
              << goblin.getProvenance().has_value() << '\n';
    std::cout << "Has Image: "
              << goblin.getImage().has_value() << '\n';

    if(goblin.getImage().has_value())
    {
        std::cout << "Goblin has an image.\n";
        std::cout << "Image format: "
                  << static_cast<int>(goblin.getImage()->format)
                  << '\n';
    }

    //TestDefinition invalid("");   //  Not working Test Definition

    try
    {
        TestDefinition invalid("   ");
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "Caught exception: " << e.what() << '\n';
    }
    */

    return 0;
}
