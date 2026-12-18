#include "recipe.hpp"
#include "vending_exceptions.hpp"

#include <iostream>
#include <limits>

namespace vending
{

Recipe::Requirement& Recipe::Requirement::operator+=(const Requirement& other)
{
    const auto currentIngredient = ingredient.lock();
    const auto otherIngredient = other.ingredient.lock();
    if (!currentIngredient || !otherIngredient ||
        currentIngredient.get() != otherIngredient.get() || type != other.type)
    {
        throw InvalidRecipeOperation(
            "Можно складывать только требования по одному доступному ингредиенту.");
    }
    if (amount <= 0 || other.amount <= 0)
    {
        throw InvalidRecipeOperation("Количество в требовании должно быть больше нуля.");
    }
    if (other.amount > std::numeric_limits<int>::max() - amount)
    {
        throw InvalidRecipeOperation("Суммарное количество ингредиента слишком велико.");
    }

    amount += other.amount;
    return *this;
}

// === ctors and dtors ===

Recipe::Recipe()
    : Recipe("unknown")
{   
}

Recipe::Recipe(std::string_view name)
    : m_name{ name }
{
    if (m_name.empty())
    {
        std::cout << "[Recipe] Ошибка: имя рецепта не может быть пустым. Установлено имя \"unknown\".\n";
        m_name = "unknown";
    }
}

Recipe::~Recipe() noexcept
{
    std::cout << "[Recipe] Деструктор: рецепт \"" << m_name << "\" уничтожен.\n";
}

// === операции с рецептом ===

bool Recipe::AddIngredient(const std::shared_ptr<Ingredient>& ingredient, int amount)
{
    if (!ingredient)
    {
        throw InvalidRecipeOperation("Нельзя добавить пустой ингредиент.");
    }
    if (amount <= 0)
    {
        throw InvalidRecipeOperation("Количество ингредиента должно быть больше нуля.");
    }
    for (auto& requirement : m_requirements)
    {
        if (requirement.ingredient.lock().get() == ingredient.get())
        {
            requirement += Requirement{ ingredient, ingredient->GetType(), amount };
            return true;
        }
    }

    m_requirements.push_back({ingredient, ingredient->GetType(), amount});
    return true;
}

// === геттеры ===

bool Recipe::HasIngredient(const Ingredient* ingredient) const
{
    if (ingredient == nullptr)
    {
        return false;
    }
    for (const auto& req : m_requirements)
    {
        if (req.ingredient.lock().get() == ingredient)
        {
            return true;
        }
    }
    return false;
}

std::size_t Recipe::GetLiveCount() const
{
    std::size_t count = 0;
    for (const auto& req : m_requirements)
    {
        if (!req.ingredient.expired())
        {
            ++count;
        }
    }
    return count;
}

// === вывод ===

void Recipe::Print() const
{
    std::cout << "Рецепт \"" << m_name << "\": " << GetLiveCount() << " ингредиент(ов)\n";

    for (const auto& req : m_requirements)
    {
        if (auto ing = req.ingredient.lock())
        {
            std::cout << "  - " << ing->GetName() << " x " << req.amount << "\n";
        }
        else
        {
            std::cout << "  - [ингредиент уничтожен] x " << req.amount << "\n";
        }
    }
}

} // namespace vending