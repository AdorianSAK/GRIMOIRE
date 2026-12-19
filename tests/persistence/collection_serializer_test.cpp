#include "test_support/test_runner.hpp"
#include "test_support/test_definition.hpp"

#include "grimoire/persistence/collection_serializer.hpp"
#include "grimoire/persistence/definition_factory.hpp"

#include <chrono>
#include <cstdint>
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
				-> std::unique_ptr<colections::Definition>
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

				if(!data.at("proveance").is_null())
				{
					cosnt auto& source = data.at("proveance");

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
						iamge = collections::ImageAsset{
							collections::ImageFortmat::WEBP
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
}

void registerCollectionSerializerTests(test::TestRunner& runner)
{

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