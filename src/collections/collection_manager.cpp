#include "grimoire/collections/collection_manager.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <memory>
#include <stdexcept>

namespace grimoire::collections
{
	Collection& CollectionManager::createCollection(
		const std::string& name,
		const std::string& description
	)
	{
		//	Check whether a Collection with this name already exists.
		for(const auto& collection : collections)
		{
			if(collection->getName() == name)
			{
				throw std::invalid_argument(
					"A collection with this name already exists."
				);
			}
		}

		auto collection = std::make_unique<Collection>(
			name,
			description
		);

		Collection& result = *collection;

		collections.push_back(std::move(collection));

		return result;
	}

	Collection* CollectionManager::findById(const core::Id& id)
	{
		for(const auto& collection : collections)
		{
			if(collection->getId() == id)
			{
				return collection.get();
			}
		}

		return nullptr;
	}
}