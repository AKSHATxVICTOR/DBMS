#include "plaindb/cli/Context.hpp"

namespace plaindb::cli {

std::string SessionContext::prompt() const {
    std::string result = "plaindb";
    if (database) result += ">" + *database;
    if (table) result += ">" + *table;
    return result + "> ";
}

void SessionContext::moveUp() {
    if (level == ContextLevel::Table) {
        table.reset();
        level = ContextLevel::Database;
    } else if (level == ContextLevel::Database) {
        database.reset();
        level = ContextLevel::Root;
    }
}

}  // namespace plaindb::cli

