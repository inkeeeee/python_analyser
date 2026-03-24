#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {
namespace {

metric::MetricResult IntMetric(int value) { return {.metric_name = "m", .value = value}; }

TEST(SumAverageAccumulatorTest, SingleValueProducesMatchingSumAndAverage) {
    SumAverageAccumulator acc;
    acc.Accumulate(IntMetric(10));
    acc.Finalize();
    EXPECT_EQ(acc.Get(), (SumAverageAccumulator::SumAverage{10, 10.0}));
}

TEST(SumAverageAccumulatorTest, MultipleValuesProduceCorrectSumAndAverage) {
    SumAverageAccumulator acc;
    acc.Accumulate(IntMetric(1));
    acc.Accumulate(IntMetric(2));
    acc.Accumulate(IntMetric(5));
    acc.Finalize();
    EXPECT_EQ(acc.Get(), (SumAverageAccumulator::SumAverage{8, 8.0 / 3.0}));
}

TEST(SumAverageAccumulatorTest, EmptyAccumulatorProducesZeros) {
    SumAverageAccumulator acc;
    acc.Finalize();
    EXPECT_EQ(acc.Get(), (SumAverageAccumulator::SumAverage{0, 0.0}));
}

TEST(SumAverageAccumulatorTest, ResetClearsPreviousState) {
    SumAverageAccumulator acc;
    acc.Accumulate(IntMetric(7));
    acc.Finalize();
    acc.Reset();
    acc.Accumulate(IntMetric(3));
    acc.Accumulate(IntMetric(5));
    acc.Finalize();
    EXPECT_EQ(acc.Get(), (SumAverageAccumulator::SumAverage{8, 4.0}));
}

TEST(SumAverageAccumulatorTest, GetBeforeFinalizeThrows) {
    SumAverageAccumulator acc;
    acc.Accumulate(IntMetric(3));
    EXPECT_THROW(static_cast<void>(acc.Get()), std::runtime_error);
}

}  // namespace
}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
