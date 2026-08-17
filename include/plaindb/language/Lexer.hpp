#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace plaindb::language {

enum class TokenKind {
    Keyword,
    Identifier,
    Integer,
    Decimal,
    Date,
    Equals,
    NotEquals,
    Greater,
    Less,
    GreaterOrEqual,
    LessOrEqual,
    Comma,
    DotDot,
    Help,
    End,
};

struct Token {
    TokenKind kind{TokenKind::End};
    std::string text;
    std::size_t position{};
};

class Lexer {
public:
    [[nodiscard]] std::vector<Token> tokenize(const std::string& input) const;
};

}  // namespace plaindb::language
