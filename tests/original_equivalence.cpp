// Compiles the provided full original source under a renamed main and checks
// the extracted module against it for identical RNG seed and bit packing.
#define main original_toeplitz_program_main
#include "../legacy/original_toeplitz.cpp"
#undef main
#include "toeplitz_hash.hpp"

#ifdef NDEBUG
#undef NDEBUG // keep assertions enabled in Release tests
#endif
#include <cassert>
#include <iostream>

int main() {
    for (int n : {1, 8, 40, 63, 64, 65, 128}) {
        for (int m : {1, 7, 64, 70}) {
            std::mt19937_64 source_rng(0x1122334455667788ULL);
            std::mt19937_64 extracted_rng(0x1122334455667788ULL);
            ToeplitzHash original(m, n, source_rng);
            qkd_toeplitz::ToeplitzHash extracted(m, n, extracted_rng);
            assert(source_rng() == extracted_rng()); // exactly same key seed consumption
            std::mt19937_64 input_rng(123456);
            for (int repetition = 0; repetition < 7; ++repetition) {
                auto x = randomBitVector(n, (n + 63) / 64, input_rng);
                assert(original.hash(x) == extracted.hash_bits(x));
            }
        }
    }
    std::cout << "Toeplitz original equivalence PASS\n";
}
