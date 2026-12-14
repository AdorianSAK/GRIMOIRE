#pragma once

#include "grimoire/core/id.hpp"
#include "grimoire/collections/collection.hpp"
#include "grimoire/persistence/definition_factory.hpp"

#include <nlohmann/json.hpp>
#include <memory>

namespace grimoire::persistence
{
    class CollectionSerializer
    {
    public:
        static nlohmann::json serialize(
            const collections::Collection& collection
        );

        static std::unique_ptr<collections::Collection> deserialize(
            const nlohmann::json& data,
            const DefinitionFactory& factory
        );
    };
}