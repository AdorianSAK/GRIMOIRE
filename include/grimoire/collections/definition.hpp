#pragma once

#include "grimoire/core/id.hpp"
#include "grimoire/core/provenance.hpp"

#include <chrono>
#include <optional>
#include <string>

namespace grimoire::collections
{
	class Definition
	{
	protected:
		core::Id id;

		std::string name;
		std::string description;

		std::chrono::system_clock::time_point createdAt;

		std::optional<core::Provenance> provenance;

	public:
		Definition(
			const std::string& name,
			const std::string& description = "",
			std::optional<core::Provenance> provenance = std::nullopt
		);

		virtual ~Definition() = default;

		virtual std::string getType() const = 0;

		const core::Id& getId() const;
		const std::string& getName() const;
		const std::string& getDescription() const;

		const std::chrono::system_clock::time_point& getCreatedAt() const;
		const std::optional<core::Provenance>& getProvenance() const;
	};
}