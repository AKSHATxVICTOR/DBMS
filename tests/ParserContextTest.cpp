#include "plaindb/language/Ast.hpp"
#include "plaindb/language/Parser.hpp"

#include <cassert>
#include <string>

using namespace plaindb;
using namespace plaindb::language;

void expectParseError(const Parser& parser, const std::string& input, cli::ContextLevel context, const std::string& messagePart) {
    try {
        (void)parser.parse(input, context);
        assert(false && "expected ParseError");
    } catch (const ParseError& error) {
        assert(std::string(error.what()).find(messagePart) != std::string::npos);
    }
}

int main() {
    const Parser parser;

    assert(std::get<ShowDatabasesCommand>(parser.parse("show", cli::ContextLevel::Root)).explicitDb == false);
    assert(std::get<ShowDatabasesCommand>(parser.parse("SHOW DB", cli::ContextLevel::Root)).explicitDb == true);
    assert(std::get<CreateDatabaseCommand>(parser.parse("create db company", cli::ContextLevel::Root)).name == "company");
    assert(std::get<ConnectCommand>(parser.parse("connect company", cli::ContextLevel::Root)).name == "company");
    assert(std::get<DeleteDatabaseCommand>(parser.parse("delete db company", cli::ContextLevel::Root)).name == "company");
    assert(std::get<InfoDatabaseCommand>(parser.parse("info company", cli::ContextLevel::Root)).name == "company");
    assert(std::holds_alternative<HelpCommand>(parser.parse("-help", cli::ContextLevel::Root)));
    assert(std::holds_alternative<ExitCommand>(parser.parse("EXIT", cli::ContextLevel::Root)));

    assert(std::holds_alternative<ShowTablesCommand>(parser.parse("show", cli::ContextLevel::Database)));
    assert(std::holds_alternative<ShowTablesCommand>(parser.parse("show tables", cli::ContextLevel::Database)));
    assert(std::get<CreateTableCommand>(parser.parse("create table employees", cli::ContextLevel::Database)).name == "employees");
    assert(std::get<ConnectCommand>(parser.parse("connect employees", cli::ContextLevel::Database)).name == "employees");
    assert(std::get<DescribeTableCommand>(parser.parse("describe employees", cli::ContextLevel::Database)).name == "employees");
    const auto rename = std::get<RenameTableCommand>(parser.parse("rename table old employees to current employees", cli::ContextLevel::Database));
    assert(rename.oldName == "old employees");
    assert(rename.newName == "current employees");
    assert(std::get<DeleteTableCommand>(parser.parse("delete table employees", cli::ContextLevel::Database)).name == "employees");
    assert(std::holds_alternative<UpCommand>(parser.parse("..", cli::ContextLevel::Database)));
    assert(std::holds_alternative<HelpCommand>(parser.parse("-HELP", cli::ContextLevel::Database)));
    assert(std::holds_alternative<ExitCommand>(parser.parse("exit", cli::ContextLevel::Database)));

    expectParseError(parser, "create table employees", cli::ContextLevel::Root, "database context");
    expectParseError(parser, "delete table employees", cli::ContextLevel::Root, "database context");
    expectParseError(parser, "show tables", cli::ContextLevel::Root, "database context");
    expectParseError(parser, "create db company", cli::ContextLevel::Database, "root context");
    expectParseError(parser, "delete db company", cli::ContextLevel::Database, "root context");
    expectParseError(parser, "insert name = akshat", cli::ContextLevel::Database, "table context");
    expectParseError(parser, "..", cli::ContextLevel::Root, "Already at root");

    expectParseError(parser, "create db", cli::ContextLevel::Root, "name");
    expectParseError(parser, "rename table employees", cli::ContextLevel::Database, "to");
    expectParseError(parser, "delete table", cli::ContextLevel::Database, "name");
}
