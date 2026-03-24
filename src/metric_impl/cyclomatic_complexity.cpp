#include "metric_impl/cyclomatic_complexity.hpp"

#include <array>
#include <regex>
#include <string>
#include <string_view>

namespace analyzer::metric::metric_impl {
namespace {

struct NodeCounts {
    int real = 0;
    int dummy = 0;
};

NodeCounts CountNodes(const std::string &ast, std::string_view node_type) {
    const std::regex pattern("\\(" + std::string(node_type) + R"( \[(\d+), (\d+)\] - \[(\d+), (\d+)\])");

    NodeCounts counts;

    for (std::sregex_iterator it(ast.begin(), ast.end(), pattern), end; it != end; ++it) {
        const auto &match = *it;

        const int start_row = std::stoi(match[1].str());
        const int start_col = std::stoi(match[2].str());
        const int end_row = std::stoi(match[3].str());
        const int end_col = std::stoi(match[4].str());

        const bool is_dummy_node = start_row == 0 && start_col == 0 && end_row == 0 && end_col == 0;

        if (is_dummy_node) {
            ++counts.dummy;
        } else {
            ++counts.real;
        }
    }

    return counts;
}

} // namespace

std::string CyclomaticComplexityMetric::Name() const {
    return kName;
}

analyzer::metric::MetricResult::ValueType CyclomaticComplexityMetric::CalculateImpl(const function::Function &f) const {
    const auto &function_ast = f.ast;

    constexpr std::array<std::string_view, 11> complexity_nodes = {
        "if_statement",  "elif_clause",    "else_clause", "for_statement",    "while_statement",        "try_statement",
        "except_clause", "finally_clause", "case_clause", "assert_statement", "conditional_expression",
    };

    int occurrences = 0;
    for (const auto node_type : complexity_nodes) {
        const auto counts = CountNodes(function_ast, node_type);
        occurrences += std::max(counts.real, counts.dummy);
    }

    return occurrences + 1;
}

} // namespace analyzer::metric::metric_impl
