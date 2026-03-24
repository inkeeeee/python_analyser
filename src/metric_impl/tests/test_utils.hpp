#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "function.hpp"

namespace analyzer::metric::metric_impl::test {

struct FunctionFixture {
    std::string filename;
    std::string name;
    std::vector<std::pair<int, std::string>> lines;
    std::vector<std::string> complexity_nodes;
    int parameters_count;
};

inline std::string BuildAst(const FunctionFixture &fixture) {
    const int end_line = fixture.lines.empty() ? 0 : fixture.lines.back().first;
    std::string ast = "(function_definition [0, 0] - [" + std::to_string(end_line) + ", 0] ";
    ast += "name: (identifier [0, 4] - [0, " + std::to_string(4 + fixture.name.size()) + "]) ";
    ast += "parameters [0, 0] - [0, 0] (parameters";
    for (int i = 0; i < fixture.parameters_count; ++i) {
        ast += " (identifier [0, 0] - [0, 0])";
    }
    ast += ") ";
    for (const auto &[line, node_type] : fixture.lines) {
        ast += "(" + node_type + " [" + std::to_string(line) + ", 0] - [" + std::to_string(line) + ", 1]) ";
    }
    for (const auto &node : fixture.complexity_nodes) {
        ast += "(" + node + " [0, 0] - [0, 0]) ";
    }
    ast += ")";
    return ast;
}

inline analyzer::function::Function MakeFunction(const FunctionFixture &fixture) {
    return analyzer::function::Function{.filename = fixture.filename,
                                        .class_name = std::nullopt,
                                        .name = fixture.name,
                                        .ast = BuildAst(fixture)};
}

inline const std::map<std::string, FunctionFixture> &Fixtures() {
    static const std::map<std::string, FunctionFixture> fixtures = {
        {"comments.py", {"comments.py", "Func_comments", {{1, "comment"}, {2, "assignment"}, {3, "comment"},
                                                              {4, "comment"}, {5, "assignment"}, {6, "assignment"}},
                          {}, 3}},
        {"exceptions.py", {"exceptions.py", "Try_Exceptions",
                            {{1, "try_statement"}, {2, "assignment"}, {3, "assert_statement"},
                             {4, "except_clause"}, {5, "expression_statement"}, {6, "finally_clause"},
                             {7, "expression_statement"}},
                            {"try_statement", "except_clause", "finally_clause", "assert_statement"}, 0}},
        {"if.py", {"if.py", "testIf", {{1, "if_statement"}, {2, "return_statement"}, {3, "return_statement"}},
                   {"if_statement"}, 1}},
        {"loops.py", {"loops.py", "TestLoops",
                        {{1, "for_statement"}, {2, "while_statement"}, {3, "if_statement"},
                         {4, "expression_statement"}, {5, "expression_statement"}, {6, "return_statement"}},
                        {"for_statement", "while_statement", "if_statement"}, 1}},
        {"many_lines.py", {"many_lines.py", "testmultiline",
                             {{1, "assignment"}, {2, "integer"}, {3, "integer"}, {4, "assignment"},
                              {6, "expression_statement"}, {7, "expression_statement"}, {9, "expression_statement"},
                              {10, "expression_statement"}, {11, "expression_statement"}, {13, "assert_statement"}},
                             {"assert_statement"}, 0}},
        {"many_parameters.py", {"many_parameters.py", "__test_multiparameters__",
                                  {{1, "assert_statement"}}, {"assert_statement"}, 5}},
        {"match_case.py", {"match_case.py", "test_Match_case",
                             {{1, "match_statement"}, {2, "case_clause"}, {3, "return_statement"},
                              {4, "case_clause"}, {5, "return_statement"}, {6, "case_clause"},
                              {7, "return_statement"}},
                             {"case_clause", "case_clause", "case_clause"}, 1}},
        {"nested_if.py", {"nested_if.py", "Testnestedif",
                            {{1, "if_statement"}, {2, "if_statement"}, {3, "assert_statement"},
                             {4, "elif_clause"}, {5, "return_statement"}, {6, "else_clause"},
                             {7, "return_statement"}, {8, "return_statement"}},
                            {"if_statement", "if_statement", "elif_clause", "else_clause", "assert_statement"},
                            2}},
        {"simple.py", {"simple.py", "test_simple",
                         {{1, "assignment"}, {2, "assignment"}, {3, "assignment"},
                          {4, "expression_statement"}, {6, "assert_statement"}},
                         {"assert_statement"}, 0}},
        {"ternary.py", {"ternary.py", "teSt_ternary", {{1, "return_statement"}},
                          {"conditional_expression", "conditional_expression"}, 1}},
    };
    return fixtures;
}

inline analyzer::function::Function FunctionByFile(const std::string &filename) {
    const auto &fixtures = Fixtures();
    const auto it = fixtures.find(filename);
    if (it == fixtures.end()) {
        throw std::runtime_error("Unknown test fixture: " + filename);
    }
    return MakeFunction(it->second);
}

}  // namespace analyzer::metric::metric_impl::test
