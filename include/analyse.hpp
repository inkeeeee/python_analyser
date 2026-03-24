#pragma once

#include <algorithm>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"

namespace analyzer {

namespace rv = std::ranges::views;
namespace rs = std::ranges;

using FunctionAnalysis = std::pair<function::Function, metric::MetricResults>;
using FunctionAnalysisList = std::vector<FunctionAnalysis>;
using GroupedFunctionAnalysis = std::vector<FunctionAnalysisList>;

inline auto AnalyseFunctions(const std::vector<std::string> &files,
                             const analyzer::metric::MetricExtractor &metric_extractor) {
    function::FunctionExtractor extractor;

    auto function_groups = files | rv::transform([](const std::string &filename) { return file::File(filename); }) |
                           rv::transform([&](const file::File &file) { return extractor.Get(file); });

    return function_groups | rv::join |
           rv::transform([&](const function::Function &func) {
               return FunctionAnalysis{func, metric_extractor.Get(func)};
           }) |
           rs::to<FunctionAnalysisList>();
}

inline auto SplitByClasses(const auto &analysis) {
    auto methods_only = analysis | rv::filter([](const auto &elem) { return elem.first.class_name.has_value(); }) |
                        rs::to<FunctionAnalysisList>();

    GroupedFunctionAnalysis result;
    rs::for_each(methods_only, [&](const auto &elem) {
        if (result.empty() || result.back().front().first.class_name != elem.first.class_name) {
            result.push_back({elem});
        } else {
            result.back().push_back(elem);
        }
    });
    return result;
}

inline auto SplitByFiles(const auto &analysis) {
    GroupedFunctionAnalysis result;
    rs::for_each(analysis, [&](const auto &elem) {
        if (result.empty() || result.back().front().first.filename != elem.first.filename) {
            result.push_back({elem});
        } else {
            result.back().push_back(elem);
        }
    });
    return result;
}

inline void AccumulateFunctionAnalysis(
    const auto &analysis, const analyzer::metric_accumulator::MetricsAccumulator &accumulator) {
    rs::for_each(analysis, [&](const auto &elem) { accumulator.AccumulateNextFunctionResults(elem.second); });
}

}  // namespace analyzer
