#include "metric_impl/cyclomatic_complexity.hpp"

#include <gtest/gtest.h>

#include <string>

#include "test_utils.hpp"

namespace analyzer::metric::metric_impl {
namespace {

struct ComplexityCase {
    std::string file;
    int expected;
};

class CyclomaticComplexityMetricTest : public ::testing::TestWithParam<ComplexityCase> {};

TEST_P(CyclomaticComplexityMetricTest, CountsBranchingNodes) {
    const auto param = GetParam();
    const auto function = test::FunctionByFile(param.file);
    CyclomaticComplexityMetric metric;

    EXPECT_EQ(std::get<int>(metric.Calculate(function).value), param.expected);
}

INSTANTIATE_TEST_SUITE_P(
    PerFixture, CyclomaticComplexityMetricTest,
    ::testing::Values(ComplexityCase{"comments.py", 1}, ComplexityCase{"exceptions.py", 5},
                      ComplexityCase{"if.py", 2}, ComplexityCase{"loops.py", 4},
                      ComplexityCase{"many_lines.py", 2}, ComplexityCase{"many_parameters.py", 2},
                      ComplexityCase{"match_case.py", 4}, ComplexityCase{"nested_if.py", 6},
                      ComplexityCase{"simple.py", 2}, ComplexityCase{"ternary.py", 3}));

}  // namespace
}  // namespace analyzer::metric::metric_impl
