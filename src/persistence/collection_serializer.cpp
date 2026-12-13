#include "grimoire/persistence/collection_serializer.hpp"

namespace grimoire::persistence
{
    nlohmann::json CollectionSerializer::serialize(
        const collections::Collection& collection
    )
    {
        nlohmann::json data;

        data["forman_version"] = 1;
        data["id"] = collection.getId().toString();
        data["name"] = collection.getName();
        data["desciption"] = collection.getDescription();

        return data;;
    }
}