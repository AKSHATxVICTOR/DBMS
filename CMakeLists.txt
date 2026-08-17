cmake_minimum_required(VERSION 3.20)
project(PlainDB VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(plaindb_core
    src/cli/Context.cpp
    src/cli/Repl.cpp
    src/language/Lexer.cpp
    src/language/Parser.cpp
    src/types/Value.cpp
)
target_include_directories(plaindb_core PUBLIC include)

if(MSVC)
    target_compile_options(plaindb_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(plaindb_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(plaindb src/main.cpp)
target_link_libraries(plaindb PRIVATE plaindb_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(context_test tests/ContextTest.cpp)
    target_link_libraries(context_test PRIVATE plaindb_core)
    add_test(NAME context_test COMMAND context_test)

    add_executable(language_test tests/LanguageTest.cpp)
    target_link_libraries(language_test PRIVATE plaindb_core)
    add_test(NAME language_test COMMAND language_test)

    add_executable(lexer_test tests/LexerTest.cpp)
    target_link_libraries(lexer_test PRIVATE plaindb_core)
    add_test(NAME lexer_test COMMAND lexer_test)

    add_executable(parser_context_test tests/ParserContextTest.cpp)
    target_link_libraries(parser_context_test PRIVATE plaindb_core)
    add_test(NAME parser_context_test COMMAND parser_context_test)
endif()
