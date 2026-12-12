#pragma once

#include "grimoire/core/id.hpp"
#include "grimoire/core/provenance.hpp"
#include "grimoire/collections/image_asset.hpp"

#include <chrono>
#include <optional>
#include <string>
#include <memory>

namespace grimoire::collections
{
	class Collection;

	class Definition
	{
		friend class Collection;

	protected:
		const core::Id id;

	private:
		std::string name;
		std::string description;

	protected:
		const std::chrono::system_clock::time_point createdAt;
		const std::optional<core::Provenance> provenance;
		const std::optional<ImageAsset> image;

	public:
		Definition(
			const std::string& name,
			const std::string& description = "",
			std::optional<core::Provenance> provenance = std::nullopt,
			std::optional<ImageAsset> image = std::nullopt
		);

		Definition(
			const core::Id& id,
			const std::string& name,
			const std::string& description,
			const std::chrono::system_clock::time_point& createdAt,
			std::optional<core::Provenance> provenance,
			std::optional<ImageAsset> image
		);

		virtual ~Definition() = default;

		virtual std::string getType() const = 0;

		const core::Id& getId() const;
		const std::string& getName() const;
		const std::string& getDescription() const;
		const std::chrono::system_clock::time_point& getCreatedAt() const;
		const std::optional<core::Provenance>& getProvenance() const;
		const std::optional<ImageAsset>& getImage() const;

		void setDescription(const std::string& description);

		virtual std::unique_ptr<Definition> clone(
			const std::string& newName,
			const core::Provenance& provenance
		) const = 0;
	};
}