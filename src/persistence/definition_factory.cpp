#include "grimoire/persistence/definition_factory.hpp"

#include <stdexcept>
#include <utility>

namespace grimoire::persistence
{
    void DefinitionFactory::registerType(
        const std::string& type,
        Creator creator
    )
    {
        if(type.empty())
            throw std::invalid_argument(
                "Deifinition type cannot be empty."
            );

        if(!creator)
            throw std::invalid_argument(
                "Definition creator cannot be empty."
            );

        const auto [it, inserted] = creators.emplace(
            type,
            std::move(creator)
        );

        if(!inserted)
            throw std::invalid_argument(
                "Definition type is already registered."
            );
    }

    std::unique_ptr<collections::Definition>
    DefinitionFactory::create(const nlohmann::json& data) const
    {
        if(!data.is_object())
            throw std::invalid_argument(
                "Definition data must be a JSON is_object."
            );

        const auto& type = data.at("type").get_ref<const std::string&>();

        const auto it = creators.find(type);

        if(it == creators.end())
            throw std::invalid_argument(
                "Definition type is not resgistered."
            );

        return it->second(data);
    }
}