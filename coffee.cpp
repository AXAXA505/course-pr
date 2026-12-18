#include "coffee.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace vending
{

// === ctors and dtors ===

Coffee::Coffee() 
    : BaseDrink("кофе по умолчанию", "рецепт по умолчанию")
{
    std::cout << "[Coffee] default ctor\n";
}

Coffee::Coffee(std::string_view name, std::string_view recipeName)
    : BaseDrink(name, recipeName)
{
    std::cout << "[Coffee] ctor: \"" << GetName() << "\"\n";
}

Coffee::Coffee(std::string_view name, std::shared_ptr<Recipe> recipe)
    : BaseDrink(name, std::move(recipe))
{
    std::cout << "[Coffee] ctor (shared recipe): \""
              << GetName() << "\"\n";
}

Coffee::Coffee(const Coffee& other)
    : BaseDrink(other)
    , m_syrups(other.m_syrups)
{
    std::cout << "[Coffee] copy ctor\n";
}

Coffee::Coffee(Coffee&& other) noexcept
    : BaseDrink(std::move(other))
    , m_syrups(std::move(other.m_syrups))
{
    std::cout << "[Coffee] move ctor\n";
}

Coffee::~Coffee() noexcept
{
    std::cout << "[Coffee] dtor\n";
}

// === виртуальные методы BaseDrink ===

std::string_view Coffee::GetCategory() const
{
    return "Кофе";
}

std::unique_ptr<BaseDrink> Coffee::Clone() const
{
    return std::make_unique<Coffee>(*this);
}

void Coffee::Print() const
{
    BaseDrink::Print();
    std::cout << "  [Coffee] содержит кофеин.\n";
    std::cout << "  Поддержка сиропов: да\n";

    std::ranges::for_each(m_syrups, [](const auto& syrup) {
        std::cout << "  Сироп: " << syrup.first << ", количество: "
                  << syrup.second << " мл\n";
    });
}

// === реализация ISweetenable ===

void Coffee::AddSyrup(std::string_view syrupName, int amount)
{
    if (syrupName.empty() || amount <= 0)
    {
        throw std::invalid_argument("Некорректное название или количество сиропа");
    }

    m_syrups.emplace_back(std::string(syrupName), amount);
    std::cout << "Добавлен сироп: " << syrupName << " (" << amount << " мл)\n";
}

bool Coffee::HasSyrup(std::string_view syrupName) const
{
    return std::ranges::find_if(m_syrups, [syrupName](const auto& syrup) {
        return syrup.first == syrupName;
    }) != m_syrups.end();
}

} // namespace vending
