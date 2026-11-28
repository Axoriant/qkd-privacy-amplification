#include "qkd/selected113.hpp"
#include <stdexcept>

int main() {
    using Op = qkd::Primitive;
    const auto plan = qkd::skip_small_113_schedule(5);
    const std::vector<Op> expected{Op::Lambda, Op::Theta, Op::Pi, Op::Theta,
                                   Op::Lambda, Op::Pi, Op::Theta};
    if (plan.operations != expected || plan.distance_exponents != std::vector<int>{2, 3, 4})
        return 1;
    for (int levels : {14, 18, 22}) {
        const auto large = qkd::skip_small_113_schedule(levels);
        if (large.operations.size() + 1 != static_cast<std::size_t>(levels + 3)) return 1;
    }
    for (qkd::CellularConfig invalid : {qkd::CellularConfig{160, .125, 113, 0},
                                        qkd::CellularConfig{1280, .125, 123, 0}}) {
        try { qkd::Selected113 rejected(invalid); return 1; }
        catch (const std::invalid_argument&) {}
    }
    qkd::Bits input(qkd::words(1280), 0x0123456789abcdefULL);
    return qkd::Selected113().process(input) ==
           qkd::Cellular({}).process_recipe(input, expected, {2, 3, 4}) ? 0 : 1;
}
