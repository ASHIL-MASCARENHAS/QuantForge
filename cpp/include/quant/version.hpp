#pragma once

#include <string_view>

namespace quantforge
{

[[nodiscard]]
constexpr std::string_view version() noexcept
{
    return "0.1.0";
}

} // namespace quantforge