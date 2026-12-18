#include "tea.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace vending
{

// === ctors and dtors ===

Tea::Tea() 
    : BaseDrink("чай по умолчанию", "рецепт по умолчанию")
{
    std::cout << "[Tea] default ctor\n";
}

Tea::Tea(std::string_view name, std::string_view recipeName)
    : BaseDrink(name, recipeName)
{
    std::cout << "[Tea] ctor\n";
}

Tea::Tea(std::string_view name, std::shared_ptr<Recipe> recipe)
    : BaseDrink(name, std::move(recipe))
{
    std::cout << "[Tea] ctor (shared recipe): " << GetName() << "\n";
}

Tea::Tea(const Tea& other)
    : BaseDrink(other)
    , m_syrups(other.m_syrups)
{
    std::cout << "[Tea] copy ctor\n";
}

Tea::Tea(Tea&& other) noexcept
    : BaseDrink(std::move(other))
    , m_syrups(std::move(other.m_syrups))
{
    std::cout << "[Tea] move ctor\n";
}

Tea::~Tea() noexcept
{
    std::cout << "[Tea] dtor\n";
}

// === виртуальные методы BaseDrink ===

std::string_view Tea::GetCategory() const
{
    return "Чай";
}

std::unique_ptr<BaseDrink> Tea::Clone() const
{
    return std::make_unique<Tea>(*this);
}

void Tea::Print() const
{
    std::cout << "ЧАЙ: \"" << GetName() << "\" (категория: " << GetCategory() << ")\n";
    std::cout << "  Ингредиентов: " << GetRecipe().GetLiveCount() << "\n";
    std::cout << "  Поддержка сиропов: да\n";

    std::ranges::for_each(m_syrups, [](const auto& syrup) {
        std::cout << "  Сироп: " << syrup.first << ", количество: "
                  << syrup.second << " мл\n";
    });
}

// === реализация ISweetenable ===

void Tea::AddSyrup(std::string_view syrupName, int amount)
{
    if (syrupName.empty() || amount <= 0)
    {
        throw std::invalid_argument("Некорректное название или количество сиропа");
    }

    m_syrups.emplace_back(std::string(syrupName), amount);
    std::cout << "Добавлен сироп: " << syrupName << " (" << amount << " мл)\n";
}

bool Tea::HasSyrup(std::string_view syrupName) const
{
    return std::ranges::find_if(m_syrups, [syrupName](const auto& syrup) {
        return syrup.first == syrupName;
    }) != m_syrups.end();
}

} // namespace vending
