#include "metric_impl/code_lines_count.hpp"

#include <ranges>

#include "utils.hpp"

namespace analyzer::metric::metric_impl {

std::string CodeLinesCountMetric::Name() const { return kName; }

MetricResult::ValueType CodeLinesCountMetric::CalculateImpl(const function::Function &f) const {
    const auto &function_ast = f.ast;

    auto line_number = [&](std::size_t start_pos) {
        const auto line_pos = function_ast.find("[", start_pos);
        const auto comma_pos = function_ast.find(",", line_pos);
        return ToInt(function_ast.substr(line_pos + 1, comma_pos - line_pos - 1));
    };

    const int start_line = line_number(0);
    const int end_line = line_number(function_ast.find("] -"));

    auto is_code_line = [&](int line) {
        const auto line_marker = "[" + std::to_string(line) + ",";
        const auto line_pos = function_ast.find(line_marker);
        if (line_pos == std::string::npos) {
            return false;
        }

        const auto node_start = function_ast.rfind('(', line_pos);
        if (node_start == std::string::npos) {
            return false;
        }

        const auto node_end = function_ast.find_first_of(" \n[", node_start + 1);
        const std::string_view node_type(function_ast.data() + node_start + 1, node_end - node_start - 1);
        return node_type != "comment";
    };

    return static_cast<int>(std::ranges::distance(std::views::iota(start_line + 1, end_line + 1) |
                                                  std::views::filter(is_code_line)));
}

}  // namespace analyzer::metric::metric_impl
