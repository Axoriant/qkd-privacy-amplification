#include "toeplitz_hash.hpp"

#ifdef NDEBUG
#undef NDEBUG // keep assertions enabled in Release tests
#endif
#include <cassert>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

static std::vector<std::uint64_t> xor_words(const std::vector<std::uint64_t>& a,
                                             const std::vector<std::uint64_t>& b) {
    assert(a.size() == b.size());
    std::vector<std::uint64_t> out(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) out[i] = a[i] ^ b[i];
    return out;
}
int main() {
    for (int n : {1, 7, 40, 64, 65, 128}) {
        for (int m : {1, 8, 33, 73}) {
            std::mt19937_64 key_rng(123456);
            qkd_toeplitz::ToeplitzHash h(m, n, key_rng);
            std::mt19937_64 x_rng(654321);
            std::vector<std::uint64_t> x((n + 63) / 64), y((n + 63) / 64);
            for (std::size_t k = 0; k < x.size(); ++k) { x[k] = x_rng(); y[k] = x_rng(); }
            auto hx = h.hash_packed(x);
            auto hy = h.hash_packed(y);
            auto hxy = h.hash_packed(xor_words(x, y));
            assert(hxy == xor_words(hx, hy));
            const auto unp = h.hash_bits(x);
            for (int i = 0; i < m; ++i)
                assert(unp[static_cast<std::size_t>(i)] == ((hx[static_cast<std::size_t>(i / 64)] >> (i % 64)) & 1u));
        }
    }
    std::cout << "Toeplitz self-tests PASS\n";
}
