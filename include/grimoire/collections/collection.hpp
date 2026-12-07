#pragma once

#include "grimoire/core/id.hpp"
#include "grimoire/collections/definition.hpp"

#include <chrono>
#include <memory>
#include <vector>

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
	};
}