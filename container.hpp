#pragma once

#include "ingredient.hpp"

#include <iosfwd>
#include <memory>
#include <stdexcept>
#include <variant>

namespace vending
{

struct RefillOk
{
    int amountAdded{};
};

struct OverflowWarning
{
    int requested{};
    int available{};
};

struct InvalidAmount
{
    int amount{};
};

using RefillResult = std::variant<RefillOk, OverflowWarning, InvalidAmount>;

class Container
{
private:
    std::shared_ptr<Ingredient> m_ingredient;
    int                         m_amount{ 0 };

public:
    static constexpr int MaxCapacity = 250;
    static constexpr double PercentScale = 100.0;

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
    [[nodiscard]] RefillResult Refill(int amount);
    void Print() const;

    friend std::ostream& operator<<(std::ostream& out, const Container& container);
};

std::ostream& operator<<(std::ostream& out, const Container& container);

} // namespace vending
