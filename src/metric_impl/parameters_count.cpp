#include "metric_impl/parameters_count.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace analyzer::metric::metric_impl {
std::string CountParametersMetric::Name() const { return kName; }

MetricResult::ValueType CountParametersMetric::CalculateImpl(const function::Function &f) const {
    auto &function_ast = f.ast;

    // 1. Находим начало блока параметров
    const std::string parameters_marker = "(parameters";
    size_t params_start = function_ast.find(parameters_marker);
    if (params_start == std::string::npos) {
        return 0;
    }

    int parameters_count = 0;
    const std::string id_marker = "(identifier";

    // 2. Находим конец блока параметров
    size_t balance = 1;
    size_t params_end = params_start + parameters_marker.length();
    while (params_end < function_ast.size() && balance > 0) {
        if (function_ast[params_end] == '(') {
            balance++;
            // считаем идентификаторы на первом уровне блока "(parameters"
            if (balance == 2 && params_end + id_marker.length() <= function_ast.length() &&
                function_ast.compare(params_end, id_marker.length(), id_marker)) {
                ++parameters_count;
            }
        } else if (function_ast[params_end] == ')') {
            balance--;
        }
        params_end++;
    }

    return parameters_count;
}

}  // namespace analyzer::metric::metric_impl
