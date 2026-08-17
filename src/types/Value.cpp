#include "plaindb/types/Value.hpp"

namespace plaindb::types {

DataType typeOf(const Value& value) {
    return std::visit(
        [](const auto& item) -> DataType {
            using T = std::decay_t<decltype(item)>;
            if constexpr (std::is_same_v<T, std::monostate>) return DataType::Null;
            if constexpr (std::is_same_v<T, bool>) return DataType::Boolean;
            if constexpr (std::is_same_v<T, std::int64_t>) return DataType::Integer;
            if constexpr (std::is_same_v<T, double>) return DataType::Decimal;
            if constexpr (std::is_same_v<T, Date>) return DataType::Date;
            return DataType::Text;
        },
        value);
}

}  // namespace plaindb::types

