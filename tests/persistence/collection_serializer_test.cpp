#include "test_support/test_runner.hpp"
#include "test_support/test_definition.hpp"

#include "grimoire/persistence/collection_serializer.hpp"
#include "grimoire/persistence/definition_factory.hpp"

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

namespace
{
	using namespace grimoire;

	std::chrono::system_clock::time_point restoreTimeStamp(
		std::int64_t timestamp
	)
	{
		return std::chrono::system_clock::time_point{
			std::chrono::duration_cast<
				std::chrono::system_clock::duration
			>(
				std::chrono::milliseconds{timestamp}
			)
		};
	}

	persistence::DefinitionFactory makeDefinitionFactory()
	{
		persistence::DefinitionFactory factory;

		factory.registerType(
			"TestDefinition",
			[](const nlohmann::json& data)
				-> std::unique_ptr<collections::Definition>
			{
				const auto id = core::Id::fromString(
					data.at("id").get<std::string>()
				);

				const auto name = data.at("name").get<std::string>();
				const auto description =
					data.at("description").get<std::string>();

				const auto createdAt = restoreTimeStamp(
					data.at("created_at").get<std::int64_t>()
				);

				std::optional<core::Provenance> provenance;

				if(!data.at("provenance").is_null())
				{
					const auto& source = data.at("provenance");

					provenance = core::Provenance{
						core::Id::fromString(
							source.at("source_id").get<std::string>()
						),
						core::Id::fromString(
							source.at("source_collection_id").get<std::string>()
						),
						source.at("source_name").get<std::string>(),
						source.at("source_collection_name").get<std::string>(),
						restoreTimeStamp(
							source.at("copied_at").get<std::int64_t>()
						)
					};
				}

				std::optional<collections::ImageAsset> image;

				if(!data.at("image").is_null())
				{
					const auto format =
						data.at("image").at("format").get<std::string>();

					if(format == "png")
						image = collections::ImageAsset{
							collections::ImageFormat::PNG
						};

					else if(format == "jpeg")
						image = collections::ImageAsset{
							collections::ImageFormat::JPEG
						};

					else if(format == "webp")
						image = collections::ImageAsset{
							collections::ImageFormat::WEBP
						};
					else
						throw std::invalid_argument("Unknown image format.");
				}

				return std::make_unique<test::TestDefinition>(
					id,
					name,
					description,
					createdAt,
					provenance,
					image
				);
			}
		);

		return factory;
	}

	std::int64_t toMilliseconds(
		const std::chrono::system_clock::time_point& timestamp
	)
	{
		return std::chrono::duration_cast<std::chrono::milliseconds>(
			timestamp.time_since_epoch()
		).count();
	}
}

void registerCollectionSerializerTests(test::TestRunner& runner)
{
	runner.add(
		"CollectionSerializer round-trip",
		[]()
		{
			using namespace grimoire;

			//	Arrange: create a collection.
			collections::Collection original(
				"DnD_5e",
				"Dungeons & Dragons 5th Edition"
			);

			//	Create provenance metadata.
			core::Provenance provenance{
				core::Id::generate(),
				core::Id::generate(),
				"Goblin",
				"DnD_5e",
				std::chrono::system_clock::now()
			};

			//	Create a definition with optional metadata.
			auto goblin = std::make_unique<test::TestDefinition>(
				"Goblin (1)",
				"A small, cunning humanoid.",
				provenance,
				collections::ImageAsset{
					collections::ImageFormat::WEBP
				}
			);

			original.addDefinition(std::move(goblin));

			//	Act: serialize deserialize.
			const auto json =
				persistence::CollectionSerializer::serialize(original);

			const auto factory = makeDefinitionFactory();

			auto restored =
				persistence::CollectionSerializer::deserialize(
					json,
					factory
				);

			//	Assert: collection data.
			REQUIRE(restored != nullptr);
			REQUIRE(restored->getId() == original.getId());
			REQUIRE(restored->getName() == original.getName());
			REQUIRE(restored->getDescription() == original.getDescription());

			REQUIRE(
				toMilliseconds(restored->getCreatedAt()) ==
				toMilliseconds(original.getCreatedAt())
			);

			//	Assert: definitions.
			REQUIRE(restored->getDefinitionCount() == 1);

			const auto* restoredGoblin = restored->getDefinitionAt(0);

			REQUIRE(restoredGoblin != nullptr);
			REQUIRE(restoredGoblin->getId() == original.getDefinitionAt(0)->getId());
			REQUIRE(restoredGoblin->getName() == "Goblin (1)");
			REQUIRE(restoredGoblin->getDescription() == "A small, cunning humanoid.");
			REQUIRE(restoredGoblin->getType() == "TestDefinition");

			REQUIRE(
				toMilliseconds(restoredGoblin->getCreatedAt()) ==
				toMilliseconds(original.getDefinitionAt(0)->getCreatedAt())
			);

			//	Assert: provenance.
			REQUIRE(restoredGoblin->getProvenance().has_value());

			const auto& restoredProvenance =
				*restoredGoblin->getProvenance();

			REQUIRE(restoredProvenance.sourceId == provenance.sourceId);
			REQUIRE(
				restoredProvenance.sourceCollectionId ==
				provenance.sourceCollectionId
			);
			REQUIRE(restoredProvenance.sourceName == provenance.sourceName);
			REQUIRE(
				restoredProvenance.sourceCollectionName ==
				provenance.sourceCollectionName
			);

			REQUIRE(
				toMilliseconds(restoredProvenance.copiedAt) ==
				toMilliseconds(provenance.copiedAt)
			);

			//	Assert: image metadata.
			REQUIRE(restoredGoblin->getImage().has_value());
			REQUIRE(
				restoredGoblin->getImage()->format ==
				collections::ImageFormat::WEBP
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects non-object JSON",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			const nlohmann::json invalidData = nullptr;

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects unsuported format version",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			nlohmann::json invalidData = {
				{"format_version", 999},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test"},
				{"description", "Test Collection"},
				{"created_at", 0},
				{"definitions", nlohmann::json::array()}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"CollectionSerializer rehects invalid collection ID",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			nlohmann::json invalidData = {
				{"format_version", 1},
				{"id", "this-is-not-a-valid-uuid"},
				{"name", "Test"},
				{"description", "Test collection"},
				{"created_at", 0},
				{"definitions", nlohmann::json::array()}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects unknow definition type",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			nlohmann::json invalidData = {
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test"},
				{"description", "Test Collection"},
				{"created_at", 0},
				{
					"definitions",
					nlohmann::json::array({
						{
							{"type", "UnknownDefinition"},
							{"id", grimoire::core::Id::generate().toString()},
							{"name", "Goblin"},
							{"description", "A small humanoid."},
							{"created_at", 0},
							{"provenance", nullptr},
							{"iamge", nullptr}
						}
					})
				}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects missing required fields",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			nlohmann::json invalidData{
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test"},
				//	description is intentionally missing.
				{"created_at", 0},
				{"definitions", nlohmann::json::array()}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				nlohmann::json::out_of_range
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects malformed definition data.",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			nlohmann::json invalidData = {
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test"},
				{"description", "Test collection"},
				{"created_at", 0},
				{
					"definitions",
					nlohmann::json::array({
						{
							{"type", "TestDefinition"},
							{"id", grimoire::core::Id::generate().toString()},
							{"name", "Goblin"}
							//	Missing description, created_at, provenance and image.
						}
					})
				}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				nlohmann::json::out_of_range
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects non-array definitions",
		[]()
		{
			auto factory = makeDefinitionFactory();

			nlohmann::json data = {
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test Collection"},
				{"description", "A test collection."},
				{"created_at", 0},
				{"definitions", {
					{"first", {
						{"type", "TestDefinition"}
					}}
				}}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					data,
					factory
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects duplicate definition IDs",
		[]()
		{
			auto factory = makeDefinitionFactory();

			const auto duplicateId = grimoire::core::Id::generate().toString();

			nlohmann::json definition = {
				{"type", "TestDefinition"},
				{"id", duplicateId},
				{"name", "Goblin"},
				{"description", "A small creature."},
				{"created_at", 0},
				{"provenance", nullptr},
				{"image", nullptr}
			};

			nlohmann::json data = {
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test Collection"},
				{"description", "A test collection."},
				{"created_at", 0},
				{"definitions", nlohmann::json::array({
					definition,
					definition
				})}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					data,
					factory
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects duplicate definition names",
		[]()
		{
			auto factory = makeDefinitionFactory();

			const auto makeDefinition = [](
				const std::string& id,
				const std::string& name
			)
			{
				return nlohmann::json{
					{"type", "TestDefinition"},
					{"id", id},
					{"name", name},
					{"description", "A small creature."},
					{"created_at", 0},
					{"provenance", nullptr},
					{"image", nullptr}
				};
			};

			nlohmann::json data ={
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test Collection"},
				{"description", "A test collection."},
				{"created_at", 0},
				{"definitions", nlohmann::json::array({
					makeDefinition(
						grimoire::core::Id::generate().toString(),
						"Goblin"
					),
					makeDefinition(
						grimoire::core::Id::generate().toString(),
						"gObLiN"
					)
				})}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					data,
					factory
				),
				std::invalid_argument
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects non-string collection name",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			nlohmann::json invalidData = {
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", 42},
				{"description", "Test Collection"},
				{"created at", 0},
				{"definitions", nlohmann::json::array()}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				nlohmann::json::type_error
			);
		}
	);

	runner.add(
		"CollectionSerializer rejects non-integer timestamp",
		[]()
		{
			const auto factory = makeDefinitionFactory();

			nlohmann::json invalidData = {
				{"format_version", 1},
				{"id", grimoire::core::Id::generate().toString()},
				{"name", "Test Collection"},
				{"description", "Test Collection"},
				{"created_at", "yesterday"},
				{"definitions", nlohmann::json::array()}
			};

			REQUIRE_THROWS_AS(
				grimoire::persistence::CollectionSerializer::deserialize(
					invalidData,
					factory
				),
				nlohmann::json::type_error
			);
		}
	);
}

/*
#include "test_support/test_runner.hpp"

void registerCollectionSerializerTests(test::TestRunner& runner)
{
	runner.add(
		"CollectionSerializer placeholder",
		[]()
		{
			REQUIRE(true);
		}
	);
}
*/