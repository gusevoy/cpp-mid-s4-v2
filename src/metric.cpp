#include "metric.hpp"
#include "function.hpp"

#include <ranges>
#include <unistd.h>

namespace analyzer::metric {

namespace rv = std::ranges::views;

void MetricExtractor::RegisterMetric(std::unique_ptr<IMetric> metric) { metrics.push_back(std::move(metric)); }

/**
 * @brief Вычисляет все зарегистрированные метрики для заданной функции.
 *
 * Эта функция применяет каждый метрический объект из контейнера `metrics`
 * к переданной функции `func` и собирает результаты в вектор.
 */
MetricResults MetricExtractor::Get(const function::Function &func) const {
    // здесь ваш код
    return metrics | rv::transform([&func](auto &&metric) { return metric->Calculate(func); }) |
           std::ranges::to<std::vector>();
}

}  // namespace analyzer::metric
