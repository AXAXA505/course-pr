#include "coffee.hpp"
#include "container.hpp"
#include "drink_order.hpp"
#include "soda.hpp"
#include "tea.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>
#include <windows.h>

namespace
{

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

template <typename... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;

} // namespace

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    using vending::Ingredient;

    const auto coffee = std::make_shared<Ingredient>("Кофе", Ingredient::Type::eBase);
    const auto tea = std::make_shared<Ingredient>("Зелёный чай", Ingredient::Type::eBase);
    const auto milk = std::make_shared<Ingredient>("Молоко", Ingredient::Type::eTopping);
    const auto ice = std::make_shared<Ingredient>("Лёд", Ingredient::Type::eIce);

    auto latte = std::make_unique<vending::Coffee>("Латте", "Латте");
    latte->AddIngredient(coffee, 30);
    latte->AddIngredient(milk, 20);
    latte->AddIngredient(ice, 10);
    latte->AddSyrup("Карамель", 10);

    auto greenTea = std::make_unique<vending::Tea>("Зелёный чай", "Зелёный чай");
    greenTea->AddIngredient(tea, 15);
    greenTea->AddIngredient(ice, 5);

    auto cola = std::make_unique<vending::Soda>("Кола", "Кола");
    cola->AddIngredient(ice, 10);

    std::vector<std::unique_ptr<vending::BaseDrink>> drinks;
    drinks.push_back(std::move(latte));
    drinks.push_back(std::move(greenTea));
    drinks.push_back(std::move(cola));

    std::map<std::string, const vending::BaseDrink*> menu;
    std::ranges::for_each(drinks, [&menu](const auto& drink) {
        menu.emplace(std::string(drink->GetName()), drink.get());
    });

    std::cout << "=== Полиморфное меню (vector<unique_ptr<BaseDrink>>) ===\n";
    std::ranges::for_each(drinks, [](const auto& drink) { std::cout << *drink; });

    std::cout << "\n=== Ассоциативное меню (map) ===\n";
    std::ranges::for_each(menu, [](const auto& entry) {
        std::cout << entry.first << " — " << entry.second->GetCategory() << "\n";
    });

    const auto foundDrink = std::ranges::find_if(
        drinks, [](const auto& drink) { return drink->GetName() == "Кола"; });
    if (foundDrink != drinks.end())
    {
        std::cout << "\nfind_if: найден напиток " << (*foundDrink)->GetName() << "\n";
    }

    constexpr std::array<std::string_view, 3> categories{ "Кофе", "Чай", "Газировка" };
    const auto teaCategory = std::ranges::find(categories, std::string_view{ "Чай" });
    if (teaCategory != categories.end())
    {
        std::cout << "find: категория " << *teaCategory << " есть в меню\n";
    }

    auto teaNames = drinks
        | std::views::filter([](const auto& drink) {
              return drink->GetCategory() == "Чай";
          })
        | std::views::transform([](const auto& drink) { return drink->GetName(); });
    std::cout << "Чайные напитки: ";
    std::ranges::for_each(teaNames, [](std::string_view name) { std::cout << name << " "; });
    std::cout << "\n";

    const auto& latteRecipe = menu.at("Латте")->GetRecipe();
    const auto firstNonBase = std::ranges::find_if(
        latteRecipe.GetRequirements(), [](const auto& requirement) {
            return requirement.type != Ingredient::Type::eBase;
        });
    const auto baseCount = static_cast<std::size_t>(
        std::distance(latteRecipe.GetRequirements().begin(), firstNonBase));
    const std::span<const vending::Recipe::Requirement> baseRequirements{
        latteRecipe.GetRequirements().data(), baseCount
    };
    std::cout << "Базовых ингредиентов в латте: "
              << latteRecipe.CountBaseIngredients()
              << "; проверка через span: "
              << std::boolalpha << vending::DrinkOrder::HasRequiredBases(baseRequirements) << "\n";

    const bool containsIce = std::ranges::any_of(
        latteRecipe.GetRequirements(), [](const auto& requirement) {
            return requirement.type == Ingredient::Type::eIce;
        });
    if (containsIce)
    {
        std::cout << "Этот напиток готовится со льдом.\n";
    }

    const auto largeRecipe = vending::DrinkOrder::ScaleRequirements(
        latteRecipe, vending::DrinkOrder::CupSize::eLarge);
    std::cout << "Рецепт для большого стакана: ";
    std::ranges::for_each(largeRecipe, [](const auto& requirement) {
        const auto ingredient = requirement.ingredient.lock();
        if (ingredient)
        {
            std::cout << ingredient->GetName() << " x " << requirement.amount << "; ";
        }
    });
    std::cout << "\n";

    std::vector<std::shared_ptr<vending::Container>> stock{
        std::make_shared<vending::Container>(coffee, 150),
        std::make_shared<vending::Container>(tea, 12),
        std::make_shared<vending::Container>(milk, 35),
        std::make_shared<vending::Container>(ice, 15)
    };

    const auto byAmount = [](const auto& left, const auto& right) {
        return left->GetAmount() < right->GetAmount();
    };
    const auto emptiest = std::ranges::min_element(stock, byAmount);
    const auto fullest = std::ranges::max_element(stock, byAmount);
    std::cout << "\nmin_element: " << (*emptiest)->GetIngredient()->GetName()
              << " — " << (*emptiest)->GetAmount() << " мл\n";
    std::cout << "max_element: " << (*fullest)->GetIngredient()->GetName()
              << " — " << (*fullest)->GetAmount() << " мл\n";

    constexpr double kLowStockThreshold = 20.0;
    std::vector<std::shared_ptr<vending::Container>> lowStock;
    std::ranges::copy_if(stock, std::back_inserter(lowStock), [](const auto& container) {
        const double percent =
            vending::Container::PercentScale * container->GetAmount() /
            vending::Container::MaxCapacity;
        return percent < kLowStockThreshold;
    });

    std::vector<std::shared_ptr<vending::Container>> lowStockBackup;
    std::ranges::copy(lowStock, std::back_inserter(lowStockBackup));
    std::cout << "copy_if: контейнеров с остатком ниже "
              << kLowStockThreshold << "% — " << lowStock.size()
              << "; copy создал резервную копию.\n";

    std::list<std::weak_ptr<vending::Container>> m_refillQueue;
    std::ranges::for_each(lowStock, [&m_refillQueue](const auto& container) {
        if (container->GetIngredient()->GetType() == Ingredient::Type::eBase)
        {
            m_refillQueue.push_front(container);
        }
        else
        {
            m_refillQueue.push_back(container);
        }
    });
    m_refillQueue.sort([](const auto& leftWeak, const auto& rightWeak) {
        const auto left = leftWeak.lock();
        const auto right = rightWeak.lock();
        if (!left || !right)
        {
            return static_cast<bool>(left);
        }
        if (left->GetIngredient()->GetType() != right->GetIngredient()->GetType())
        {
            return left->GetIngredient()->GetType() < right->GetIngredient()->GetType();
        }
        return left->GetAmount() < right->GetAmount();
    });
    std::ranges::for_each(m_refillQueue, [](const auto& weakContainer) {
        if (const auto container = weakContainer.lock())
        {
            std::cout << "Очередь заправки: " << *container << "\n";
        }
    });

    vending::Recipe staleRecipe("Временный рецепт");
    {
        const auto temporary = std::make_shared<Ingredient>("Временная основа", Ingredient::Type::eBase);
        staleRecipe.AddIngredient(temporary, 1);
    }
    staleRecipe.RemoveStaleRequirements();
    std::cout << "remove_if + erase: после очистки устаревших требований — "
              << staleRecipe.GetRequirements().size() << "\n";

    const auto refilledContainer = lowStock.empty() ? std::shared_ptr<vending::Container>{} : lowStock.front();
    if (refilledContainer)
    {
        const auto printRefillResult = [](const vending::RefillResult& result) {
            std::visit(Overloaded{
                [](const vending::RefillOk& success) {
                    std::cout << "Заправка выполнена: +" << success.amountAdded << " мл.\n";
                },
                [](const vending::OverflowWarning& overflow) {
                    std::cout << "Предупреждение о переливе: запрошено " << overflow.requested
                              << ", доступно " << overflow.available << " мл.\n";
                },
                [](const vending::InvalidAmount& invalid) {
                    std::cout << "Некорректное количество для заправки: "
                              << invalid.amount << ".\n";
                }
            }, result);
        };
        printRefillResult(refilledContainer->Refill(30));
        printRefillResult(refilledContainer->Refill(0));
        printRefillResult(refilledContainer->Refill(vending::Container::MaxCapacity));

        const auto newEnd = std::remove(
            lowStock.begin(), lowStock.end(), refilledContainer);
        lowStock.erase(newEnd, lowStock.end());
        std::erase_if(m_refillQueue, [&refilledContainer](const auto& weakContainer) {
            return weakContainer.expired() ||
                weakContainer.lock() == refilledContainer;
        });
        std::cout << "remove + erase: контейнер удалён из списка низких остатков.\n";
    }

    const auto printParam = [](std::string_view label, const auto& value) {
        std::cout << label << ": " << value << "\n";
    };
    printParam("Параметр string", std::string("Латте"));
    printParam("Параметр int", 250);
    printParam("Параметр double", vending::DrinkOrder::CupMultipliers[2]);

    const auto checkWithCopiedLimit = [minLevel = 50](int amount) {
        return amount < minLevel;
    };
    int minLevel = 50;
    const auto checkWithReferencedLimit = [&minLevel](int amount) {
        return amount < minLevel;
    };
    minLevel = 150;
    std::cout << "Захват [minLevel]: " << checkWithCopiedLimit(100)
              << "; захват [&minLevel]: " << checkWithReferencedLimit(100) << "\n";

    vending::DrinkOrder order{ [](const vending::Recipe& recipe) {
        return recipe.CountBaseIngredients() > 0;
    } };
    const auto& latteDrink = *menu.at("Латте");
    std::cout << "Короткий чек: " << order.FormatReceipt(latteDrink, 250) << "\n";
    order.SetReceiptFormatter([](const vending::BaseDrink& drink, int volume) {
        std::string receipt = std::string(drink.GetName()) + " — " +
            std::to_string(volume) + " мл; состав: ";
        std::ranges::for_each(drink.GetRecipe().GetRequirements(), [&receipt](const auto& requirement) {
            if (const auto ingredient = requirement.ingredient.lock())
            {
                receipt += std::string(ingredient->GetName()) + " x " +
                    std::to_string(requirement.amount) + " г; ";
            }
        });
        return receipt;
    });
    std::cout << "Чек техника: " << order.FormatReceipt(latteDrink, 250) << "\n";
    order.ConfirmOrder(latteRecipe, stock);

    std::cout << "Остатки после приготовления:\n";
    std::ranges::for_each(stock, [](const auto& container) {
        std::cout << "  " << *container << "\n";
    });

    return 0;
}
