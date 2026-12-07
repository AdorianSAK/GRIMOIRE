#include "grimoire/collections/collection.hpp"

#include <chrono>
#include <stdexcept>

namespace grimoire::collections
{
	Collection::Collection(
		const std::string& name,
		const std::string& description
	)
		: id(core::Id::generate()),
		  name(name),
		  description(description),
		  createdAt(std::chrono::system_clock::now())
	{
		if(name.empty() ||
			name.find_first_not_of(" \t\n\r") == std::string::npos)
		{
			throw std::invalid_argument("Collection name canno be empty");
		}
	}

	const core::Id& Collection::getId() const
	{
		return id;
	}

	const std::string& Collection::getName() const
	{
		return name;
	}

	const std::string& Collection::getDescription() const
	{
		return description;
	}

	const std::chrono::system_clock::time_point& Collection::getCreatedAt() const
	{
		return createdAt;
	}

	std::size_t Collection::getDefinitionCount() const
	{
		return definitions.size();
	}
}