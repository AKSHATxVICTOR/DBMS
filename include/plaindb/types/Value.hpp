#pragma once

#include <cstdint>
#include <string>
#include <variant>

namespace plaindb::types {

struct Date {
    std::int32_t year{};
    std::uint8_t month{};
    std::uint8_t day{};
    auto operator<=>(const Date&) const = default;
};

enum class DataType { Unknown, Null, Boolean, Integer, Decimal, Date, Text };

using Value = std::variant<std::monostate, bool, std::int64_t, double, Date, std::string>;

[[nodiscard]] DataType typeOf(const Value& value);

}  // namespace plaindb::types

