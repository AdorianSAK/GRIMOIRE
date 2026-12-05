#include <iostream>
#include "grimoire/core/id.hpp"
#include "grimoire/collections/definition.hpp"

int main()
{
    //std::cout << "GRIMOIRE v0.1.0\n";

    using grimoire::core::Id;

    Id first = Id::generate();
    Id second = Id::generate();

    std::cout << "First ID: " << first.toString() << '\n';
    std::cout << "Second ID: " << second.toString() << '\n';

    std::cout << "Are equal? " << (first == second) << '\n';

    //  ===     WARNING!    ===
    //  === TESTING CLASS   ===

    class TestDefinition : public grimoire::collections::Definition
    {
    public:
        using Definition::Definition;

        std::string getType() const override
        {
            return "Type";
        }
    };

    TestDefinition goblin("Goblin", "A small, cunning humanoid.");

    std::cout << "ID: " << goblin.getId().toString() << '\n';
    std::cout << "Name: " << goblin.getName() << '\n';
    std::cout << "Description: " << goblin.getDescription() << '\n';
    std::cout << "Type: " << goblin.getType() << '\n';

    std::cout << "Has provenance: "
              << goblin.getProvenance().has_value() << '\n';

    //TestDefinition invalid("");   //  Not working Test Definition

    try
    {
        TestDefinition invalid("   ");
    }
    catch(const std::invalid_argument& e)
    {
        std::cout << "Caught exception: " << e.what() << '\n';
    }

    return 0;
}
