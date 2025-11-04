#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

// здесь ваш код
TEST(SumAverageAccumulatorTest, DefaultValue) {
    SumAverageAccumulator a{};

    EXPECT_NO_THROW(a.Reset());
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_EQ(a.Get().sum, 0);
    EXPECT_DOUBLE_EQ(a.Get().average, 0.0);
}

TEST(SumAverageAccumulatorTest, OneParameter) {
    SumAverageAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 1}));
    EXPECT_NO_THROW(a.Finalize());

    EXPECT_EQ(a.Get().sum, 1);
    EXPECT_DOUBLE_EQ(a.Get().average, 1.0);
}

TEST(SumAverageAccumulatorTest, ManyParameters) {
    SumAverageAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 1}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 2}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 3}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 4}));
    EXPECT_NO_THROW(a.Finalize());

    EXPECT_EQ(a.Get().sum, 10);
    EXPECT_DOUBLE_EQ(a.Get().average, 2.5);
}

TEST(SumAverageAccumulatorTest, ManyMetrics) {
    SumAverageAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 1}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric2", .value = 2}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric3", .value = 3}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric4", .value = 4}));
    EXPECT_NO_THROW(a.Finalize());

    EXPECT_EQ(a.Get().sum, 10);
    EXPECT_DOUBLE_EQ(a.Get().average, 2.5);
}

TEST(SumAverageAccumulatorTest, NoFinalize) {
    SumAverageAccumulator a{};

    EXPECT_THROW(a.Get(), std::runtime_error);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
