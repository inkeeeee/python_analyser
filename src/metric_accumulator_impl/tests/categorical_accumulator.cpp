#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {
namespace {

metric::MetricResult StringMetric(std::string value) { return {.metric_name = "m", .value = std::move(value)}; }

TEST(CategoricalAccumulatorTest, SingleCategoryIsCounted) {
    CategoricalAccumulator acc;
    acc.Accumulate(StringMetric("Snake Case"));
    acc.Finalize();
    EXPECT_EQ(acc.Get().at("Snake Case"), 1);
}

TEST(CategoricalAccumulatorTest, MultipleOccurrencesAreSummed) {
    CategoricalAccumulator acc;
    acc.Accumulate(StringMetric("Snake Case"));
    acc.Accumulate(StringMetric("Snake Case"));
    acc.Finalize();
    EXPECT_EQ(acc.Get().at("Snake Case"), 2);
}

TEST(CategoricalAccumulatorTest, DifferentCategoriesAreTrackedIndependently) {
    CategoricalAccumulator acc;
    acc.Accumulate(StringMetric("Snake Case"));
    acc.Accumulate(StringMetric("Camel Case"));
    acc.Accumulate(StringMetric("Snake Case"));
    acc.Finalize();
    EXPECT_EQ(acc.Get().at("Snake Case"), 2);
    EXPECT_EQ(acc.Get().at("Camel Case"), 1);
}

TEST(CategoricalAccumulatorTest, ResetClearsPreviousState) {
    CategoricalAccumulator acc;
    acc.Accumulate(StringMetric("Snake Case"));
    acc.Finalize();
    acc.Reset();
    acc.Accumulate(StringMetric("Lower Case"));
    acc.Finalize();
    EXPECT_EQ(acc.Get().size(), 1U);
    EXPECT_EQ(acc.Get().at("Lower Case"), 1);
}

TEST(CategoricalAccumulatorTest, GetBeforeFinalizeThrows) {
    CategoricalAccumulator acc;
    acc.Accumulate(StringMetric("Snake Case"));
    EXPECT_THROW(static_cast<void>(acc.Get()), std::runtime_error);
}

}  // namespace
}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
