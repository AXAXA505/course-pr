#pragma once

#include "base_drink.hpp"

#include <memory>
#include <string_view>

namespace vending
{

class Soda final : public BaseDrink
{
public:
    // === ctors and dtors ===
    Soda();
    Soda(std::string_view name, std::string_view recipeName);
    Soda(std::string_view name, std::shared_ptr<Recipe> recipe);
    Soda(const Soda& other);
    Soda(Soda&& other) noexcept;

    Soda& operator=(const Soda& other) = default;
    Soda& operator=(Soda&& other) noexcept = default;

    ~Soda() noexcept override;

    // === virtual методы BaseDrink ===
    [[nodiscard]] std::string_view GetCategory() const override;
    [[nodiscard]] std::unique_ptr<BaseDrink> Clone() const override;
    void Print() const override;
};

} // namespace vending