#include "metric_accumulator_impl/average_accumulator.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

// здесь ваш код
TEST(AverageAccumulatorTest, DefaultValue) {
    AverageAccumulator a{};

    EXPECT_NO_THROW(a.Reset());
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_DOUBLE_EQ(a.Get(), 0.0);
}

TEST(AverageAccumulatorTest, OneParameter) {
    AverageAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 1}));
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_DOUBLE_EQ(a.Get(), 1.0);
}

TEST(AverageAccumulatorTest, ManyParameters) {
    AverageAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 1}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 2}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 3}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 4}));
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_DOUBLE_EQ(a.Get(), 2.5);
}

TEST(AverageAccumulatorTest, ManyMetrics) {
    AverageAccumulator a{};

    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric1", .value = 1}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric2", .value = 2}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric3", .value = 3}));
    EXPECT_NO_THROW(a.Accumulate({.metric_name = "metric4", .value = 4}));
    EXPECT_NO_THROW(a.Finalize());
    EXPECT_DOUBLE_EQ(a.Get(), 2.5);
}

TEST(AverageAccumulatorTest, NoFinalize) {
    AverageAccumulator a{};

    EXPECT_THROW(a.Get(), std::runtime_error);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
