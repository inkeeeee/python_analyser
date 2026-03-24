#pragma once

#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "metric.hpp"

namespace analyzer::metric_accumulator {

struct IAccumulator {
    virtual void Accumulate(const metric::MetricResult &metric_result) = 0;
    virtual void Finalize() = 0;
    virtual void Reset() = 0;
    virtual ~IAccumulator() = default;

protected:
    bool is_finalized = false;
};

struct MetricsAccumulator {
    template <typename Accumulator>
    void RegisterAccumulator(const std::string &metric_name, std::unique_ptr<Accumulator> acc) {
        accumulators.emplace(metric_name, std::shared_ptr<IAccumulator>(std::move(acc)));
    }

    template <typename Accumulator>
    const Accumulator &GetFinalizedAccumulator(const std::string &metric_name) const {
        const auto it = accumulators.find(metric_name);
        if (it == accumulators.end()) {
            throw std::runtime_error("Accumulator is not registered for metric '" + metric_name + "'");
        }
        it->second->Finalize();
        return dynamic_cast<const Accumulator &>(*it->second);
    }

    void AccumulateNextFunctionResults(const std::vector<metric::MetricResult> &metric_results) const;
    void ResetAccumulators();

private:
    std::unordered_map<std::string, std::shared_ptr<IAccumulator>> accumulators;
};

}  // namespace analyzer::metric_accumulator
