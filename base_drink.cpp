#include "base_drink.hpp"

#include <iostream>

namespace vending
{

// === ctors and dtors ===

BaseDrink::BaseDrink(std::string_view name, std::shared_ptr<Recipe> recipe)
    : m_name{ name }
    , m_recipe{ recipe }
{
    if (m_name.empty())
    {
        std::cout << "[BaseDrink] Ошибка: имя напитка не может быть пустым. Установлено имя \"unknown\".\n";
        m_name = "unknown";
    }

    std::cout << "[BaseDrink] ctor: \"" << m_name << "\"\n";
}

BaseDrink::BaseDrink(std::string_view name, std::string_view recipeName)
    : BaseDrink(name, std::make_shared<Recipe>(recipeName))
{
}

BaseDrink::BaseDrink(const BaseDrink& other)
    : m_name{ other.m_name }
    , m_recipe{ std::make_shared<Recipe>(*other.m_recipe) }
{
    std::cout << "[BaseDrink] copy ctor: \"" << m_name << "\"\n";
}

BaseDrink::BaseDrink(BaseDrink&& other) noexcept
    : m_name{ std::move(other.m_name) }
    , m_recipe{ std::move(other.m_recipe) }
{
    std::cout << "[BaseDrink] move ctor: \"" << m_name << "\"\n";
}

BaseDrink::~BaseDrink() noexcept
{
    std::cout << "[BaseDrink] Деструктор: напиток \"" << m_name << "\" уничтожен.\n";
}

/// === операторы ===

BaseDrink& BaseDrink::operator=(const BaseDrink& other)
{
    if (this == &other)   // защита от самоприсваивания
    {
        return *this;
    }

    m_name   = other.m_name;
    m_recipe = std::make_shared<Recipe>(*other.m_recipe);

    std::cout << "[BaseDrink] copy (DEEP): \"" << m_name << "\"\n";
    return *this;
}

BaseDrink& BaseDrink::operator=(BaseDrink&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }

    m_name   = std::move(other.m_name);
    m_recipe = std::move(other.m_recipe);

    std::cout << "[BaseDrink] move: \"" << m_name << "\"\n";
    return *this;
}

std::ostream& operator<<(std::ostream& out, const BaseDrink& drink)
{
    BaseDrink::PrintTo(drink, out);
    return out;
}

// === связь с рецептом ===

bool BaseDrink::AddIngredient(const std::shared_ptr<Ingredient>& ingredient, int amount)
{
    return m_recipe->AddIngredient(ingredient, amount);
}

// === вывод ===

std::string BaseDrink::Header() const
{
    return std::string(GetCategory()) + " \"" + m_name + "\"";
}

void BaseDrink::Print() const
{
    PrintTo(*this, std::cout);
    m_recipe->Print();
}

void BaseDrink::PrintTo(const BaseDrink& drink, std::ostream& os)
{
    os << "Напиток: " << drink.Header() << "\n";
}



const BaseDrink* FindDrink(
    const std::vector<std::unique_ptr<BaseDrink>>& drinks,
    std::string_view name)
{
    for (const auto& drink : drinks)
    {
        if (drink && drink->GetName() == name)
        {
            return drink.get();
        }
    }
    return nullptr;
}

const BaseDrink* FindDrink(
    const std::vector<std::unique_ptr<BaseDrink>>& drinks,
    std::size_t index)
{
    if (index >= drinks.size())
    {
        return nullptr;
    }
    return drinks[index].get();
}

} // namespace vending