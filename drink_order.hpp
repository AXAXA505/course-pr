#pragma once

#include "container.hpp"
#include "iingredient_check.hpp"
#include "vending_exceptions.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace vending
{

class DrinkOrder
{
private:
    std::unique_ptr<IIngredientCheckPolicy> m_checkPolicy;

public:
    explicit DrinkOrder(std::unique_ptr<IIngredientCheckPolicy> policy)
        : m_checkPolicy(std::move(policy))
    {
        if (!m_checkPolicy)
        {
            throw std::invalid_argument("Для заказа необходимо задать политику проверки.");
        }
    }

    // Заменяем политику во время выполнения
    void SetIngredientCheckPolicy(std::unique_ptr<IIngredientCheckPolicy> policy)
    {
        if (!policy)
        {
            throw std::invalid_argument("Нельзя установить пустую политику проверки.");
        }

        m_checkPolicy = std::move(policy);
    }

    // Проверяем рецепт перед приготовлением
    void ValidateRecipe(const Recipe& recipe) const
    {
        if (!m_checkPolicy->Check(recipe))
        {
            const std::string message = "Невозможно приготовить рецепт \"" +
                std::string(recipe.GetName()) + "\": " +
                std::string(m_checkPolicy->ErrorMessage());
            throw NoIngredientsAvailable(message);
        }
    }

    void ConfirmOrder(const Recipe& recipe, std::vector<Container>& containers) const
    {
        ValidateRecipe(recipe);

        // Сначала проверяем все остатки, ничего не списывая.
        for (const auto& requirement : recipe.GetRequirements())
        {
            auto ingredient = requirement.ingredient.lock();
            if (!ingredient)
            {
                if (requirement.type == Ingredient::Type::eBase)
                {
                    throw NoIngredientsAvailable(
                        "Обязательный ингредиент рецепта больше недоступен.");
                }
                continue;
            }

            Container* found = nullptr;
            for (auto& container : containers)
            {
                if (container.GetIngredient().get() == ingredient.get())
                {
                    if (found != nullptr)
                    {
                        throw NoIngredientsAvailable(
                            std::string(ingredient->GetName()) +
                            ": найдено больше одного контейнера.");
                    }
                    found = &container;
                }
            }

            if (found == nullptr)
            {
                throw NoIngredientsAvailable(
                    std::string(ingredient->GetName()) + ": контейнер не найден.");
            }

            if (found->GetAmount() < requirement.amount)
            {
                throw NoIngredientsAvailable(
                    std::string(ingredient->GetName()) + ": недостаточно остатка.");
            }
        }

        // Все проверки прошли — списываем ингредиенты.
        for (const auto& requirement : recipe.GetRequirements())
        {
            auto ingredient = requirement.ingredient.lock();
            if (!ingredient)
            {
                continue;
            }

            for (auto& container : containers)
            {
                if (container.GetIngredient().get() == ingredient.get())
                {
                    container.Remove(requirement.amount);
                    break;
                }
            }
        }
    }
};

} // namespace vending