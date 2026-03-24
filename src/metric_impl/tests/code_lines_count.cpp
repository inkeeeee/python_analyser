#include "metric_impl/code_lines_count.hpp"

#include <gtest/gtest.h>

#include <string>

#include "test_utils.hpp"

namespace analyzer::metric::metric_impl {
namespace {

struct CodeLinesCase {
    std::string file;
    int expected;
};

class CodeLinesCountMetricTest : public ::testing::TestWithParam<CodeLinesCase> {};

TEST_P(CodeLinesCountMetricTest, CountsOnlyNonEmptyNonCommentLines) {
    const auto param = GetParam();
    const auto function = test::FunctionByFile(param.file);
    CodeLinesCountMetric metric;

    EXPECT_EQ(std::get<int>(metric.Calculate(function).value), param.expected);
}

INSTANTIATE_TEST_SUITE_P(
    PerFixture, CodeLinesCountMetricTest,
    ::testing::Values(CodeLinesCase{"comments.py", 3}, CodeLinesCase{"exceptions.py", 7},
                      CodeLinesCase{"if.py", 3}, CodeLinesCase{"loops.py", 6},
                      CodeLinesCase{"many_lines.py", 10}, CodeLinesCase{"many_parameters.py", 1},
                      CodeLinesCase{"match_case.py", 7}, CodeLinesCase{"nested_if.py", 8},
                      CodeLinesCase{"simple.py", 5}, CodeLinesCase{"ternary.py", 1}));

}  // namespace
}  // namespace analyzer::metric::metric_impl
