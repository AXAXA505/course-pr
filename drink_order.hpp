#pragma once

#include "iingredient_check.hpp"
#include "vending_exceptions.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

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
};

} // namespace vending