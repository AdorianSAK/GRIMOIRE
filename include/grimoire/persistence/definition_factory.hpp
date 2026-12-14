#pragma once

#include "grimoire/collections/definition.hpp"

#include <nlohmann/json.hpp>

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

namespace grimoire::persistence
{
    class DefinitionFactory
    {
    public:
        using Creator = std::function<
            std::unique_ptr<collections::Definition>(
                const nlohmann::json&
            )
        >;

        void registerType(
            const std::string& type,
            Creator creator
        );

        std::unique_ptr<collections::Definition> create(
            const nlohmann::json& data
        ) const;

    private:
        std::unordered_map<std::string, Creator> creators;
    };
}