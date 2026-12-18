#include "test_support/test_runner.hpp"

void registerCollectionSerializerTests(test::TestRunner& runner)
{
	runner.add(
		"CollectionSerializer placeholder",
		[]()
		{
			REQUIRE(true);
		}
	);
}