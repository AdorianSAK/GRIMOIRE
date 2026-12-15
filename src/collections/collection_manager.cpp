#include "grimoire/collections/collection_manager.hpp"

#include <chrono>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <iostream>	//	Tmp include

namespace grimoire::collections
{
	namespace
	{
		/*
		std::string numberAvailableCheck(
			const std::string& originalName,
			std::size_t& counter,
			const Collection& destination
		)
		{
			if(!destination.findByName(originalName + "(" + std::to_string(counter) + ")"))
				return originalName + "(" + std::to_string(counter) + ")";

			return(numberAvailableCheck(
				originalName + "(" + std::to_string(counter ++) + ")", counter, destination)
			);
		}
		*/

		std::string generateCopyName(
			const std::string& originalName,
			const Collection& destination
		)
		{
			if(!destination.findByName(originalName))
				return originalName;

			std::size_t counter = 1;
			//std::string newCreatedName = originalName + " ("
			//						   + std::to_string(counter) + ")";

			//return numberAvailableCheck(originalName, counter, destination);

			while(destination.findByName(
					originalName + " (" + std::to_string(counter) + ")"))
			{
				counter ++;
			}
			return originalName + " (" + std::to_string(counter) + ")";
		}
	}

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

	const Collection* CollectionManager::findById(const core::Id& id) const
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

	Collection* CollectionManager::findByName(const std::string& name)
	{
		for(const auto& collection : collections)
		{
			if(collection->getName() == name)
				return collection.get();
		}

		return nullptr;
	}

	const Collection* CollectionManager::findByName(const std::string& name) const
	{
		for(const auto& collection : collections)
		{
			if(collection->getName() == name)
				return collection.get();
		}

		return nullptr;
	}

	bool CollectionManager::renameCollection(
		const core::Id& id,
		const std::string& newName
	)
	{
		Collection* target = findById(id);

		if(!target)
		{
			return false;
		}

		for(const auto& collection : collections)
		{
			if(collection->getId() != id &&
				collection->getName() == newName)
			{
				throw std::invalid_argument(
					"A collection with this name already exists."
				);
			}
		}

		target->rename(newName);

		return true;
	}

	std::unique_ptr<Collection> CollectionManager::removeCollection(
		const core::Id& id
	)
	{
		for(auto it = collections.begin(); it != collections.end(); it ++)
		{
			if((*it)->getId() == id)
			{
				auto removed = std::move(*it);

				collections.erase(it);

				return removed;
			}
		}

		return nullptr;
	}

	std::size_t CollectionManager::getCollectionCount() const
	{
		return collections.size();
	}

	Collection* CollectionManager::getCollectionAt(std::size_t index)
	{
		if(index >= collections.size())
			return nullptr;

		return collections[index].get();
	}

	const Collection* CollectionManager::getCollectionAt(std::size_t index) const
	{
		if(index >= collections.size())
			return nullptr;

		return collections[index].get();
	}

	bool CollectionManager::transferDefinition(
		const core::Id& definitionId,
		const core::Id& sourceCollectionId,
		const core::Id& destinationCollectionId
	)
	{
		Collection* source = findById(sourceCollectionId);
		Collection* destination = findById(destinationCollectionId);

		if(!source || !destination)
			return false;

		if(sourceCollectionId == destinationCollectionId)
			return false;

		Definition* definition = source->findById(definitionId);

		if(!definition)
			return false;

		if(destination->findByName(definition->getName()))
			throw std::invalid_argument(
				"A definition with this name already exists in the destination collection."
			);

		if(destination->findById(definitionId))
		{
			throw std::invalid_argument(
				"A Definition with this ID already exists in the destination Collection"
			);
		}

		destination->reserveDefinitionSlot();

		std::unique_ptr<Definition> transferred =
			source->removeDefinition(definitionId);

		if(!transferred)
			return false;

		destination->addDefinition(std::move(transferred));

		return true;
	}

	bool CollectionManager::copyDefinition(
		const core::Id& definitionId,
		const core::Id& sourceCollectionId,
		const core::Id& destinationCollectionId
	)
	{
		Collection* source = findById(sourceCollectionId);
		Collection* destination = findById(destinationCollectionId);

		if(!source || !destination)
			return false;

		Definition* original = source->findById(definitionId);

		if(!original)
			return false;

		const std::string newName = generateCopyName(
			original->getName(),
			*destination
		);

		const core::Provenance provenance{
			original->getId(),
			source->getId(),
			original->getName(),
			source->getName(),
			std::chrono::system_clock::now()
		};

		std::unique_ptr<Definition> copy = original->clone(
			newName,
			provenance
		);

		destination->reserveDefinitionSlot();
		destination->addDefinition(std::move(copy));

		return true;
	}

	Collection* CollectionManager::findCollectionContainingDefinition(
		const core::Id& definitionId
	)
	{
		for(const auto& collection : collections)
		{
			if(collection->findById(definitionId))
				return collection.get();
		}

		return nullptr;
	}

	const Collection* CollectionManager::findCollectionContainingDefinition(
		const core::Id& definitionId
	) const
	{
		for(const auto& collection : collections)
		{
			if(collection->findById(definitionId))
				return collection.get();
		}

		return nullptr;
	}
}