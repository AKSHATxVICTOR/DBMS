# PlainDB Language v0.1

This is the initial command contract. Commands are case-insensitive; identifiers and text values preserve their original content after trimming.

## Root

```text
show
show db
create db <name>
connect <database>
delete db <database>
info <database>
-help
exit
```

## Database

```text
show
show tables
create table <name>
connect <table>
describe <table>
rename table <old> to <new>
delete table <name>
..
-help
exit
```

## Table

```text
insert <column=value, ...>
show
show <column, ...>
show where <condition>
show <column, ...> where <condition>
show first <count>
show all sorted by <column> ascending|descending
count
count where <condition>
change <column=value, ...> where <condition>
delete where <condition>
describe
add <column>
add <column=value> where <condition>
rename column <old> to <new>
remove column <column>
change type of <column> to <type>
create index on <column>
show indexes
delete index on <column>
explain show where <condition>
begin
commit
rollback
transaction status
connect <other-table>
..
-help
exit
```

## Conditions

```text
=   !=   >   <   >=   <=
is
is not
is greater than
is less than
is at least
is at most
is null
is not null
and
```

Only `and` is required in v1. Parenthesized conditions and `or` are out of scope.

## Assignment separation

Commas separate assignments:

```text
insert name = akshat kumar sinha, age = 18, date of joining = 01-12-1980
```

The first `=` inside each comma-delimited assignment separates the multiword column name from its unquoted value.

