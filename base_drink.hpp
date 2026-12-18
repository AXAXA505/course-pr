#pragma once

#include "recipe.hpp"

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace vending
{

class BaseDrink
{
protected:
    std::string Header() const;

private:
    std::string             m_name;
    std::shared_ptr<Recipe> m_recipe;

public:
    // === ctors and dtors ===
    BaseDrink(std::string_view name, std::shared_ptr<Recipe> recipe);
    BaseDrink(std::string_view name, std::string_view recipeName);

    BaseDrink(const BaseDrink& other);
    BaseDrink(BaseDrink&& other) noexcept;
    BaseDrink& operator=(const BaseDrink& other);
    BaseDrink& operator=(BaseDrink&& other) noexcept;
    virtual ~BaseDrink() noexcept;

    // === virtual методы ===
    [[nodiscard]] virtual std::string_view            GetCategory() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseDrink>  Clone()       const = 0;
    virtual void                                      Print()       const;

    // === геттеры ===
    [[nodiscard]] std::string_view GetName()   const { return m_name; }
    [[nodiscard]] const Recipe&    GetRecipe() const { return *m_recipe; }
    // Невиртуальный метод для демонстрации раннего связывания
    [[nodiscard]] std::string_view GetKind() const { return "Напиток из автомата"; }

    // === связь с рецептом ===
    bool AddIngredient(const std::shared_ptr<Ingredient>& ingredient, int amount);

    // === other ===
    static void PrintTo(const BaseDrink& drink, std::ostream& os);
};

std::ostream& operator<<(std::ostream& out, const BaseDrink& drink);

[[nodiscard]] const BaseDrink* FindDrink(
    const std::vector<std::unique_ptr<BaseDrink>>& drinks,
    std::string_view name);

[[nodiscard]] const BaseDrink* FindDrink(
    const std::vector<std::unique_ptr<BaseDrink>>& drinks,
    std::size_t index);

} // namespace vending