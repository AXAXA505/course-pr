#pragma once
#include "base_drink.hpp"
#include "isweetenable.hpp"
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace vending
{

class Tea final : public BaseDrink, public ISweetenable
{
private:
    std::vector<std::pair<std::string, int>> m_syrups;

public:
    // === ctors and dtors ===

    Tea();
    Tea(std::string_view name, std::string_view recipeName);
    Tea(std::string_view name, std::shared_ptr<Recipe> recipe);
    Tea(const Tea& other);
    Tea(Tea&& other) noexcept;

    Tea& operator=(const Tea& other) = default;
    Tea& operator=(Tea&& other) noexcept = default;

    ~Tea() noexcept override;

    // === virtual методы BaseDrink ===

    [[nodiscard]] std::string_view GetCategory() const override;
    [[nodiscard]] std::unique_ptr<BaseDrink> Clone() const override;
    void Print() const override;

    // Скрывает невиртуальный метод BaseDrink::GetKind()
    [[nodiscard]] std::string_view GetKind() const { return "Чай"; }

    // === методы ISweetenable ===

    void AddSyrup(std::string_view syrupName, int amount) override;
    [[nodiscard]] bool HasSyrup(std::string_view syrupName) const override;
};

} // namespace vending
