#include "metric_impl/parameters_count.hpp"

#include <string_view>

namespace analyzer::metric::metric_impl {

std::string CountParametersMetric::Name() const { return kName; }

MetricResult::ValueType CountParametersMetric::CalculateImpl(const function::Function &f) const {
    const auto &function_ast = f.ast;
    const std::string parameters_marker = "(parameters";
    const auto params_start = function_ast.find(parameters_marker);
    if (params_start == std::string::npos) {
        return 0;
    }

    std::size_t balance = 1;
    auto params_end = params_start + parameters_marker.length();
    while (params_end < function_ast.size() && balance > 0) {
        if (function_ast[params_end] == '(') {
            ++balance;
        } else if (function_ast[params_end] == ')') {
            --balance;
        }
        ++params_end;
    }

    const std::string_view params_block(function_ast.data() + params_start, params_end - params_start);
    int count = 0;
    std::size_t pos = 0;
    const std::string marker = "(identifier";
    while ((pos = params_block.find(marker, pos)) != std::string_view::npos) {
        ++count;
        pos += marker.length();
    }
    return count;
}

}  // namespace analyzer::metric::metric_impl
