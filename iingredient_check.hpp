#pragma once

#include "recipe.hpp"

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

        if (requirements.empty())
        {
            return false;
        }

        for (const auto& requirement : requirements)
        {
            if (requirement.ingredient.expired())
            {
                return false;
            }
        }

        return true;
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
        if (requirements.empty())
        {
            return false;
        }

        bool hasBase = false;
        for (const auto& requirement : requirements)
        {
            if (requirement.type != Ingredient::Type::eBase)
            {
                continue; // топпинги и лёд не проверяем
            }
            hasBase = true;
            if (requirement.ingredient.expired())
            {
                return false; // основа должна быть жива
            }
        }
        return hasBase;
    }

    [[nodiscard]] std::string_view ErrorMessage() const override
    {
        return "Отсутствует обязательная основа.";
    }
};

} // namespace vending