#include "test_support/test_runner.hpp"
#include "test_support/test_definition.hpp"

#include "grimoire/persistence/definition_factory.hpp"

#include <memory>
#include <string>

void registerDefinitionFactoryTests(test::TestRunner& runner)
{
	/*	
	runner.add(
		"DefinitionFactory placeholder",
		[]()
		{
			REQUIRE(true);
		}
	);
	*/
	
	runner.add(
		"DefinitionFactory registers and creates definition",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			//	Arrange: register a creator.
			factory.registerType(
				"TestDefinition",
				[](const nlohmann::json& data)
					-> std::unique_ptr<grimoire::collections::Definition>
				{
					return std::make_unique<test::TestDefinition>(
						data.at("name").get<std::string>(),
						data.at("description").get<std::string>()
					);
				}
			);

			//	Act: request an instance.
			const nlohmann::json data = {
				{"type", "TestDefinition"},
				{"name", "Goblin"},
				{"description", "A small, cunning humanoid."}
			};

			auto definition = factory.create(data);

			//	Assert: verify the resulting object.
			REQUIRE(definition != nullptr);
			REQUIRE(definition->getType() == "TestDefinition");
			REQUIRE(definition->getName() == "Goblin");
			REQUIRE(
				definition->getDescription() ==
				"A small, cunning humanoid."
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects empty type name",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			REQUIRE_THROWS_AS(
				factory.registerType(
					"",
					[](const nlohmann::json&)
						-> std::unique_ptr<grimoire::collections::Definition>
					{
						return nullptr;
					}
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects empty creator",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			grimoire::persistence::DefinitionFactory::Creator creator;

			REQUIRE_THROWS_AS(
				factory.registerType("TestDefinition", creator),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects duplicate type registration",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			const auto creator = [] (const nlohmann::json&)
				-> std::unique_ptr<grimoire::collections::Definition>
			{
				return std::make_unique<test::TestDefinition>("Goblin");
			};

			factory.registerType("TestDefinition", creator);

			REQUIRE_THROWS_AS(
				factory.registerType("TestDefinition", creator),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects non-object JSON",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			const nlohmann::json invalidData = nullptr;

			REQUIRE_THROWS_AS(
				factory.create(invalidData),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects unknown type",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			const nlohmann::json data = {
				{"type", "UnknowDefinition"},
				{"name", "Goblin"}
			};

			REQUIRE_THROWS_AS(
				factory.create(data),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects missing type field",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			const nlohmann::json data = {
				{"name", "Goblin"},
				{"description", "A small humanoid."}
			};

			REQUIRE_THROWS_AS(
				factory.create(data),
				nlohmann::json::out_of_range
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects null creator result",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			factory.registerType(
				"TestDefinition",
				[](const nlohmann::json&)
					-> std::unique_ptr<grimoire::collections::Definition>
				{
					return nullptr;
				}
			);

			const nlohmann::json data = {
				{"type", "TestDefinition"}
			};

			REQUIRE_THROWS_AS(
				factory.create(data),
				std::runtime_error
			);
		}
	);

	runner.add(
		"DefinitionFactory rejects non-string type",
		[]()
		{
			grimoire::persistence::DefinitionFactory factory;

			const nlohmann::json data = {
				{"type", 42}
			};

			REQUIRE_THROWS_AS(
				factory.create(data),
				nlohmann::json::type_error
			);
		}
	);
}