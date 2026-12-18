#pragma once

#include "ingredient.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace vending
{

class Recipe
{
public:
    struct Requirement
    {
        std::weak_ptr<Ingredient> ingredient;
        Ingredient::Type          type{ Ingredient::Type::eBase };
        int                       amount{ 0 };

        Requirement& operator+=(const Requirement& other);

        friend Requirement operator+(Requirement left, const Requirement& right)
        {
            left += right;
            return left;
        }
    };
private:
    std::string              m_name;
    std::vector<Requirement> m_requirements;

public:

    // === ctors and dtors ===
    Recipe();
    explicit Recipe(std::string_view name);
    ~Recipe() noexcept;

    Recipe(const Recipe&)                = default;
    Recipe& operator=(const Recipe&)     = default;
    Recipe(Recipe&&) noexcept            = default;
    Recipe& operator=(Recipe&&) noexcept = default;

    // === операции с рецептом ===
    bool AddIngredient(const std::shared_ptr<Ingredient>& ingredient, int amount);
    void SortRequirements();
    void RemoveStaleRequirements();

    // === геттеры ===
    [[nodiscard]] bool             HasIngredient(const Ingredient* ingredient) const;
    [[nodiscard]] std::string_view GetName()      const { return m_name; }
    [[nodiscard]] std::size_t      GetLiveCount() const;
    [[nodiscard]] std::size_t      CountBaseIngredients() const;
    [[nodiscard]] const std::vector<Requirement>& GetRequirements() const { return m_requirements;}
    
    // === вывод ===
    void Print() const;

};

} // namespace vending