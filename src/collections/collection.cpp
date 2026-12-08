#include "grimoire/collections/collection.hpp"

#include <chrono>
#include <stdexcept>

namespace grimoire::collections
{
	namespace
	{
		std::string normalizeName(const std::string& name)
		{
			std::string result = name;

			std::transform(
				result.begin(),
				result.end(),
				result.begin(),
				[](unsigned char c)
				{
					return std::tolower(c);
				}
			);

			return result;
		}
	}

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

	void Collection::addDefinition(std::unique_ptr<Definition> definition)
	{
		if(!definition)
			throw std::invalid_argument("Cannot add a null Definition.");

		for(const auto& existing : definitions)
		{
			if(normalizeName(existing->getName()) ==
				normalizeName(definition->getName()))
				throw std::invalid_argument(
					"A definition with this name already exists."
				);
		}

		definitions.push_back(std::move(definition));
	}

	Definition* Collection::findByName(const std::string& name)
	{
		const std::string target = normalizeName(name);

		for(const auto& definition : definitions)
		{
			if(normalizeName(definition->getName()) == target)
				return definition.get();
		}

		return nullptr;
	}

	Definition* Collection::findById(const core::Id& id)
	{
		for(const auto& definition : definitions)
		{
			if(definition->getId() == id)
				return definition.get();
		}

		return nullptr;
	}

	std::unique_ptr<Definition> Collection::removeDefinition(
		const core::Id& id
	)
	{
		for(auto it = definitions.begin(); it != definitions.end(); it ++)
		{
			if((*it)->getId() == id)
			{
				auto removed = std::move(*it);

				definitions.erase(it);

				return removed;
			}
		}

		return nullptr;
	}

	bool Collection::renameDefinition(
		const core::Id& id,
		const std::string& newName
	)
	{
		if(newName.empty() ||
			newName.find_first_not_of(" \t\n\r") == std::string::npos)
		{
			throw std::invalid_argument(
				"Definition name cannot be empty"
			);
		}

		Definition* target = findById(id);

		if(target == nullptr)
			return false;

		for(const auto& definition : definitions)
		{
			if(definition->getId() != id &&
				normalizeName(definition->getName()) ==
				normalizeName(newName))
			{
				throw std::invalid_argument(
					"A definition with this name already exists."
				);
			}
		}

		target->name = newName;

		return true;
	}

	void Collection::sortDefinitions()
	{
		std::sort(
			definitions.begin(),
			
		);
	}
}