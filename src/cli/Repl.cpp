#include "plaindb/cli/Repl.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>

namespace {

std::string trim(std::string value) {
    const auto notSpace = [](unsigned char c) { return !std::isspace(c); };
    value.erase(value.begin(), std::find_if(value.begin(), value.end(), notSpace));
    value.erase(std::find_if(value.rbegin(), value.rend(), notSpace).base(), value.end());
    return value;
}

}  // namespace

namespace plaindb::cli {

void Repl::run() {
    std::cout << "PlainDB development shell. Use -help for commands.\n";
    while (running_) {
        std::cout << context_.prompt();
        std::string line;
        if (!std::getline(std::cin, line)) break;
        handleLine(trim(std::move(line)));
    }
}

void Repl::handleLine(const std::string& line) {
    if (line.empty()) return;
    if (line == "exit") {
        running_ = false;
    } else if (line == "-help") {
        printHelp();
    } else if (line == "..") {
        context_.moveUp();
    } else {
        std::cout << "Command parser not implemented yet: " << line << '\n';
    }
}

void Repl::printHelp() const {
    using enum ContextLevel;
    switch (context_.level) {
        case Root:
            std::cout << "show | create db <name> | connect <db> | delete db <db> | -help | exit\n";
            break;
        case Database:
            std::cout << "show | create table <name> | connect <table> | describe <table> | .. | -help | exit\n";
            break;
        case Table:
            std::cout << "insert | show | change | delete | describe | add | begin | commit | rollback | .. | -help | exit\n";
            break;
    }
}

}  // namespace plaindb::cli

