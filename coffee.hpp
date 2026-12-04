#pragma once
#include "base_drink.hpp"
#include "isweetenable.hpp"
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace vending
{

class Coffee : public BaseDrink, public ISweetenable
{
private:
    // Название сиропа и его количество в мл
    std::vector<std::pair<std::string, int>> m_syrups;

public:
    // === ctors and dtors ===
    Coffee();
    Coffee(std::string_view name, std::string_view recipeName);
    Coffee(std::string_view name, std::shared_ptr<Recipe> recipe);
    Coffee(const Coffee& other);
    Coffee(Coffee&& other) noexcept;

    Coffee& operator=(const Coffee& other) = default;
    Coffee& operator=(Coffee&& other) noexcept = default;

    ~Coffee() noexcept override;

    // === virtual методы BaseDrink ===
    [[nodiscard]] std::string_view GetCategory() const override;
    [[nodiscard]] std::unique_ptr<BaseDrink> Clone() const override;
    void Print() const override;

    // === методы интерфейса ISweetenable ===
    void AddSyrup(std::string_view syrupName, int amount) override;
    [[nodiscard]] bool HasSyrup(std::string_view syrupName) const override;

    // Скрывает невиртуальный метод BaseDrink::GetKind()
    [[nodiscard]] std::string_view GetKind() const { return "Кофе"; }
};

} // namespace vending
