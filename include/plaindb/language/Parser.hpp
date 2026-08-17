#pragma once

#include "plaindb/cli/Context.hpp"
#include "plaindb/language/Ast.hpp"

#include <string>

namespace plaindb::language {

class Parser {
public:
    [[nodiscard]] Command parse(const std::string& input, cli::ContextLevel context) const;
};

}  // namespace plaindb::language
