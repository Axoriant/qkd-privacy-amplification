#define main study_entry_point
#include "../experiments/ca_study.cpp"
#undef main
#include "qkd/selected113.hpp"

bool compare_frame(int n, double rate, std::uint64_t seed, int trials) {
    qkd::Selected113 modular({n, rate, 113, seed});
    auto reference = targetMake(n, rate, 1, seed, CONFIRM_CHOSEN, false);
    std::mt19937_64 rng(n);
    qkd::Bits input(qkd::words(n)), expected(qkd::words(reference->outBits()));
    for (int trial = 0; trial < trials; ++trial) {
        for (auto& word : input) word = rng();
        qkd::tailmask(input, n);
        reference->process(input.data(), expected.data());
        if (modular.output_bits() != reference->outBits() || modular.process(input) != expected) {
            std::cerr << "Mismatch at N=" << n << " rate=" << rate << " seed=" << seed
                      << " trial=" << trial << '\n';
            return false;
        }
    }
    return true;
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--large") {
        for (int n : {655360, 10485760, 167772160})
            if (!compare_frame(n, .125, 17, 1)) return 1;
    } else {
        for (int n : {320, 640, 1280, 2560, 40960})
            for (double rate : {.125, .425})
                for (std::uint64_t seed : {0ULL, 0x13198A2E03707344ULL})
                    if (!compare_frame(n, rate, seed, 4)) return 1;
    }
    std::cout << "Selected 113 matches the study bit for bit\n";
}
