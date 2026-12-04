#pragma once

#include <string_view>

namespace vending
{

class ISweetenable
{
public:
    virtual ~ISweetenable() noexcept = default;

    virtual void AddSyrup(std::string_view syrupName, int amount) = 0;
    [[nodiscard]] virtual bool HasSyrup(std::string_view syrupName) const = 0;
    
};

} // namespace vending
