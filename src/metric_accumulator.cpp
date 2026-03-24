#include "metric_accumulator.hpp"

#include <ranges>

namespace analyzer::metric_accumulator {

void MetricsAccumulator::AccumulateNextFunctionResults(
    const std::vector<metric::MetricResult> &metric_results) const {
    std::ranges::for_each(metric_results, [&](const auto &metric_result) {
        const auto it = accumulators.find(metric_result.metric_name);
        if (it == accumulators.end()) {
            throw std::runtime_error("Accumulator is not registered for metric '" + metric_result.metric_name + "'");
        }
        it->second->Accumulate(metric_result);
    });
}

void MetricsAccumulator::ResetAccumulators() {
    std::ranges::for_each(accumulators, [](auto &entry) { entry.second->Reset(); });
}

}  // namespace analyzer::metric_accumulator
