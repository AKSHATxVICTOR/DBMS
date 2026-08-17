#include "plaindb/language/Lexer.hpp"

#include <cctype>
#include <algorithm>
#include <stdexcept>

namespace {

bool isKeyword(const std::string& text) {
    static constexpr const char* keywords[] = {
        "show", "db", "create", "connect", "delete", "info", "exit", "tables", "table", "describe",
        "rename", "to", "insert", "where", "first", "all", "sorted", "by", "ascending", "descending",
        "count", "change", "add", "column", "remove", "type", "of", "on", "indexes", "index", "explain",
        "begin", "commit", "rollback", "transaction", "status", "is", "not", "greater", "less", "than",
        "at", "least", "most", "null", "and", "or", "boolean", "integer", "decimal", "date", "text",
    };
    return std::any_of(std::begin(keywords), std::end(keywords), [&text](const char* keyword) { return text == keyword; });
}

std::string lower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}

bool allDigits(const std::string& text, std::size_t begin, std::size_t end) {
    return begin < end && std::all_of(text.begin() + static_cast<std::ptrdiff_t>(begin), text.begin() + static_cast<std::ptrdiff_t>(end),
        [](unsigned char c) { return std::isdigit(c) != 0; });
}

bool isInteger(const std::string& text) {
    const auto begin = !text.empty() && (text.front() == '-' || text.front() == '+') ? 1U : 0U;
    return allDigits(text, begin, text.size());
}

bool isDecimal(const std::string& text) {
    const auto begin = !text.empty() && (text.front() == '-' || text.front() == '+') ? 1U : 0U;
    const auto dot = text.find('.', begin);
    return dot != std::string::npos && text.find('.', dot + 1) == std::string::npos &&
           allDigits(text, begin, dot) && allDigits(text, dot + 1, text.size());
}

bool isDate(const std::string& text) {
    return text.size() == 10 && text[2] == '-' && text[5] == '-' &&
           allDigits(text, 0, 2) && allDigits(text, 3, 5) && allDigits(text, 6, 10);
}

}  // namespace

namespace plaindb::language {

std::vector<Token> Lexer::tokenize(const std::string& input) const {
    std::vector<Token> tokens;
    std::size_t i = 0;
    while (i < input.size()) {
        if (std::isspace(static_cast<unsigned char>(input[i]))) { ++i; continue; }
        const auto start = i;
        if (input[i] == '(' || input[i] == ')') throw std::runtime_error("Parenthesized conditions are not supported; use 'and'");
        if (input[i] == ',') { tokens.push_back({TokenKind::Comma, ",", i++}); continue; }
        if (input[i] == '.') {
            if (i + 1 >= input.size() || input[i + 1] != '.') throw std::runtime_error("Unexpected '.'; use .. to move up");
            tokens.push_back({TokenKind::DotDot, "..", i}); i += 2; continue;
        }
        if (input[i] == '!') {
            if (i + 1 >= input.size() || input[i + 1] != '=') throw std::runtime_error("Unexpected '!'; use !=");
            tokens.push_back({TokenKind::NotEquals, "!=", i}); i += 2; continue;
        }
        if (input[i] == '>' || input[i] == '<') {
            const char symbol = input[i++];
            const bool equal = i < input.size() && input[i] == '=';
            if (equal) ++i;
            tokens.push_back({symbol == '>' ? (equal ? TokenKind::GreaterOrEqual : TokenKind::Greater)
                                            : (equal ? TokenKind::LessOrEqual : TokenKind::Less),
                              input.substr(start, i - start), start});
            continue;
        }
        if (input[i] == '=') { tokens.push_back({TokenKind::Equals, "=", i++}); continue; }
        while (i < input.size() && !std::isspace(static_cast<unsigned char>(input[i])) && input[i] != ',') {
            if (input[i] == '=' || input[i] == '>' || input[i] == '<' || input[i] == '!') break;
            ++i;
        }
        const std::string text = input.substr(start, i - start);
        if (text.empty()) throw std::runtime_error("Unexpected character at position " + std::to_string(i));
        const auto folded = lower(text);
        const auto kind = folded == "-help" ? TokenKind::Help
            : isDate(text) ? TokenKind::Date
            : isInteger(text) ? TokenKind::Integer
            : isDecimal(text) ? TokenKind::Decimal
            : isKeyword(folded) ? TokenKind::Keyword
            : TokenKind::Identifier;
        tokens.push_back({kind, text, start});
    }
    tokens.push_back({TokenKind::End, {}, input.size()});
    return tokens;
}

}  // namespace plaindb::language
