#pragma once

#include "recipe.hpp"

#include <algorithm>
#include <string_view>

namespace vending
{

// Контракт: как проверять рецепт перед приготовлением
class IIngredientCheckPolicy
{
public:
    virtual ~IIngredientCheckPolicy() noexcept = default;
    virtual bool Check(const Recipe& recipe) const = 0;
    [[nodiscard]] virtual std::string_view ErrorMessage() const = 0;
};


class StrictCheckPolicy final : public IIngredientCheckPolicy
{
public:
    bool Check(const Recipe& recipe) const override
    {
        const auto& requirements = recipe.GetRequirements();
        return !requirements.empty() &&
            std::ranges::all_of(requirements, [](const auto& requirement) {
                return !requirement.ingredient.expired();
            });
    }

    [[nodiscard]] std::string_view ErrorMessage() const override
    {
        return "Один или несколько ингредиентов отсутствуют.";
    }
};

class AllowMissingToppingPolicy final : public IIngredientCheckPolicy
{
public:
    bool Check(const Recipe& recipe) const override
    {
        const auto& requirements = recipe.GetRequirements();
        const auto isBase = [](const auto& requirement) {
            return requirement.type == Ingredient::Type::eBase;
        };
        return std::ranges::any_of(requirements, isBase) &&
            std::ranges::all_of(requirements, [&isBase](const auto& requirement) {
                return !isBase(requirement) || !requirement.ingredient.expired();
            });
    }

    [[nodiscard]] std::string_view ErrorMessage() const override
    {
        return "Отсутствует обязательная основа.";
    }
};

} // namespace vending