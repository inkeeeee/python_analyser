#include "metric_accumulator_impl/average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {
namespace {

metric::MetricResult IntMetric(int value) { return {.metric_name = "m", .value = value}; }

TEST(AverageAccumulatorTest, SingleValueAverageEqualsThatValue) {
    AverageAccumulator acc;
    acc.Accumulate(IntMetric(10));
    acc.Finalize();
    EXPECT_DOUBLE_EQ(acc.Get(), 10.0);
}

TEST(AverageAccumulatorTest, MultipleValuesAverageIsComputedCorrectly) {
    AverageAccumulator acc;
    acc.Accumulate(IntMetric(1));
    acc.Accumulate(IntMetric(2));
    acc.Accumulate(IntMetric(5));
    acc.Finalize();
    EXPECT_DOUBLE_EQ(acc.Get(), 8.0 / 3.0);
}

TEST(AverageAccumulatorTest, ZeroElementsProduceZeroAverage) {
    AverageAccumulator acc;
    acc.Finalize();
    EXPECT_DOUBLE_EQ(acc.Get(), 0.0);
}

TEST(AverageAccumulatorTest, ResetClearsPreviousState) {
    AverageAccumulator acc;
    acc.Accumulate(IntMetric(7));
    acc.Finalize();
    acc.Reset();
    acc.Accumulate(IntMetric(3));
    acc.Accumulate(IntMetric(5));
    acc.Finalize();
    EXPECT_DOUBLE_EQ(acc.Get(), 4.0);
}

TEST(AverageAccumulatorTest, GetBeforeFinalizeThrows) {
    AverageAccumulator acc;
    acc.Accumulate(IntMetric(3));
    EXPECT_THROW(static_cast<void>(acc.Get()), std::runtime_error);
}

}  // namespace
}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
