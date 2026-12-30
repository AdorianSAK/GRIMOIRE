#include "grimoire/persistence/collection_serializer.hpp"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace grimoire::persistence
{
    namespace
    {
        nlohmann::json serializeDefinition(
            const collections::Definition& definition
        )
        {
            const auto timestamp =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    definition.getCreatedAt().time_since_epoch()
                ).count();

            nlohmann::json data;

            data["type"] = definition.getType();
            data["id"] = definition.getId().toString();
            data["name"] = definition.getName();
            data["description"] = definition.getDescription();
            data["created_at"] = timestamp;
            if(definition.getProvenance())
            {
                const auto& provenance = *definition.getProvenance();

                const auto copiedAt =
                    std::chrono::duration_cast<std::chrono::milliseconds>(
                        provenance.copiedAt.time_since_epoch()
                    ).count();

                data["provenance"] = {
                    {"source_id", provenance.sourceId.toString()},
                    {"source_collection_id", provenance.sourceCollectionId.toString()},
                    {"source_name", provenance.sourceName},
                    {"source_collection_name", provenance.sourceCollectionName},
                    {"copied_at", copiedAt}
                };
            }else
            {
                data["provenance"] = nullptr;
            }

            if(definition.getImage())
            {
                std::string format;

                switch(definition.getImage()->format)
                {
                case collections::ImageFormat::PNG:
                    format = "png"; break;
                case collections::ImageFormat::JPEG:
                    format = "jpeg";    break;
                case collections::ImageFormat::WEBP:
                    format = "webp";    break;
                default:
                    throw std::invalid_argument("Unsupported image format.");
                }

                data["image"] = {
                    {"format", format}
                };
            }else
            {
                data["image"] = nullptr;
            }

            return data;
        }
    }

    nlohmann::json CollectionSerializer::serialize(
        const collections::Collection& collection
    )
    {
        const auto timestamp =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                collection.getCreatedAt().time_since_epoch()
            ).count();

        nlohmann::json data;

        data["format_version"] = 1;
        data["id"] = collection.getId().toString();
        data["name"] = collection.getName();
        data["description"] = collection.getDescription();
        data["created_at"] = timestamp;

        data["definitions"] = nlohmann::json::array();

        for(std::size_t i = 0; i < collection.getDefinitionCount(); i ++)
        {
            const auto* definition = collection.getDefinitionAt(i);

            data["definitions"].push_back(
                serializeDefinition(*definition)
            );
        }

        return data;
    }

    std::unique_ptr<collections::Collection>
    CollectionSerializer::deserialize(
        const nlohmann::json& data,
        const DefinitionFactory& factory
    )
    {
        if(!data.is_object())
            throw std::invalid_argument("Collection data must be a JSON object.");

        const int version = data.at("format_version").get<int>();

        if(version != 1)
            throw std::invalid_argument("Unsupported Collection format version.");

        const auto id = core::Id::fromString(
            data.at("id").get<std::string>()
        );

        const auto name = data.at("name").get<std::string>();
        const auto description = data.at("description").get<std::string>();

        const auto timestamp = data.at("created_at").get<std::int64_t>();

        const auto createdAt =
            std::chrono::system_clock::time_point{
                std::chrono::duration_cast<std::chrono::system_clock::duration>(
                    std::chrono::milliseconds{timestamp}
                )
            };

        auto collection = std::make_unique<collections::Collection>(
            id,
            name,
            description,
            createdAt
        );

        const auto& definitions = data.at("definitions");

        if(!definitions.is_array())
            throw std::invalid_argument(
                "Collection definitions must be a JSON array."
            );

        for(const auto& definitionData : definitions)
        {
            auto definition = factory.create(definitionData);
            collection->addDefinition(std::move(definition));
        }

        return collection;
    }
}