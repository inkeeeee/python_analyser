#include "metric_impl/naming_style.hpp"

#include <algorithm>
#include <cctype>

namespace analyzer::metric::metric_impl {

std::string NamingStyleMetric::Name() const { return kName; }

MetricResult::ValueType NamingStyleMetric::CalculateImpl(const function::Function &f) const {
    const auto &name = f.name;
    const auto is_lower = [](unsigned char c) { return std::islower(c) != 0; };
    const auto is_upper = [](unsigned char c) { return std::isupper(c) != 0; };
    const auto is_digit = [](unsigned char c) { return std::isdigit(c) != 0; };

    if (name.empty() || std::ranges::any_of(name, [](char c) { return c == '-'; })) {
        return std::string{"Unknown"};
    }

    const bool has_underscore = name.find('_') != std::string::npos;
    const bool has_uppercase = std::ranges::any_of(name, [&](unsigned char c) { return is_upper(c); });

    if (has_underscore) {
        const bool snake = std::ranges::all_of(name, [&](unsigned char c) {
            return is_lower(c) || is_digit(c) || c == '_';
        });
        return snake ? std::string{"Snake Case"} : std::string{"Unknown"};
    }

    if (has_uppercase) {
        return is_upper(static_cast<unsigned char>(name.front())) ? std::string{"Pascal Case"}
                                                                  : std::string{"Camel Case"};
    }

    const bool lower = std::ranges::all_of(name, [&](unsigned char c) { return is_lower(c) || is_digit(c); });
    return lower ? std::string{"Lower Case"} : std::string{"Unknown"};
}

}  // namespace analyzer::metric::metric_impl
