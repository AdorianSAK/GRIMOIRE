#pragma once

#include "grimoire/collections/collection.hpp"

#include <memory>
#include <vector>
#include <string>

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
	};
}