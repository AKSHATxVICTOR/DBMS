#include "plaindb/cli/Context.hpp"

#include <cassert>

int main() {
    using namespace plaindb::cli;
    SessionContext context;
    assert(context.prompt() == "plaindb> ");

    context.level = ContextLevel::Database;
    context.database = "company";
    assert(context.prompt() == "plaindb>company> ");

    context.level = ContextLevel::Table;
    context.table = "employees";
    assert(context.prompt() == "plaindb>company>employees> ");

    context.moveUp();
    assert(context.level == ContextLevel::Database);
    assert(!context.table.has_value());

    context.moveUp();
    assert(context.level == ContextLevel::Root);
    assert(!context.database.has_value());
}

