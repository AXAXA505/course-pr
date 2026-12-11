#include "soda.hpp"

#include <iostream>
#include <utility>

namespace vending
{

// === ctors and dtors ===

Soda::Soda()
    : BaseDrink("газировка по умолчанию", "рецепт по умолчанию")
{
    std::cout << "[Soda] default ctor\n";
}

Soda::Soda(std::string_view name, std::string_view recipeName)
    : BaseDrink(name, recipeName)
{
    std::cout << "[Soda] ctor: \"" << GetName() << "\"\n";
}

Soda::Soda(std::string_view name, std::shared_ptr<Recipe> recipe)
    : BaseDrink(name, std::move(recipe))
{
    std::cout << "[Soda] ctor (shared recipe): \"" << GetName() << "\"\n";
}

Soda::Soda(const Soda& other)
    : BaseDrink(other)
{
    std::cout << "[Soda] copy ctor\n";
}

Soda::Soda(Soda&& other) noexcept
    : BaseDrink(std::move(other))
{
    std::cout << "[Soda] move ctor\n";
}

Soda::~Soda() noexcept
{
    std::cout << "[Soda] dtor\n";
}

// === виртуальные методы BaseDrink ===

std::string_view Soda::GetCategory() const
{
    return "Газировка";
}

std::unique_ptr<BaseDrink> Soda::Clone() const
{
    return std::make_unique<Soda>(*this);
}

void Soda::Print() const
{
    BaseDrink::Print();
    std::cout << "  [Soda] газированный напиток.\n";
    std::cout << "  [Soda] сиропы не поддерживаются.\n";
}

} // namespace vending