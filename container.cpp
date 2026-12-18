#include "container.hpp"

#include "vending_exceptions.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace vending
{

Container::Container(std::shared_ptr<Ingredient> ingredient, int amount)
    : m_ingredient{ std::move(ingredient) }
    , m_amount{ amount }
{
    if (!m_ingredient)
    {
        throw std::invalid_argument("Контейнер должен хранить ингредиент.");
    }
    if (m_amount < 0 || m_amount > MaxCapacity)
    {
        throw std::invalid_argument(
            "Количество ингредиента должно быть от 0 до 250.");
    }
}

void Container::Add(int amount)
{
    if (amount <= 0)
    {
        throw std::invalid_argument("Добавляемое количество должно быть больше нуля.");
    }
    if (amount > MaxCapacity - m_amount)
    {
        throw std::overflow_error("Добавление превысит вместимость контейнера (250).");
    }

    m_amount += amount;
}

void Container::Remove(int amount)
{
    if (amount <= 0)
    {
        throw std::invalid_argument("Удаляемое количество должно быть больше нуля.");
    }
    if (amount > m_amount)
    {
        throw NoIngredientsAvailable(
            std::string(m_ingredient->GetName()) + ": запрошено " +
            std::to_string(amount) + ", доступно " + std::to_string(m_amount) + ".");
    }

    m_amount -= amount;
}

RefillResult Container::Refill(int amount)
{
    if (amount <= 0)
    {
        return InvalidAmount{ amount };
    }

    const int available = MaxCapacity - m_amount;
    if (amount > available)
    {
        return OverflowWarning{ amount, available };
    }

    m_amount += amount;
    return RefillOk{ amount };
}

void Container::Print() const
{
    std::cout << *this << '\n';
}

std::ostream& operator<<(std::ostream& out, const Container& container)
{
    return out << container.m_ingredient->GetName() << ": "
               << container.m_amount << "/" << Container::MaxCapacity
               << " (" << Container::PercentScale * container.m_amount /
                    Container::MaxCapacity << "%)";
}

} // namespace vending
