#include "toeplitz_hash.hpp"
#include <stdexcept>

#if defined(_MSC_VER)
#include <intrin.h>
#endif

namespace qkd_toeplitz {
namespace {
int popcount_u64(std::uint64_t x) {
#if defined(_MSC_VER) && defined(_M_X64)
    return static_cast<int>(__popcnt64(x));
#elif defined(__GNUC__) || defined(__clang__)
    return __builtin_popcountll(x);
#else
    int result = 0;
    while (x) { x &= (x - 1); ++result; }
    return result;
#endif
}
}

ToeplitzHash::ToeplitzHash(int output_bits, int input_bits, std::mt19937_64& rng)
    : m_(output_bits), n_(input_bits), words_((input_bits + 63) / 64) {
    if (m_ <= 0 || n_ <= 0) throw std::invalid_argument("Размеры матрицы Тёплица должны быть положительными");

    rows_.assign(static_cast<std::size_t>(m_),
                 std::vector<std::uint64_t>(static_cast<std::size_t>(words_), 0));
    const int diag_len = m_ + n_ - 1;
    std::vector<std::uint8_t> t(static_cast<std::size_t>(diag_len));
    for (int i = 0; i < diag_len; ++i) t[static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(rng() & 1u);

    // Preserves the exact original convention A[i][j] = t[i - j + n - 1].
    for (int i = 0; i < m_; ++i) {
        for (int j = 0; j < n_; ++j) {
            const int idx = i - j + n_ - 1;
            if (t[static_cast<std::size_t>(idx)]) {
                rows_[static_cast<std::size_t>(i)][static_cast<std::size_t>(j / 64)] |=
                    (std::uint64_t(1) << (j % 64));
            }
        }
    }
}

std::vector<std::uint8_t> ToeplitzHash::hash_bits(const std::vector<std::uint64_t>& in_words) const {
    if (in_words.size() != static_cast<std::size_t>(words_)) {
        throw std::invalid_argument("Число входных слов не соответствует размеру кадра");
    }
    std::vector<std::uint8_t> out(static_cast<std::size_t>(m_));
    for (int i = 0; i < m_; ++i) {
        std::uint64_t parity = 0;
        for (int w = 0; w < words_; ++w) {
            parity ^= static_cast<std::uint64_t>(
                popcount_u64(rows_[static_cast<std::size_t>(i)][static_cast<std::size_t>(w)] &
                             in_words[static_cast<std::size_t>(w)]) & 1);
        }
        out[static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(parity & 1);
    }
    return out;
}

std::vector<std::uint64_t> ToeplitzHash::hash_packed(const std::vector<std::uint64_t>& in_words) const {
    const std::vector<std::uint8_t> bits = hash_bits(in_words);
    std::vector<std::uint64_t> packed(static_cast<std::size_t>((m_ + 63) / 64), 0);
    for (int i = 0; i < m_; ++i) {
        if (bits[static_cast<std::size_t>(i)]) {
            packed[static_cast<std::size_t>(i / 64)] |= std::uint64_t(1) << (i % 64);
        }
    }
    return packed;
}

} // namespace qkd_toeplitz
