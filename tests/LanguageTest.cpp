#include "plaindb/language/Ast.hpp"
#include "plaindb/language/Lexer.hpp"
#include "plaindb/language/Parser.hpp"

#include <cassert>
#include <stdexcept>

using namespace plaindb;
using namespace plaindb::language;

int main() {
    const auto tokens = Lexer{}.tokenize("INSERT name = akshat kumar, age >= 18, joined = 17-08-2026");
    assert(tokens[0].kind == TokenKind::Keyword && tokens[0].text == "INSERT");
    assert(tokens[2].kind == TokenKind::Equals);
    assert(tokens[7].kind == TokenKind::GreaterOrEqual);
    assert(tokens.back().kind == TokenKind::End);

    Parser parser;
    auto root = parser.parse("CrEaTe Db company", cli::ContextLevel::Root);
    assert(std::get<CreateDatabaseCommand>(root).name == "company");

    auto insert = std::get<InsertCommand>(parser.parse(
        "insert name = akshat kumar sinha, age = 18, joined = 17-08-2026", cli::ContextLevel::Table));
    assert(insert.assignments.size() == 3);
    assert(insert.assignments[0].column == "name");
    assert(std::get<std::string>(insert.assignments[0].value) == "akshat kumar sinha");
    assert(std::get<std::int64_t>(insert.assignments[1].value) == 18);
    assert((std::get<types::Date>(insert.assignments[2].value) == types::Date{2026, 8, 17}));

    auto show = std::get<ShowRecordsCommand>(parser.parse(
        "show name, age where age is at least 18", cli::ContextLevel::Table));
    assert((show.columns == std::vector<std::string>{"name", "age"}));
    assert(show.condition.has_value());
    assert(show.condition->operation == ComparisonOperator::AtLeast);
    assert(std::get<std::int64_t>(*show.condition->value) == 18);

    auto change = std::get<ChangeCommand>(parser.parse(
        "change salary = 60000 where name = akshat kumar sinha", cli::ContextLevel::Table));
    assert(change.assignments.size() == 1);
    assert(change.condition.column == "name");
    assert(std::get<std::string>(*change.condition.value) == "akshat kumar sinha");

    assert(std::holds_alternative<UpCommand>(parser.parse("..", cli::ContextLevel::Table)));
    assert(std::holds_alternative<HelpCommand>(parser.parse("-HELP", cli::ContextLevel::Database)));
    assert(std::holds_alternative<ShowIndexesCommand>(parser.parse("show indexes", cli::ContextLevel::Table)));

    bool rejected = false;
    try { (void)parser.parse("show where age = 18 or age = 19", cli::ContextLevel::Table); }
    catch (const ParseError&) { rejected = true; }
    assert(rejected);

    rejected = false;
    try { (void)parser.parse("insert name", cli::ContextLevel::Table); }
    catch (const ParseError&) { rejected = true; }
    assert(rejected);
}
