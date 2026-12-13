#pragma once

#include "grimoire/core/id.hpp"
#include "grimoire/collections/definition.hpp"

#include <chrono>
#include <memory>
#include <vector>
//#include <algorithm>
#include <cstddef>
#include <string>

namespace grimoire::collections
{
	class CollectionManager;

	class Collection
	{
		friend class CollectionManager;
	private:
		const core::Id id;

		std::string name;
		std::string description;

		const std::chrono::system_clock::time_point createdAt;

		std::vector<std::unique_ptr<Definition>> definitions;
		void sortDefinitions();

		void reserveDefinitionSlot();

	public:
		Collection(
			const std::string& name,
			const std::string& description = ""
		);

		Collection(
			const core::Id& id,
			const std::string& name,
			const std::string& description,
			const std::chrono::system_clock::time_point& creatdAt
		);

		const core::Id& getId() const;
		const std::string& getName() const;
		const std::string& getDescription() const;
		const std::chrono::system_clock::time_point& getCreatedAt() const;

		std::size_t getDefinitionCount() const;

		void addDefinition(std::unique_ptr<Definition> definition);

		Definition* findByName(const std::string& name);
		Definition* findById(const core::Id& id);

		const Definition* findByName(const std::string& name) const;
		const Definition* findById(const core::Id& id) const;

		std::unique_ptr<Definition> removeDefinition(const core::Id& id);

		bool renameDefinition(
			const core::Id& id,
			const std::string& newName
		);

		Definition* getDefinitionAt(std::size_t index);

		const Definition* getDefinitionAt(std::size_t index) const;

		void setDescription(const std::string& description);
		void rename(const std::string& newName);

		//	Temporal Definition iterator
		//const std::vector<std::unique_ptr<Definition>>& getDefinitions() const;
	};
}