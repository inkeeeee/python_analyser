#include "metric_impl/naming_style.hpp"

#include <gtest/gtest.h>

#include <string>

#include "test_utils.hpp"

namespace analyzer::metric::metric_impl {
namespace {

struct NamingCase {
    std::string file;
    std::string expected;
};

class NamingStyleMetricTest : public ::testing::TestWithParam<NamingCase> {};

TEST_P(NamingStyleMetricTest, DetectsFunctionNamingStyle) {
    const auto param = GetParam();
    const auto function = test::FunctionByFile(param.file);
    NamingStyleMetric metric;

    EXPECT_EQ(std::get<std::string>(metric.Calculate(function).value), param.expected);
}

INSTANTIATE_TEST_SUITE_P(
    PerFixture, NamingStyleMetricTest,
    ::testing::Values(NamingCase{"comments.py", "Unknown"}, NamingCase{"exceptions.py", "Unknown"},
                      NamingCase{"if.py", "Camel Case"}, NamingCase{"loops.py", "Pascal Case"},
                      NamingCase{"many_lines.py", "Lower Case"}, NamingCase{"many_parameters.py", "Snake Case"},
                      NamingCase{"match_case.py", "Unknown"}, NamingCase{"nested_if.py", "Pascal Case"},
                      NamingCase{"simple.py", "Snake Case"}, NamingCase{"ternary.py", "Unknown"}));

}  // namespace
}  // namespace analyzer::metric::metric_impl
