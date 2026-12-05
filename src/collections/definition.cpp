#include "grimoire/collections/definition.hpp"

#include <chrono>
#include <cstdlib>
#include <stdexcept>
#include <utility>

namespace grimoire::collections
{
	Definition::Definition(
		const std::string& name,
		const std::string& description,
		std::optional<core::Provenance> provenance
	)
		:id(core::Id::generate()),
		name(name),
		description(description),
		createdAt(std::chrono::system_clock::now()),
		provenance(std::move(provenance))
	{
		if(name.empty() || name.find_first_not_of(" \t\n\r") == std::string::npos)
			throw std::invalid_argument("Definition name cannot be empty.");
	}

	const core::Id& Definition::getId() const
	{
		return id;
	}

	const std::string& Definition::getName() const
	{
		return name;
	}

	const std::string& Definition::getDescription() const
	{
		return description;
	}

	const std::chrono::system_clock::time_point& Definition::getCreatedAt() const
	{
		return createdAt;
	}

	const std::optional<core::Provenance>& Definition::getProvenance() const
	{
		return provenance;
	}
}