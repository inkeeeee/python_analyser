#include "metric_impl/parameters_count.hpp"

#include <gtest/gtest.h>

#include <string>

#include "test_utils.hpp"

namespace analyzer::metric::metric_impl {
namespace {

struct ParametersCase {
    std::string file;
    int expected;
};

class ParametersCountMetricTest : public ::testing::TestWithParam<ParametersCase> {};

TEST_P(ParametersCountMetricTest, CountsAllIdentifiersInsideParametersBlock) {
    const auto param = GetParam();
    const auto function = test::FunctionByFile(param.file);
    CountParametersMetric metric;

    EXPECT_EQ(std::get<int>(metric.Calculate(function).value), param.expected);
}

INSTANTIATE_TEST_SUITE_P(
    PerFixture, ParametersCountMetricTest,
    ::testing::Values(ParametersCase{"comments.py", 3}, ParametersCase{"exceptions.py", 0},
                      ParametersCase{"if.py", 1}, ParametersCase{"loops.py", 1},
                      ParametersCase{"many_lines.py", 0}, ParametersCase{"many_parameters.py", 5},
                      ParametersCase{"match_case.py", 1}, ParametersCase{"nested_if.py", 2},
                      ParametersCase{"simple.py", 0}, ParametersCase{"ternary.py", 1}));

}  // namespace
}  // namespace analyzer::metric::metric_impl
