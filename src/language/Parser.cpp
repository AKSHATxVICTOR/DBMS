#include "plaindb/language/Parser.hpp"

#include "plaindb/language/Lexer.hpp"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace plaindb::language {
namespace {

std::string lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

bool textToken(TokenKind kind) {
    return kind == TokenKind::Keyword || kind == TokenKind::Identifier || kind == TokenKind::Integer ||
           kind == TokenKind::Decimal || kind == TokenKind::Date;
}

std::string join(const std::vector<Token>& tokens, std::size_t begin, std::size_t end) {
    if (begin >= end) throw ParseError("Expected a name or value");
    std::string result;
    for (std::size_t i = begin; i < end; ++i) {
        if (!result.empty()) result += ' ';
        result += tokens[i].text;
    }
    return result;
}

types::Value parseValue(const std::string& text) {
    const auto folded = lower(text);
    if (folded == "null") return std::monostate{};
    if (folded == "true") return true;
    if (folded == "false") return false;
    std::int64_t integer{};
    const auto integerResult = std::from_chars(text.data(), text.data() + text.size(), integer);
    if (integerResult.ec == std::errc{} && integerResult.ptr == text.data() + text.size()) return integer;
    double decimal{};
    std::istringstream decimalStream(text);
    decimalStream >> decimal;
    if (!decimalStream.fail() && decimalStream.eof()) return decimal;
    if (text.size() == 10 && text[2] == '-' && text[5] == '-') {
        int day{}, month{}, year{};
        if (std::sscanf(text.c_str(), "%d-%d-%d", &day, &month, &year) == 3 && day >= 1 && day <= 31 && month >= 1 && month <= 12) {
            return types::Date{year, static_cast<std::uint8_t>(month), static_cast<std::uint8_t>(day)};
        }
    }
    return text;
}

class Cursor {
public:
    explicit Cursor(std::vector<Token> tokens) : tokens_(std::move(tokens)) {}

    [[nodiscard]] bool end() const { return peek().kind == TokenKind::End; }
    [[nodiscard]] const Token& peek() const { return tokens_[index_]; }
    const Token& take() { return tokens_[index_++]; }
    [[nodiscard]] bool wordIs(const std::string& value) const { return textToken(peek().kind) && lower(peek().text) == value; }
    [[nodiscard]] bool takeWord(const std::string& value) { if (!wordIs(value)) return false; ++index_; return true; }
    void requireWord(const std::string& value) { if (!takeWord(value)) throw ParseError("Expected '" + value + "'"); }
    void requireEnd() const { if (!end()) throw ParseError("Unexpected input near '" + peek().text + "'"); }

    std::string nameUntil(const std::string& stop) {
        const auto begin = index_;
        while (!end() && !wordIs(stop)) ++index_;
        return join(tokens_, begin, index_);
    }

    std::string nameUntilWord(const std::string& first, const std::string& second) {
        const auto begin = index_;
        while (!end() && !(wordIs(first) && index_ + 1 < tokens_.size() && textToken(tokens_[index_ + 1].kind) && lower(tokens_[index_ + 1].text) == second)) ++index_;
        return join(tokens_, begin, index_);
    }

    std::vector<Token> takeUntilCommaOr(const std::string& stopWord, bool stopOnWord) {
        const auto begin = index_;
        while (!end() && peek().kind != TokenKind::Comma && !(stopOnWord && wordIs(stopWord))) ++index_;
        return {tokens_.begin() + static_cast<std::ptrdiff_t>(begin), tokens_.begin() + static_cast<std::ptrdiff_t>(index_)};
    }

    Assignment assignment(bool stopOnWhere) {
        const auto begin = index_;
        while (!end() && peek().kind != TokenKind::Equals && peek().kind != TokenKind::Comma && !(stopOnWhere && wordIs("where"))) ++index_;
        if (peek().kind != TokenKind::Equals) throw ParseError("Assignment must use column = value");
        const auto equals = index_++;
        const auto valueBegin = index_;
        while (!end() && peek().kind != TokenKind::Comma && !(stopOnWhere && wordIs("where"))) ++index_;
        if (valueBegin == index_) throw ParseError("Assignment value cannot be empty");
        return {join(tokens_, begin, equals), parseValue(join(tokens_, valueBegin, index_))};
    }

    std::vector<Assignment> assignments(bool stopOnWhere) {
        std::vector<Assignment> result;
        result.push_back(assignment(stopOnWhere));
        while (peek().kind == TokenKind::Comma) { take(); result.push_back(assignment(stopOnWhere)); }
        return result;
    }

    Condition condition() {
        const auto columnBegin = index_;
        while (!end() && textToken(peek().kind) && !wordIs("is") && peek().kind != TokenKind::Equals) ++index_;
        if (columnBegin == index_) throw ParseError("Condition column cannot be empty");
        Condition result{join(tokens_, columnBegin, index_), ComparisonOperator::Equal, std::nullopt};
        if (end()) throw ParseError("Condition operator is missing");
        if (peek().kind == TokenKind::Equals) { take(); result.operation = ComparisonOperator::Equal; }
        else if (peek().kind == TokenKind::NotEquals) { take(); result.operation = ComparisonOperator::NotEqual; }
        else if (peek().kind == TokenKind::Greater) { take(); result.operation = ComparisonOperator::Greater; }
        else if (peek().kind == TokenKind::Less) { take(); result.operation = ComparisonOperator::Less; }
        else if (peek().kind == TokenKind::GreaterOrEqual) { take(); result.operation = ComparisonOperator::AtLeast; }
        else if (peek().kind == TokenKind::LessOrEqual) { take(); result.operation = ComparisonOperator::AtMost; }
        else {
            requireWord("is");
            if (takeWord("not")) {
                result.operation = ComparisonOperator::IsNotNull;
                if (takeWord("null")) return result;
                result.operation = ComparisonOperator::NotEqual;
            } else if (takeWord("null")) {
                result.operation = ComparisonOperator::IsNull;
                return result;
            } else if (takeWord("greater")) {
                requireWord("than"); result.operation = ComparisonOperator::Greater;
            } else if (takeWord("less")) {
                requireWord("than"); result.operation = ComparisonOperator::Less;
            } else if (takeWord("at")) {
                if (takeWord("least")) result.operation = ComparisonOperator::AtLeast;
                else { requireWord("most"); result.operation = ComparisonOperator::AtMost; }
            } else result.operation = ComparisonOperator::Equal;
        }
        const auto valueBegin = index_;
        while (!end() && !wordIs("and")) {
            if (wordIs("or")) throw ParseError("Only 'and' conditions are supported");
            ++index_;
        }
        if (valueBegin == index_) throw ParseError("Condition value cannot be empty");
        result.value = parseValue(join(tokens_, valueBegin, index_));
        return result;
    }

    void requireComma() { if (peek().kind != TokenKind::Comma) throw ParseError("Expected ','"); take(); }
    void requireKind(TokenKind kind, const std::string& expected) { if (peek().kind != kind) throw ParseError("Expected " + expected); take(); }
    std::uint64_t count() { if (peek().kind != TokenKind::Integer) throw ParseError("Expected a count"); const auto text = take().text; std::uint64_t value{}; const auto r = std::from_chars(text.data(), text.data() + text.size(), value); if (r.ec != std::errc{} || r.ptr != text.data() + text.size()) throw ParseError("Count must be a non-negative integer"); return value; }

private:
    std::vector<Token> tokens_;
    std::size_t index_{};
};

Command parseShow(Cursor& c, cli::ContextLevel context) {
    if (context == cli::ContextLevel::Root) {
        if (c.takeWord("tables")) throw ParseError("'show tables' is valid only in database context");
        const bool explicitDb = c.takeWord("db"); c.requireEnd(); return ShowDatabasesCommand{explicitDb};
    }
    if (context == cli::ContextLevel::Database) { if (c.takeWord("tables")) c.requireEnd(); else c.requireEnd(); return ShowTablesCommand{}; }
    ShowRecordsCommand result;
    if (c.takeWord("first")) { result.first = c.count(); c.requireEnd(); return result; }
    if (c.takeWord("all")) {
        c.requireWord("sorted"); c.requireWord("by");
        result.sort = SortSpec{c.take().text, true};
        if (c.takeWord("descending")) result.sort->ascending = false;
        else c.requireWord("ascending");
        c.requireEnd(); return result;
    }
    if (c.takeWord("where")) result.condition = c.condition();
    else if (!c.end()) {
        while (!c.end() && !c.wordIs("where")) {
            if (!textToken(c.peek().kind)) throw ParseError("Expected a column name");
            result.columns.push_back(c.take().text);
            if (!c.end() && !c.wordIs("where")) c.requireComma();
        }
        if (c.takeWord("where")) result.condition = c.condition();
    }
    c.requireEnd(); return result;
}

}  // namespace

Command Parser::parse(const std::string& input, cli::ContextLevel context) const {
    Cursor c{Lexer{}.tokenize(input)};
    if (c.end()) throw ParseError("Command cannot be empty");
    if (c.peek().kind == TokenKind::Help) { c.take(); c.requireEnd(); return HelpCommand{}; }
    if (c.peek().kind == TokenKind::DotDot) { c.take(); c.requireEnd(); if (context == cli::ContextLevel::Root) throw ParseError("Already at root context"); return UpCommand{}; }
    if (c.wordIs("exit")) { c.take(); c.requireEnd(); return ExitCommand{}; }

    if (c.takeWord("show")) {
        if (context == cli::ContextLevel::Table && c.takeWord("indexes")) { c.requireEnd(); return ShowIndexesCommand{}; }
        return parseShow(c, context);
    }
    if (context == cli::ContextLevel::Root) {
        if (c.takeWord("create")) {
            if (c.takeWord("table")) throw ParseError("'create table' is valid only in database context; connect to a database first");
            c.requireWord("db"); const auto name = c.nameUntil(""); c.requireEnd(); return CreateDatabaseCommand{name};
        }
        if (c.takeWord("connect")) { const auto name = c.nameUntil(""); c.requireEnd(); return ConnectCommand{name}; }
        if (c.takeWord("delete")) {
            if (c.takeWord("table")) throw ParseError("'delete table' is valid only in database context; connect to a database first");
            c.requireWord("db"); const auto name = c.nameUntil(""); c.requireEnd(); return DeleteDatabaseCommand{name};
        }
        if (c.takeWord("info")) { const auto name = c.nameUntil(""); c.requireEnd(); return InfoDatabaseCommand{name}; }
        if (c.wordIs("describe") || c.wordIs("insert") || c.wordIs("count")) throw ParseError("That command is valid only in table context");
    } else if (context == cli::ContextLevel::Database) {
        if (c.takeWord("create")) {
            if (c.takeWord("db")) throw ParseError("'create db' is valid only in root context; use '..' first");
            c.requireWord("table"); const auto name = c.nameUntil(""); c.requireEnd(); return CreateTableCommand{name};
        }
        if (c.takeWord("connect")) { const auto name = c.nameUntil(""); c.requireEnd(); return ConnectCommand{name}; }
        if (c.takeWord("describe")) { const auto name = c.nameUntil(""); c.requireEnd(); return DescribeTableCommand{name}; }
        if (c.takeWord("rename")) { c.requireWord("table"); const auto oldName = c.nameUntil("to"); c.requireWord("to"); const auto newName = c.nameUntil(""); c.requireEnd(); return RenameTableCommand{oldName, newName}; }
        if (c.takeWord("delete")) {
            if (c.takeWord("db")) throw ParseError("'delete db' is valid only in root context; use '..' first");
            c.requireWord("table"); const auto name = c.nameUntil(""); c.requireEnd(); return DeleteTableCommand{name};
        }
        if (c.wordIs("insert") || c.wordIs("count") || c.wordIs("change")) throw ParseError("That command is valid only in table context; connect to a table first");
    } else {
        if (c.takeWord("insert")) { return InsertCommand{c.assignments(false)}; }
        if (c.takeWord("count")) { CountCommand result; if (c.takeWord("where")) result.condition = c.condition(); c.requireEnd(); return result; }
        if (c.takeWord("change")) {
            if (c.takeWord("type")) {
                c.requireWord("of"); const auto column = c.take().text; c.requireWord("to"); const auto type = lower(c.take().text);
                const auto dataType = type == "boolean" ? types::DataType::Boolean : type == "integer" ? types::DataType::Integer : type == "decimal" ? types::DataType::Decimal : type == "date" ? types::DataType::Date : type == "text" ? types::DataType::Text : types::DataType::Unknown;
                if (dataType == types::DataType::Unknown) throw ParseError("Unknown data type");
                c.requireEnd(); return ChangeTypeCommand{column, dataType};
            }
            auto assignments = c.assignments(true); c.requireWord("where"); auto condition = c.condition(); c.requireEnd(); return ChangeCommand{std::move(assignments), std::move(condition)};
        }
        if (c.takeWord("delete")) { c.requireWord("where"); auto condition = c.condition(); c.requireEnd(); return DeleteRecordsCommand{std::move(condition)}; }
        if (c.takeWord("describe")) { c.requireEnd(); return DescribeCurrentTableCommand{}; }
        if (c.takeWord("add")) {
            const auto column = c.take().text; AddColumnCommand result{column, std::nullopt, std::nullopt};
            if (!c.end()) { c.requireKind(TokenKind::Equals, "'='"); const auto valueBegin = c.take().text; result.assignment = Assignment{column, parseValue(valueBegin)}; }
            if (c.takeWord("where")) result.condition = c.condition();
            c.requireEnd(); return result;
        }
        if (c.takeWord("rename")) { c.requireWord("column"); const auto oldName = c.take().text; c.requireWord("to"); const auto newName = c.take().text; c.requireEnd(); return RenameColumnCommand{oldName, newName}; }
        if (c.takeWord("remove")) { c.requireWord("column"); const auto column = c.take().text; c.requireEnd(); return RemoveColumnCommand{column}; }
        if (c.takeWord("create")) { c.requireWord("index"); c.requireWord("on"); const auto column = c.take().text; c.requireEnd(); return CreateIndexCommand{column}; }
        if (c.takeWord("delete")) { c.requireWord("index"); c.requireWord("on"); const auto column = c.take().text; c.requireEnd(); return DeleteIndexCommand{column}; }
        if (c.takeWord("explain")) { c.requireWord("show"); return ExplainCommand{std::get<ShowRecordsCommand>(parseShow(c, cli::ContextLevel::Table))}; }
        if (c.takeWord("begin")) { c.requireEnd(); return BeginCommand{}; }
        if (c.takeWord("commit")) { c.requireEnd(); return CommitCommand{}; }
        if (c.takeWord("rollback")) { c.requireEnd(); return RollbackCommand{}; }
        if (c.takeWord("transaction")) { c.requireWord("status"); c.requireEnd(); return TransactionStatusCommand{}; }
    }
    throw ParseError("Unknown or context-invalid command");
}

}  // namespace plaindb::language
