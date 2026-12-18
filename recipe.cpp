#include "recipe.hpp"
#include "vending_exceptions.hpp"

#include <algorithm>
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
    const auto existing = std::ranges::find_if(
        m_requirements,
        [&ingredient](const Requirement& requirement) {
            const auto currentIngredient = requirement.ingredient.lock();
            return currentIngredient && currentIngredient.get() == ingredient.get();
        });
    if (existing != m_requirements.end())
    {
        *existing += Requirement{ ingredient, ingredient->GetType(), amount };
        SortRequirements();
        return true;
    }

    m_requirements.push_back({ ingredient, ingredient->GetType(), amount });
    SortRequirements();
    return true;
}

void Recipe::SortRequirements()
{
    std::ranges::sort(m_requirements, [](const Requirement& left, const Requirement& right) {
        if (left.type != right.type)
        {
            return left.type < right.type;
        }

        const auto leftIngredient = left.ingredient.lock();
        const auto rightIngredient = right.ingredient.lock();
        const std::string_view leftName =
            leftIngredient ? leftIngredient->GetName() : std::string_view{};
        const std::string_view rightName =
            rightIngredient ? rightIngredient->GetName() : std::string_view{};
        return leftName < rightName;
    });
}

void Recipe::RemoveStaleRequirements()
{
    const auto newEnd = std::remove_if(
        m_requirements.begin(), m_requirements.end(), [](const Requirement& requirement) {
        return requirement.amount <= 0 || requirement.ingredient.expired();
    });
    m_requirements.erase(newEnd, m_requirements.end());
}

// === геттеры ===

bool Recipe::HasIngredient(const Ingredient* ingredient) const
{
    if (ingredient == nullptr)
    {
        return false;
    }
    return std::ranges::find_if(m_requirements, [ingredient](const Requirement& requirement) {
        const auto currentIngredient = requirement.ingredient.lock();
        return currentIngredient && currentIngredient.get() == ingredient;
    }) != m_requirements.end();
}

std::size_t Recipe::GetLiveCount() const
{
    return static_cast<std::size_t>(std::ranges::count_if(
        m_requirements,
        [](const Requirement& requirement) { return !requirement.ingredient.expired(); }));
}

std::size_t Recipe::CountBaseIngredients() const
{
    return static_cast<std::size_t>(std::ranges::count_if(
        m_requirements, [this](const Requirement& requirement) {
            return requirement.type == Ingredient::Type::eBase;
        }));
}

// === вывод ===

void Recipe::Print() const
{
    std::cout << "Рецепт \"" << m_name << "\": " << GetLiveCount() << " ингредиент(ов)\n";

    std::ranges::for_each(m_requirements, [](const Requirement& req) {
        if (auto ing = req.ingredient.lock())
        {
            std::cout << "  - " << ing->GetName() << " x " << req.amount << "\n";
        }
        else
        {
            std::cout << "  - [ингредиент уничтожен] x " << req.amount << "\n";
        }
    });
}

} // namespace vending