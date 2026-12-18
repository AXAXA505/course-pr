#pragma once

#include <compare>
#include <string>
#include <string_view>

namespace vending
{

class Ingredient
{
public:
    enum class Type
    {
        eBase,
        eTopping,
        eIce
    };
    
private:
    std::string m_name;
    Type        m_type{ Type::eBase };

public:

    // === ctors and dtors ===
    Ingredient(std::string_view name, Type type);
    ~Ingredient() noexcept;

    Ingredient(const Ingredient&)            = delete;
    Ingredient& operator=(const Ingredient&) = delete;

    // === геттеры ===
    [[nodiscard]] std::string_view GetName()   const { return m_name; }
    [[nodiscard]] Type             GetType()   const { return m_type; }
    [[nodiscard]] bool             IsTopping() const { return m_type == Type::eTopping; }
    [[nodiscard]] bool             IsIce()     const { return m_type == Type::eIce; }

    bool operator==(const Ingredient&) const = default;
    auto operator<=>(const Ingredient&) const = default;

    // === вывод ===
    void Print() const;
};

} // namespace vending