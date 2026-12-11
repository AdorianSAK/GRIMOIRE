#pragma once

#include "grimoire/collections/collection.hpp"

#include <memory>
#include <vector>
#include <string>
#include <cstddef>

namespace grimoire::collections
{
	class CollectionManager
	{
	private:
		std::vector<std::unique_ptr<Collection>> collections;

	public:
		CollectionManager() = default;

		Collection& createCollection(
			const std::string& name,
			const std::string& description = ""
		);

		Collection* findById(const core::Id& id);
		const Collection* findById(const core::Id& id) const;

		Collection* findByName(const std::string& name);
		const Collection* findByName(const std::string& name) const;

		bool renameCollection(
			const core::Id& id,
			const std::string& newName
		);

		std::unique_ptr<Collection> removeCollection(const core::Id& id);

		std::size_t getCollectionCount() const;

		Collection* getCollectionAt(std::size_t index);
		const Collection* getCollectionAt(std::size_t index) const;

		bool transferDefinition(
			const core::Id& definitionId,
			const core::Id& sourceCollectionId,
			const core::Id& destinationCollectionId
		);

		bool copyDefinition(
			const core::Id& definitionId,
			const core::Id& sourceCollectionId,
			const core::Id& destinationCollectionId
		);

		Collection* findCollectionContainingDefinition(
			const core::Id& definitionId
		);

		const Collection* findCollectionContainingDefinition(
			const core::Id& definitionId
		) const;
	};

}