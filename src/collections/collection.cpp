#include "grimoire/collections/collection.hpp"

#include <chrono>
#include <stdexcept>
#include <algorithm>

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

		bool naturalLess(
			const std::string& lhs,
			const std::string& rhs
		)
		{
			std::size_t i = 0;
			std::size_t j = 0;

			while(i < lhs.size() && j < rhs.size())
			{
				if(std::isdigit(static_cast<unsigned char>(lhs[i])) &&
				   std::isdigit(static_cast<unsigned char>(rhs[j])))
				{
					std::size_t startI = i;
					std::size_t startJ = j;

					while(i < lhs.size() && std::isdigit(static_cast<unsigned char>(lhs[i])))
						i ++;

					while(j < rhs.size() && std::isdigit(static_cast<unsigned char>(rhs[j])))
						j ++;

					std::size_t significantI = startI;
					std::size_t significantJ = startJ;

					while(significantI < i && lhs[significantI] == '0')
						significantI ++;

					while(significantJ < j && rhs[significantJ] == '0')
						significantJ ++;

					std::size_t lengthI = i - significantI;
					std::size_t lengthJ = j - significantJ;

					if(lengthI != lengthJ)
						return lengthI < lengthJ;

					int comparison = lhs.compare(
						significantI, lengthI,
						rhs, significantJ, lengthJ
					);

					if(comparison != 0)
						return comparison < 0;

					std::size_t zerosI = significantI - startI;
					std::size_t zerosJ = significantJ - startJ;

					if(zerosI != zerosJ)
						return zerosI > zerosJ;
				}else
				{
					if(lhs[i] != rhs[j])
						return lhs[i] < rhs[j];

					i ++;
					j ++;
				}
			}

			return lhs.size() < rhs.size();
		}

		bool isValidName(const std::string& name)
		{
			return !name.empty() &&
				   name.find_first_not_of(" \t\n\r") != std::string::npos;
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
		//if(name.empty() ||
		//	name.find_first_not_of(" \t\n\r") == std::string::npos)
		if(!isValidName(name))
			throw std::invalid_argument("Collection name cannot be empty.");
	}

	Collection::Collection(
		const core::Id& id,
		const std::string& name,
		const std::string& description,
		const std::chrono::system_clock::time_point& createdAt
	)
		:	id(id),
			name(name),
			description(description),
			createdAt(createdAt)
	{
		if(!isValidName(name))
			throw std::invalid_argument("Collection name cannot be empty.");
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
			if(existing->getId() == definition->getId())
				throw std::invalid_argument(
					"A definition with this ID already exist."
				);

			if(normalizeName(existing->getName()) ==
				normalizeName(definition->getName()))
				throw std::invalid_argument(
					"A definition with this name already exists."
				);
		}

		definitions.push_back(std::move(definition));
		sortDefinitions();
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

	const Definition* Collection::findByName(const std::string& name) const
	{
		const std::string target = normalizeName(name);

		for(const auto& definition : definitions)
		{
			if(normalizeName(definition->getName()) == target)
				return definition.get();
		}

		return nullptr;
	}

	const Definition* Collection::findById(const core::Id& id) const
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
		//if(newName.empty() ||
			//newName.find_first_not_of(" \t\n\r") == std::string::npos)
		if(!isValidName(newName))
			throw std::invalid_argument("Definition name cannot be empty.");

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
		sortDefinitions();

		return true;
	}

	void Collection::sortDefinitions()
	{
		std::sort(
			definitions.begin(),
			definitions.end(),
			[](const auto& a, const auto& b)
			{
				//return a->getName() < b->getName();
				return naturalLess(a->getName(), b->getName());
			}
		);
	}

	Definition* Collection::getDefinitionAt(std::size_t index)
	{
		if(index >= definitions.size())
			return nullptr;

		return definitions[index].get();
	}

	const Definition* Collection::getDefinitionAt(std::size_t index) const
	{
		if(index >= definitions.size())
			return nullptr;

		return definitions[index].get();
	}

	void Collection::setDescription(const std::string& description)
	{
		this->description = description;
	}

	void Collection::rename(const std::string& newName)
	{
		if(!isValidName(newName))
			throw std::invalid_argument("Collection name cannot be empty.");

		this->name = newName;
	}

	void Collection::reserveDefinitionSlot()
	{
		definitions.reserve(definitions.size() + 1);
	}

	//	Temporal iterator
	/*
	const std::vector<std::unique_ptr<Definition>>&
	Collection::getDefinitions() const
	{
		return definitions;
	}
	*/
}