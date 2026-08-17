#pragma once

#include <optional>
#include <string>

namespace plaindb::cli {

enum class ContextLevel { Root, Database, Table };

struct SessionContext {
    ContextLevel level{ContextLevel::Root};
    std::optional<std::string> database;
    std::optional<std::string> table;

    [[nodiscard]] std::string prompt() const;
    void moveUp();
};

}  // namespace plaindb::cli

