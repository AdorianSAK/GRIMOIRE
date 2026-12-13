#include "grimoire/persistence/collection_serializer.hpp"

#include <chrono>
#include <cstdint>
#include <stdexcept>

namespace grimoire::persistence
{
    nlohmann::json CollectionSerializer::serialize(
        const collections::Collection& collection
    )
    {
        const auto timestamp =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                collection.getCreatedAt().time_since_epoch()
            ).count();

        nlohmann::json data;

        data["forman_version"] = 1;
        data["id"] = collection.getId().toString();
        data["name"] = collection.getName();
        data["desciption"] = collection.getDescription();
        data["created_at"] = timestamp;

        return data;;
    }

    std::unique_ptr<collections::Collection>
    CollectionSerializer::deserialize(const nlohmann::json& data)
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

        return std::make_unique<collections::Collection>(
            id,
            name,
            description,
            createdAt
        );
    }
}