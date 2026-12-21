#pragma once

#include "grimoire/collections/definition.hpp"

#include <memory>
#include <string>

namespace test
{
	class TestDefinition : public grimoire::collections::Definition
	{
	public:
		using Definition::Definition;

		std::string getType() const override
		{
			return "TestDefinition";
		}

		std::unique_ptr<grimoire::collections::Definition> clone(
			const std::string& newName,
			const grimoire::core::Provenance& provenance
		)const override
		{
			return std::make_unique<TestDefinition>(
				newName,
				getDescription(),
				provenance,
				getImage()
			);
		}
	};
}