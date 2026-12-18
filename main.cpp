#include "coffee.hpp"
#include "tea.hpp"
#include "soda.hpp"
#include "container.hpp"
#include "base_drink.hpp"
#include "drink_catalog.hpp"
#include "recipe.hpp"

#include <iostream>
#include <memory>
#include <vector>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    auto coffee = std::make_shared<vending::Ingredient>("Кофе", vending::Ingredient::Type::eBase);
    auto caramel = std::make_shared<vending::Ingredient>("Карамель", vending::Ingredient::Type::eTopping);

    std::vector<std::unique_ptr<vending::BaseDrink>> drinks;
    drinks.push_back(std::make_unique<vending::Coffee>("Латте", "Рецепт Латте"));
    drinks.push_back(std::make_unique<vending::Tea>("Зелёный чай", "Рецепт зелёного чая"));
    drinks.push_back(std::make_unique<vending::Soda>("Кола", "Рецепт Колы"));

    std::cout << "\n=== Перегрузка функций и методов ===\n";
    if (const auto* drink = vending::FindDrink(drinks, "Кола"))
    {
        std::cout << "Найдено по названию: " << drink->GetName() << "\n";
    }
    if (const auto* drink = vending::FindDrink(drinks, std::size_t{ 0 }))
    {
        std::cout << "Найдено по индексу: " << drink->GetName() << "\n";
    }

    const vending::Ingredient anotherCoffee("Кофе", vending::Ingredient::Type::eBase);
    std::cout << "\n=== Перегрузка операторов ===\n";
    std::cout << std::boolalpha
              << "Одинаковые ингредиенты (==): " << (*coffee == anotherCoffee) << "\n"
              << "Кофе раньше карамели (<): " << (*coffee < *caramel) << "\n";
    {
        vending::Recipe recipe("Карамельный кофе");
        recipe.AddIngredient(coffee, 10);
        recipe.AddIngredient(coffee, 10);
        recipe.AddIngredient(caramel, 10);

        const auto doubledCoffeeRequirement =
            recipe.GetRequirements().front() + recipe.GetRequirements().front();
        std::cout << "Результат operator+: "
                  << doubledCoffeeRequirement.amount << "\n";

        auto requirement = recipe.GetRequirements().front();
        requirement += recipe.GetRequirements().front();
        std::cout << "Результат operator+=: "
                  << requirement.amount << "\n";
    }

    std::cout << "\n=== Дружественные функции ===\n";
    const vending::Container container(coffee, 100);
    std::cout << "Container через дружественный operator<<: "
              << container << "\n";
    std::cout << "Напитки через operator<< с типом BaseDrink&:\n";
    for (const auto& drink : drinks)
    {
        std::cout << *drink;
    }

    std::cout << "\n=== Шаблонная функция ===\n";
    std::cout << "Percent<int>(20, 100): "
              << vending::Percent(20, 100) << "%\n";
    std::cout << "Percent<double>(1.5, 6.0): "
              << vending::Percent(1.5, 6.0) << "%\n";
    // vending::Percent(std::string{"20"}, std::string{"100"}); // Numeric не разрешает строки

    std::cout << "\n=== Шаблонный класс ===\n";
    vending::DrinkCatalog<vending::Coffee> coffeeCatalog;
    coffeeCatalog.Add(std::make_unique<vending::Coffee>("Капучино", "Рецепт капучино"));

    vending::DrinkCatalog<vending::Tea> teaCatalog;
    teaCatalog.Add(std::make_unique<vending::Tea>("Чёрный чай", "Рецепт чёрного чая"));

    vending::DrinkCatalog<vending::BaseDrink> allDrinks;
    allDrinks.TakeAll(coffeeCatalog);
    allDrinks.TakeAll(teaCatalog);
    std::cout << "В общем каталоге: " << allDrinks.Size() << "\n";
    for (std::size_t index = 0; index < allDrinks.Size(); ++index)
    {
        std::cout << allDrinks[index];
    }
    auto releasedDrinks = allDrinks.ReleaseAll();
    std::cout << "Извлечено напитков из каталога: " << releasedDrinks.size() << "\n";

    return 0;
}
