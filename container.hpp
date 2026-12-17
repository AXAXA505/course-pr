#pragma once

#include "ingredient.hpp"

#include <concepts>
#include <iosfwd>
#include <memory>
#include <stdexcept>

namespace vending
{

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw std::invalid_argument("Процент: целое не должно быть равно нулю.");
    }
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

class Container
{
private:
    std::shared_ptr<Ingredient> m_ingredient;
    int                         m_amount{ 0 };

public:
    static constexpr int MaxCapacity = 250;

    explicit Container(std::shared_ptr<Ingredient> ingredient, int amount = 0);
    Container(const Container&) = delete;
    Container& operator=(const Container&) = delete;
    Container(Container&&) noexcept = default;
    Container& operator=(Container&&) noexcept = default;

    [[nodiscard]] const std::shared_ptr<Ingredient>& GetIngredient() const
    {
        return m_ingredient;
    }

    [[nodiscard]] int GetAmount() const
    {
        return m_amount;
    }

    void Add(int amount);
    void Remove(int amount);
    void Print() const;

    friend std::ostream& operator<<(std::ostream& out, const Container& container);
};

std::ostream& operator<<(std::ostream& out, const Container& container);

} // namespace vending
