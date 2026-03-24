#include "metric.hpp"

#include <ranges>

namespace analyzer::metric {

void MetricExtractor::RegisterMetric(std::unique_ptr<IMetric> metric) { metrics.push_back(std::move(metric)); }

MetricResults MetricExtractor::Get(const function::Function &func) const {
    return metrics | std::views::transform([&](const auto &metric) { return metric->Calculate(func); }) |
           std::ranges::to<MetricResults>();
}

}  // namespace analyzer::metric
