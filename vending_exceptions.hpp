#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

namespace vending
{

class InvalidRecipeOperation final : public std::logic_error
{
public:
    explicit InvalidRecipeOperation(std::string_view message): std::logic_error(std::string(message)){}
};

class NoIngredientsAvailable final : public std::runtime_error
{
public:
    explicit NoIngredientsAvailable(std::string_view message): std::runtime_error(std::string(message)){}
};

} // namespace vending