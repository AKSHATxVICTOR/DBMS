#include "plaindb/language/Lexer.hpp"

#include <cassert>
#include <stdexcept>
#include <string>
#include <vector>

using namespace plaindb::language;

void assertToken(const Token& token, TokenKind kind, const std::string& text, std::size_t position) {
    assert(token.kind == kind);
    assert(token.text == text);
    assert(token.position == position);
}

int main() {
    const Lexer lexer;

    {
        const auto tokens = lexer.tokenize("CrEaTe Db company");
        assert(tokens.size() == 4);
        assertToken(tokens[0], TokenKind::Keyword, "CrEaTe", 0);
        assertToken(tokens[1], TokenKind::Keyword, "Db", 7);
        assertToken(tokens[2], TokenKind::Identifier, "company", 10);
        assertToken(tokens[3], TokenKind::End, "", 17);
    }

    {
        const auto tokens = lexer.tokenize("insert date of joining = 01-12-1980, score = -12, ratio = 3.50");
        assertToken(tokens[0], TokenKind::Keyword, "insert", 0);
        assertToken(tokens[1], TokenKind::Keyword, "date", 7);
        assertToken(tokens[2], TokenKind::Keyword, "of", 12);
        assertToken(tokens[3], TokenKind::Identifier, "joining", 15);
        assertToken(tokens[4], TokenKind::Equals, "=", 23);
        assertToken(tokens[5], TokenKind::Date, "01-12-1980", 25);
        assertToken(tokens[6], TokenKind::Comma, ",", 35);
        assertToken(tokens[7], TokenKind::Identifier, "score", 37);
        assertToken(tokens[8], TokenKind::Equals, "=", 43);
        assertToken(tokens[9], TokenKind::Integer, "-12", 45);
        assertToken(tokens[10], TokenKind::Comma, ",", 48);
        assertToken(tokens[11], TokenKind::Identifier, "ratio", 50);
        assertToken(tokens[12], TokenKind::Equals, "=", 56);
        assertToken(tokens[13], TokenKind::Decimal, "3.50", 58);
        assertToken(tokens[14], TokenKind::End, "", 62);
    }

    {
        const auto tokens = lexer.tokenize("show name, age where age is at least 18 and age != 100");
        assertToken(tokens[0], TokenKind::Keyword, "show", 0);
        assertToken(tokens[1], TokenKind::Identifier, "name", 5);
        assertToken(tokens[2], TokenKind::Comma, ",", 9);
        assertToken(tokens[3], TokenKind::Identifier, "age", 11);
        assertToken(tokens[4], TokenKind::Keyword, "where", 15);
        assertToken(tokens[5], TokenKind::Identifier, "age", 21);
        assertToken(tokens[6], TokenKind::Keyword, "is", 25);
        assertToken(tokens[7], TokenKind::Keyword, "at", 28);
        assertToken(tokens[8], TokenKind::Keyword, "least", 31);
        assertToken(tokens[9], TokenKind::Integer, "18", 37);
        assertToken(tokens[10], TokenKind::Keyword, "and", 40);
        assertToken(tokens[11], TokenKind::Identifier, "age", 44);
        assertToken(tokens[12], TokenKind::NotEquals, "!=", 48);
        assertToken(tokens[13], TokenKind::Integer, "100", 51);
    }

    {
        const auto tokens = lexer.tokenize("-HELP .. >= > <= < =");
        assertToken(tokens[0], TokenKind::Help, "-HELP", 0);
        assertToken(tokens[1], TokenKind::DotDot, "..", 6);
        assertToken(tokens[2], TokenKind::GreaterOrEqual, ">=", 9);
        assertToken(tokens[3], TokenKind::Greater, ">", 12);
        assertToken(tokens[4], TokenKind::LessOrEqual, "<=", 14);
        assertToken(tokens[5], TokenKind::Less, "<", 17);
        assertToken(tokens[6], TokenKind::Equals, "=", 19);
    }

    {
        const auto tokens = lexer.tokenize("name = Akshat Kumar Sinha");
        assertToken(tokens[0], TokenKind::Identifier, "name", 0);
        assertToken(tokens[2], TokenKind::Identifier, "Akshat", 7);
        assertToken(tokens[3], TokenKind::Identifier, "Kumar", 14);
        assertToken(tokens[4], TokenKind::Identifier, "Sinha", 20);
    }

    bool rejected = false;
    try { (void)lexer.tokenize("."); } catch (const std::runtime_error&) { rejected = true; }
    assert(rejected);
    rejected = false;
    try { (void)lexer.tokenize("!"); } catch (const std::runtime_error&) { rejected = true; }
    assert(rejected);
}
