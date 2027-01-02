#include "grimoire/collections/collection_manager.hpp"
#include "test_support/test_runner.hpp"

void registerCollectionManagerTests(test::TestRunner& runner)
{
	runner.add(
		"CollectionManager creates a collection.",
		[]()
		{
			grimoire::collections::CollectionManager manager;

			auto& collection = manager.createCollection(
				"D&D 5e",
				"Dungeons and Dragons fith edition."
			);

			REQUIRE(collection.getName() == "D&D 5e");
			REQUIRE(collection.getDescription() ==
				"Dungeons and Dragons fith edition.");
			REQUIRE(manager.getCollectionCount() == 1);
		}
	);
}