

#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

// здесь ваш код
TEST(CategoricalAccumulatorTest, DefaultValue) {
    CategoricalAccumulator a{};

    EXPECT_NO_THROW(a.Reset());
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_DOUBLE_EQ(a.Get().size(), 0);
}

TEST(CategoricalAccumulatorTest, OneParameter) {
    CategoricalAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = "res1"}));
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_EQ(a.Get().at("res1"), 1);
}

TEST(CategoricalAccumulatorTest, ManyParameters) {
    CategoricalAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = "res1"}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = "res2"}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = "res3"}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = "res3"}));
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_EQ(a.Get().at("res3"), 2);
}

TEST(CategoricalAccumulatorTest, ManyMetrics) {
    CategoricalAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = "res1"}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric2", .value = "res2"}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric3", .value = "res3"}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric4", .value = "res3"}));
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_EQ(a.Get().at("res3"), 2);
}

TEST(CategoricalAccumulatorTest, NoFinalize) {
    CategoricalAccumulator a{};

    EXPECT_THROW(a.Get(), std::runtime_error);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
