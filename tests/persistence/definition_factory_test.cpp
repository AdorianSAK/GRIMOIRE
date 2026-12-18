#include "test_support/test_runner.hpp"

void registerDefinitionFactoryTests(test::TestRunner& runner)
{
	runner.add(
		"DefinitionFactory placeholder",
		[]()
		{
			REQUIRE(true);
		}
	);
}