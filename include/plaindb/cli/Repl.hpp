#pragma once

#include "plaindb/cli/Context.hpp"

#include <string>

namespace plaindb::cli {

class Repl {
public:
    void run();

private:
    SessionContext context_;
    bool running_{true};

    void handleLine(const std::string& line);
    void printHelp() const;
};

}  // namespace plaindb::cli

