#include "grimoire/collections/definition.hpp"
#include "grimoire/collections/image_asset.hpp"

#include <optional>
#include <stdexcept>
#include <utility>

namespace grimoire::collections
{
	Definition::Definition(
		const std::string& name,
		const std::string& description,
		std::optional<core::Provenance> provenance,
		std::optional<ImageAsset> image
	)
		:id(core::Id::generate()),
		name(name),
		description(description),
		createdAt(std::chrono::system_clock::now()),
		provenance(std::move(provenance)),
		image(std::move(image))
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

	const std::optional<ImageAsset>& Definition::getImage() const
	{
		return image;
	}

	void Definition::setDescription(const std::string& description)
	{
		this->description = description;
	}
}