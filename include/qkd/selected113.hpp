#pragma once
#include "qkd/cellular.hpp"

namespace qkd {
struct ButterflySchedule {
    std::vector<Primitive> operations;
    std::vector<int> distance_exponents;
};

// L = log2(N / 40). The first round takes the extra stage when L is odd.
ButterflySchedule skip_small_113_schedule(int levels);

class Selected113 final : public Processor {
public:
    explicit Selected113(CellularConfig config = {});
    int input_bits() const override { return cellular_.input_bits(); }
    int output_bits() const override { return cellular_.output_bits(); }
    std::string name() const override { return "CA-113-T2-SKIP_SMALL-SPLIT"; }
    Bits process(const Bits& input) const override;
private:
    Cellular cellular_;
    ButterflySchedule schedule_;
};
}
