#pragma once

#include "base_drink.hpp"
#include "container.hpp"
#include "vending_exceptions.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <iterator>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace vending
{

class DrinkOrder
{
public:
    enum class CupSize : std::size_t
    {
        eSmall,
        eMedium,
        eLarge
    };

    static constexpr std::array<double, 3> CupMultipliers{ 0.5, 1.0, 1.5 };

private:
    std::function<bool(const Recipe&)> m_ingredientCheck;
    std::function<std::string(const BaseDrink&, int)> m_receiptFormatter;

public:
    explicit DrinkOrder(std::function<bool(const Recipe&)> ingredientCheck)
        : m_ingredientCheck{ std::move(ingredientCheck) }
        , m_receiptFormatter{ [](const BaseDrink& drink, int volume) {
            return std::string(drink.GetName()) + " — " + std::to_string(volume) + " мл";
        } }
    {
        if (!m_ingredientCheck)
        {
            throw std::invalid_argument("Для заказа необходимо задать правило проверки.");
        }
    }

    void SetIngredientCheck(std::function<bool(const Recipe&)> ingredientCheck)
    {
        if (!ingredientCheck)
        {
            throw std::invalid_argument("Нельзя установить пустое правило проверки.");
        }
        m_ingredientCheck = std::move(ingredientCheck);
    }

    void SetReceiptFormatter(
        std::function<std::string(const BaseDrink&, int)> receiptFormatter)
    {
        if (!receiptFormatter)
        {
            throw std::invalid_argument("Нельзя установить пустой форматтер чека.");
        }
        m_receiptFormatter = std::move(receiptFormatter);
    }

    [[nodiscard]] std::string FormatReceipt(const BaseDrink& drink, int volume) const
    {
        if (!m_receiptFormatter)
        {
            throw std::logic_error("Форматтер чека не задан.");
        }
        return m_receiptFormatter(drink, volume);
    }

    [[nodiscard]] static std::vector<Recipe::Requirement> ScaleRequirements(
        const Recipe& recipe, CupSize size)
    {
        const double multiplier = CupMultipliers.at(static_cast<std::size_t>(size));
        std::vector<Recipe::Requirement> scaled;
        scaled.reserve(recipe.GetRequirements().size());
        std::ranges::transform(
            recipe.GetRequirements(),
            std::back_inserter(scaled),
            [multiplier](const Recipe::Requirement& requirement) {
                auto result = requirement;
                result.amount = static_cast<int>(std::lround(requirement.amount * multiplier));
                return result;
            });
        return scaled;
    }

    [[nodiscard]] static bool HasRequiredBases(
        std::span<const Recipe::Requirement> requirements)
    {
        return !requirements.empty() &&
            std::ranges::all_of(requirements, [](const Recipe::Requirement& requirement) {
                return requirement.type == Ingredient::Type::eBase &&
                    !requirement.ingredient.expired() &&
                    requirement.amount > 0;
            });
    }

    void ValidateRecipe(const Recipe& recipe) const
    {
        if (!m_ingredientCheck(recipe))
        {
            throw NoIngredientsAvailable(
                "Невозможно приготовить рецепт \"" + std::string(recipe.GetName()) +
                "\": отсутствует обязательный ингредиент.");
        }
    }

    void ConfirmOrder(
        const Recipe& recipe,
        const std::vector<std::shared_ptr<Container>>& containers) const
    {
        ValidateRecipe(recipe);

        std::ranges::for_each(recipe.GetRequirements(), [&containers](const auto& requirement) {
            const auto ingredient = requirement.ingredient.lock();
            if (!ingredient)
            {
                if (requirement.type == Ingredient::Type::eBase)
                {
                    throw NoIngredientsAvailable(
                        "Обязательный ингредиент рецепта больше недоступен.");
                }
                return;
            }

            const auto matches = [&ingredient](const std::shared_ptr<Container>& container) {
                return container && container->GetIngredient().get() == ingredient.get();
            };
            const auto found = std::ranges::find_if(containers, matches);
            if (found == containers.end())
            {
                throw NoIngredientsAvailable(
                    std::string(ingredient->GetName()) + ": контейнер не найден.");
            }
            if (std::ranges::count_if(containers, matches) > 1)
            {
                throw NoIngredientsAvailable(
                    std::string(ingredient->GetName()) + ": найдено больше одного контейнера.");
            }
            if ((*found)->GetAmount() < requirement.amount)
            {
                throw NoIngredientsAvailable(
                    std::string(ingredient->GetName()) + ": недостаточно остатка.");
            }
        });

        std::ranges::for_each(recipe.GetRequirements(), [&containers](const auto& requirement) {
            const auto ingredient = requirement.ingredient.lock();
            if (!ingredient)
            {
                return;
            }

            const auto found = std::ranges::find_if(
                containers, [&ingredient](const std::shared_ptr<Container>& container) {
                    return container && container->GetIngredient().get() == ingredient.get();
                });
            if (found != containers.end())
            {
                (*found)->Remove(requirement.amount);
            }
        });
    }
};

} // namespace vending
