#pragma once

#include <cstdint>
#include <random>
#include <vector>

namespace qkd_toeplitz {

// Direct-matrix Toeplitz implementation extracted from the user's source.
// Bit i of a packed vector is stored in word i/64 at position i%64.
// This is a reference implementation, not suitable for very large frames.
class ToeplitzHash {
public:
    ToeplitzHash(int output_bits, int input_bits, std::mt19937_64& rng);
    int input_bits() const noexcept { return n_; }
    int output_bits() const noexcept { return m_; }
    int seed_bits() const noexcept { return n_ + m_ - 1; }

    // Each result element is 0 or 1. Input size must be ceil(input_bits/64).
    std::vector<std::uint8_t> hash_bits(const std::vector<std::uint64_t>& in_words) const;
    // Bit-packed output (ceil(output_bits/64) words).
    std::vector<std::uint64_t> hash_packed(const std::vector<std::uint64_t>& in_words) const;

private:
    int m_, n_, words_;
    std::vector<std::vector<std::uint64_t>> rows_;
};

} // namespace qkd_toeplitz
