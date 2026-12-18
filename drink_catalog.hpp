#pragma once

#include "base_drink.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace vending
{

template <typename T>
    requires std::derived_from<T, BaseDrink>
class DrinkCatalog
{
private:
    std::vector<std::unique_ptr<T>> m_drinks;

public:
    void Add(std::unique_ptr<T> drink)
    {
        if (!drink)
        {
            throw std::invalid_argument("Нельзя добавить пустой напиток.");
        }
        m_drinks.push_back(std::move(drink));
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_drinks.size();
    }

    T& operator[](std::size_t index)
    {
        return *m_drinks.at(index);
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        std::vector<std::unique_ptr<T>> released;
        released.swap(m_drinks);
        return released;
    }

    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(DrinkCatalog<U>& other)
    {
        for (auto& drink : other.ReleaseAll())
        {
            m_drinks.push_back(std::move(drink));
        }
    }
};

} // namespace vending
