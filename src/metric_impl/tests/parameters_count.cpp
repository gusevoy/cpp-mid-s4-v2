#include "metric_impl/parameters_count.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

// здесь ваш код
using namespace std::string_literals;

class ParametersCountTest : public ::testing::TestWithParam<std::tuple<std::string, int>> {
    const std::string files_path = "src/metric_impl/tests/files/"s;

protected:
    CountParametersMetric metric{};

    function::Function getFirstFunction(const std::string &filename) {
        file::File f{files_path + filename};
        function::FunctionExtractor extractor{};
        return extractor.Get(f).at(0);
    }
};

// clang-format off
INSTANTIATE_TEST_SUITE_P(, ParametersCountTest, ::testing::Values(
    std::make_tuple("comments.py"s, 3),
    std::make_tuple("exceptions.py"s, 0),
    std::make_tuple("if.py"s, 1),
    std::make_tuple("loops.py"s, 1),
    std::make_tuple("many_lines.py"s, 0),
    std::make_tuple("many_parameters.py"s, 5),
    std::make_tuple("match_case.py"s, 1),
    std::make_tuple("nested_if.py"s, 2),
    std::make_tuple("simple.py"s, 0),
    std::make_tuple("ternary.py"s, 1)
));
// clang-format on

TEST_F(ParametersCountTest, Name) { EXPECT_EQ(metric.kName, "Parameters count"s); }

TEST_P(ParametersCountTest, Files) {
    auto expected = std::get<1>(GetParam());
    auto filename = std::get<0>(GetParam());
    auto f = getFirstFunction(filename);
    ASSERT_EQ(expected, std::get<int>(metric.Calculate(f).value));
}

}  // namespace analyzer::metric::metric_impl
