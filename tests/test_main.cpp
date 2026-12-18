#include "test_support/test_runner.hpp"
#include <iostream>

void registerCollectionSerializerTests(test::TestRunner& runner);
void registerDefinitionFactoryTests(test::TestRunner& runner);

int main()
{
    test::TestRunner runner;

    registerCollectionSerializerTests(runner);
    registerDefinitionFactoryTests(runner);
    //std::cout << "GRIMOIRE TEST\n";
    //std::cout << "=============\n";

    return runner.run();
}