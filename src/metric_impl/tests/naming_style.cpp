#include "metric_impl/naming_style.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

// здесь ваш код
using namespace std::string_literals;

class NamingStyleTest : public ::testing::TestWithParam<std::tuple<std::string, std::string>> {

protected:
    NamingStyleMetric metric{};
};

// clang-format off
INSTANTIATE_TEST_SUITE_P(, NamingStyleTest, ::testing::Values(
    std::make_tuple("go-go-rangers"s, "Unknown"s),
    std::make_tuple("GoGoRangers"s, "Pascal Case"s),
    std::make_tuple("goGoRangers"s, "Camel Case"s),
    std::make_tuple("go_go_rangers"s, "Snake Case"s),
    std::make_tuple("gogorangers"s, "Lower Case"s)
));
// clang-format on

TEST_F(NamingStyleTest, Name) { EXPECT_EQ(metric.kName, "Naming style"s); }

TEST_P(NamingStyleTest, FunctionNames) {
    auto expected = std::get<1>(GetParam());
    auto function_name = std::get<0>(GetParam());
    auto f = function::Function{};
    f.name = function_name;
    ASSERT_EQ(expected, std::get<std::string>(metric.Calculate(f).value));
}

}  // namespace analyzer::metric::metric_impl
