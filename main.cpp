#include "coffee.hpp"
#include "tea.hpp"
#include "soda.hpp"
#include "isweetenable.hpp"
#include "vending_exceptions.hpp"
#include "iingredient_check.hpp"
#include "drink_order.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>
#include <windows.h>

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    auto coffee = std::make_shared<vending::Ingredient>("Кофе", vending::Ingredient::Type::eBase);
    auto caramel = std::make_shared<vending::Ingredient>("Карамель", vending::Ingredient::Type::eTopping);

    // === Интерфейс ISweetenable и проверка типа ===
    std::cout << "\n=== Интерфейс ISweetenable и проверка типа ===\n";

    std::vector<std::unique_ptr<vending::BaseDrink>> drinks;
    drinks.push_back(std::make_unique<vending::Coffee>("Латте", "Рецепт Латте"));
    drinks.push_back(std::make_unique<vending::Tea>("Зелёный чай", "Рецепт зелёного чая"));
    drinks.push_back(std::make_unique<vending::Soda>("Кола", "Рецепт Колы"));

    // Проверяем поддержку интерфейса ISweetenable
    for (const auto& drink : drinks)
    {
        std::cout << "\nНапиток: " << drink->GetName() << "\n";

        if (auto* sweetenable = dynamic_cast<vending::ISweetenable*>(drink.get()))
        {
            std::cout << "Поддерживает интерфейс ISweetenable\n";
            try
            {
                if (!sweetenable->HasSyrup("Ванильный"))
                {
                    sweetenable->AddSyrup("Ванильный", 20);
                }
                sweetenable->AddSyrup("Солёная карамель", 10);

                std::cout << "Проверка наличия ванильного сиропа: "
                          << (sweetenable->HasSyrup("Ванильный") ? "есть" : "нет") << "\n";
            }
            catch (const std::exception& error)
            {
                std::cout << "Ошибка добавления сиропа: " << error.what() << "\n";
            }
        }
        else
        {
            std::cout << "Напиток не поддерживает интерфейс ISweetenable\n";
        }
    }

    // === Информация о напитках ===
    std::cout << "\n=== Информация о напитках ===\n";
    for (const auto& drink : drinks)
    {
        drink->Print();
    }

    // === Раннее и позднее связывание ===
    std::cout << "\n=== Раннее и позднее связывание ===\n";
    for (const auto& drink : drinks)
    {
        std::cout << "\nНапиток: " << drink->GetName() << "\n";

        // Раннее связывание
        std::cout << "GetKind(): " << drink->GetKind() << "\n";
        // Позднее связывание
        std::cout << "GetCategory(): " << drink->GetCategory() << "\n";
    }

    // === Проверка рецепта с разными политиками ===
    std::cout << "\n=== Проверка рецепта с разными политиками ===\n";
    {
        vending::Recipe recipe("Латте");

        recipe.AddIngredient(coffee, 20);

        // Создаём топпинг в локальной области видимости, чтобы он уничтожился
        {
            auto temporaryTopping = std::make_shared<vending::Ingredient>(
                "Ванильный топпинг", vending::Ingredient::Type::eTopping);
            recipe.AddIngredient(temporaryTopping, 10);
        }

        std::cout << "Живых ингредиентов в рецепте: " << recipe.GetLiveCount() << "\n";

        vending::DrinkOrder order(std::make_unique<vending::StrictCheckPolicy>());
        std::cout << "\nПроверка по строгой политике:\n";

        try
        {
            order.ValidateRecipe(recipe);
            std::cout << "Рецепт прошёл проверку.\n";
        }
        catch (const vending::NoIngredientsAvailable& error)
        {
            std::cout << "Приготовление запрещено: " << error.what() << "\n";
        }

        std::cout << "\nПроверка по мягкой политике:\n";
        order.SetIngredientCheckPolicy(std::make_unique<vending::AllowMissingToppingPolicy>());

        try
        {
            order.ValidateRecipe(recipe);
            std::cout << "Рецепт прошёл проверку. Можно начинать приготовление!\n";
        }
        catch (const vending::NoIngredientsAvailable& error)
        {
            std::cout << "Приготовление запрещено: " << error.what() << "\n";
        }
    }

    // === Проверка обязательной основы ===
    std::cout << "\n=== Проверка обязательной основы ===\n";
    {
        vending::Recipe recipe("Кофе без основы");

        // Основа уничтожается при выходе из блока
        {
            auto temporaryBase = std::make_shared<vending::Ingredient>(
                "Кофе", vending::Ingredient::Type::eBase);
            recipe.AddIngredient(temporaryBase, 20);
        }

        // Топпинг остаётся в наличии
        recipe.AddIngredient(caramel, 5);
        vending::DrinkOrder order(std::make_unique<vending::AllowMissingToppingPolicy>());

        try
        {
            order.ValidateRecipe(recipe);
            std::cout << "Рецепт прошёл проверку.\n";
        }
        catch (const vending::NoIngredientsAvailable& error)
        {
            std::cout << "Приготовление запрещено: " << error.what() << "\n";
        }
    }

    // === Конец программы ===
    return 0;
}
