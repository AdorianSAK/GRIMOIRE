#pragma once

#include "grimoire/core/id.hpp"
#include "grimoire/collections/definition.hpp"

#include <chrono>
#include <memory>
#include <vector>
#include <algorithm>

namespace grimoire::collections
{
	class Collection
	{
	private:
		const core::Id id;

		std::string name;
		std::string description;

		const std::chrono::system_clock::time_point createdAt;

		std::vector<std::unique_ptr<Definition>> definitions;
		void sortDefinitions();

	public:
		Collection(
			const std::string& name,
			const std::string& description = ""
		);

		const core::Id& getId() const;
		const std::string& getName() const;
		const std::string& getDescription() const;
		const std::chrono::system_clock::time_point& getCreatedAt() const;

		std::size_t getDefinitionCount() const;

		void addDefinition(std::unique_ptr<Definition> definition);

		Definition* findByName(const std::string& name);
		Definition* findById(const core::Id& id);

		std::unique_ptr<Definition> removeDefinition(const core::Id& id);

		bool renameDefinition(
			const core::Id& id,
			const std::string& newName
		);
	};
}