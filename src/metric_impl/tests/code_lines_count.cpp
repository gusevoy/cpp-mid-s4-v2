#include "metric_impl/code_lines_count.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

// здесь ваш код
using namespace std::string_literals;

class CodeLinesCountTest : public ::testing::TestWithParam<std::tuple<std::string, int>> {
    const std::string files_path = "src/metric_impl/tests/files/"s;

protected:
    CodeLinesCountMetric metric{};

    function::Function getFirstFunction(const std::string &filename) {
        file::File f{files_path + filename};
        function::FunctionExtractor extractor{};
        return extractor.Get(f).at(0);
    }
};

// clang-format off
INSTANTIATE_TEST_SUITE_P(, CodeLinesCountTest, ::testing::Values(
    std::make_tuple("comments.py"s, 3),
    std::make_tuple("exceptions.py"s, 7),
    std::make_tuple("if.py"s, 3),
    std::make_tuple("loops.py"s, 6),
    std::make_tuple("many_lines.py"s, 11),
    std::make_tuple("many_parameters.py"s, 1),
    std::make_tuple("match_case.py"s, 7),
    std::make_tuple("nested_if.py"s, 8),
    std::make_tuple("simple.py"s, 5),
    std::make_tuple("ternary.py"s, 1)));
// clang-format on

TEST_F(CodeLinesCountTest, Name) { EXPECT_EQ(metric.kName, "Code lines count"s); }

TEST_P(CodeLinesCountTest, Files) {
    auto expected = std::get<1>(GetParam());
    auto filename = std::get<0>(GetParam());
    auto f = getFirstFunction(filename);
    ASSERT_EQ(expected, std::get<int>(metric.Calculate(f).value));
}

}  // namespace analyzer::metric::metric_impl
