#pragma once

#include "plaindb/types/Value.hpp"

#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace plaindb::language {

struct ExitCommand {};
struct HelpCommand {};
struct UpCommand {};
struct ShowDatabasesCommand { bool explicitDb{}; };
struct CreateDatabaseCommand { std::string name; };
struct ConnectCommand { std::string name; };
struct DeleteDatabaseCommand { std::string name; };
struct InfoDatabaseCommand { std::string name; };
struct CreateTableCommand { std::string name; };
struct ShowTablesCommand {};
struct DescribeTableCommand { std::string name; };
struct RenameTableCommand { std::string oldName; std::string newName; };
struct DeleteTableCommand { std::string name; };

struct Assignment { std::string column; types::Value value; };
enum class ComparisonOperator { Equal, NotEqual, Greater, Less, AtLeast, AtMost, IsNull, IsNotNull };
struct Condition { std::string column; ComparisonOperator operation{ComparisonOperator::Equal}; std::optional<types::Value> value; };
struct SortSpec { std::string column; bool ascending{true}; };
struct InsertCommand { std::vector<Assignment> assignments; };
struct ShowRecordsCommand {
    std::vector<std::string> columns;
    std::optional<Condition> condition;
    std::optional<std::uint64_t> first;
    std::optional<SortSpec> sort;
};
struct CountCommand { std::optional<Condition> condition; };
struct ChangeCommand { std::vector<Assignment> assignments; Condition condition; };
struct DeleteRecordsCommand { Condition condition; };
struct DescribeCurrentTableCommand {};
struct AddColumnCommand { std::string column; std::optional<Assignment> assignment; std::optional<Condition> condition; };
struct RenameColumnCommand { std::string oldName; std::string newName; };
struct RemoveColumnCommand { std::string column; };
struct ChangeTypeCommand { std::string column; types::DataType type{types::DataType::Unknown}; };
struct CreateIndexCommand { std::string column; };
struct ShowIndexesCommand {};
struct DeleteIndexCommand { std::string column; };
struct ExplainCommand { ShowRecordsCommand query; };
struct BeginCommand {};
struct CommitCommand {};
struct RollbackCommand {};
struct TransactionStatusCommand {};

using Command = std::variant<ExitCommand, HelpCommand, UpCommand,
    ShowDatabasesCommand, CreateDatabaseCommand, ConnectCommand, DeleteDatabaseCommand, InfoDatabaseCommand,
    CreateTableCommand, ShowTablesCommand, DescribeTableCommand, RenameTableCommand, DeleteTableCommand,
    InsertCommand, ShowRecordsCommand, CountCommand, ChangeCommand, DeleteRecordsCommand,
    DescribeCurrentTableCommand, AddColumnCommand, RenameColumnCommand, RemoveColumnCommand, ChangeTypeCommand,
    CreateIndexCommand, ShowIndexesCommand, DeleteIndexCommand, ExplainCommand, BeginCommand, CommitCommand,
    RollbackCommand, TransactionStatusCommand>;

class ParseError : public std::runtime_error { public: using std::runtime_error::runtime_error; };

}  // namespace plaindb::language
