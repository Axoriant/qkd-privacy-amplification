#include "qkd/selected113.hpp"
#include <stdexcept>

namespace qkd {
ButterflySchedule skip_small_113_schedule(int levels) {
    // With a signed int frame length, N = 40 * 2^L fits through L = 25.
    if (levels < 3 || levels > 25)
        throw std::invalid_argument("Для SKIP_SMALL требуется размер кадра N = 40 × 2^L, где 3 ≤ L ≤ 25");
    ButterflySchedule plan;
    for (int exponent = 2; exponent < levels; ++exponent)
        plan.distance_exponents.push_back(exponent);

    const int total = levels - 2;
    for (int count : {(total + 1) / 2, total / 2}) {
        const int before_pi = count / 2;
        plan.operations.push_back(Primitive::Lambda);
        plan.operations.insert(plan.operations.end(), before_pi, Primitive::Theta);
        plan.operations.push_back(Primitive::Pi);
        plan.operations.insert(plan.operations.end(), count - before_pi, Primitive::Theta);
    }
    return plan;
}

Selected113::Selected113(CellularConfig config)
    : cellular_(config), schedule_(skip_small_113_schedule(cellular_.distance_levels())) {
    if (config.variant != 113)
        throw std::invalid_argument("Для конфигурации selected113 выберите вариант 113");
}

Bits Selected113::process(const Bits& input) const {
    return cellular_.process_recipe(input, schedule_.operations, schedule_.distance_exponents);
}
}
