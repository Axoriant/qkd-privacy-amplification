// ============================================================================
// compare_mod1_vs_variants.cpp   (version 10: optimized butterfly + A/B test)
//
// One file, C++14, no dependencies. Visual Studio 2022: paste into an empty
// console project, select Release | x64, run with Ctrl+F5.
// Timings in a Debug build are meaningless (a warning is printed).
//
// Changes in version 7:
//   * known solution: the key is copied word by word (v6 copied it bit by bit, which
//     slowed the known solution down by up to ~25 % at large r and unfairly favoured the variants)
//   * RUN_SWEEP27 and RUN_T_STUDY are false by default: the selection (L1P1M3, L1P2M3, T = 1)
//     is already known; set both to true for the full run
//
// Changes in version 6 (known solution, as discussed with the supervisor):
//   * every block passes the automaton rounds before it reaches the output:
//     H_{k+1} is taken from G_{k+1} = Lambda_0^tau(G~_k), not from G~_k
//   * the key is the LAST M bits of H_1 || ... || H_m
//   * the cost is unchanged (m * tau rounds)
//   * a frame shorter than the block (N = 1280): block K x C = (N/C) x C, no zero padding
//
// Changes in version 5:
//   * selection: every variant acceptable at T = 3 gets its minimal T, the two
//     fastest at their own minimal T are selected (v4 ranked at a common T = 3)
//   * scaling table always contains L1P3M2_T3 and L1P2M3_T1 as references
//   * permutations of Theta_2 no longer use std::shuffle -> identical on MSVC and GCC
//
// Changes in version 4:
//   * known solution [18]: the through shift rot1 is applied before EVERY
//     round of the automaton (was: once per block); blocks are consecutive
//     chunks of K*C bits, X = (S_1 || ... || S_m)
//   * BIC is computed on the change vectors D = h(x) xor h(x xor e_nu)
//     (p = measured share of ones in D)
//   * new Theta_2 candidate: sparse pseudo-random row mixing
//   * public numbering of the article: L3 = Rule 171 + chi, M2 = sparse
//     mixing, M3 = butterfly; variant "abc" = (Lambda_a, Pi_b, Theta_c)
//   * the known solution without the shift is measured as an extra column
//   * check of the original configuration 256x10 (identical keys after two
//     flips in one row, with and without the shift)
//   * scaling experiment on long frames N = 40 * 2^k up to ~10^7 bits
//
// Program flow:
//   0) self-tests and the original-configuration check
//   1) Table 1: 27 variants at T = 3, means over 16 pairs (N, r), sorted by
//      speed; every acceptable variant gets its minimal T
//   2) minimal T (1..3) for each acceptable variant; the two fastest at their
//      minimal T are selected
//   3) Tables 2, 3: known solution (with / without shift) vs the selected variants
//   4) scaling table (scaling.csv)
//   5) NIST input files nist_<method>.bin (MSB-first bytes, NIST STS binary;
//      N = 163840, r = 0.1, 1000 random frames -> 16 384 000 bits per file)
//
// Output: table1.csv, sweep27_432.csv, compare_16.csv, table2.csv, table3.csv,
//         scaling.csv, nist_*.bin
// ============================================================================

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _MSC_VER
#include <intrin.h>
#endif

using std::size_t;
using std::uint64_t;

// ----------------------------------------------------------------------------
// Configuration
// ----------------------------------------------------------------------------
namespace cfg {
    const int    C = 40;               // columns (both methods)
    const int    KB = 64;              // prototype block rows: 64 x 40 = 2560 bits
    const int    T_ITER = 3;           // iterations of the proposed variants
#ifndef BFLY_EXTRA
#define BFLY_EXTRA 1
#endif
    const int    BFLY_K_EXTRA = BFLY_EXTRA; // butterfly stages per iteration = ceil(lg/T) + this
    const int    NS[4] = { 1280, 2560, 5120, 10240 };
    const double RS[4] = { 0.125, 0.200, 0.300, 0.425 };
    const int    N_SAC = 5000;         // single-bit flips per (method, pair)
    const int    N_SAC_LAST = 2000;    // flips inside the prototype's last block
    const int    N_BIC = 3000;         // frames for BIC
    const int    N_BUC = 3000;         // frames for BUC
    const int    BIC_SHIFTS = 64;
    const int    TIME_REPS = 15;       // timing batches per method (median used)
    const double TIME_BATCH_SEC = 0.02;// target duration of one batch
    const bool   RUN_SWEEP27 = false;  // Table 1: 27 variants of the new grid (true = full run, ~3x longer)
    // new grid: Lambda in {1,2,4}, Pi in {1,2,3}, Theta in {1,2,4}, Gamma = 1
    const int    GRID_L[3] = { 1, 2, 4 };
    const int    GRID_P[3] = { 1, 2, 3 };
    const int    GRID_M[3] = { 1, 5, 4 };   // internal codes: M1, M2 (sparse mixing), M3 (butterfly)
    const int    GRID_GAMMA = 1;
    const bool   RUN_T_STUDY = false;  // minimal T for every acceptable variant (true = full run)
    const int    T_STUDY_MAX = 3;
    const bool   RUN_COMPARE = true;
    const bool   RUN_BLOCK_COMPARISON_ONLY = true; // New experiment only; switch off to run legacy tables too
    const int    BLOCK_SMALL_ROWS = 8;   // 8 x 40 = 320 bits; experimental small block (NOT a claimed Tian parameter)
    const int    BLOCK_LARGE_ROWS = 32;  // 32 x 40 = 1280 bits
    const bool   RUN_SCALING = true;   // Table: long frames N = 40 * 2^k
    const int    SCALE_K[5] = { 10, 12, 14, 16, 18 };   // N = 40 960 ... 10 485 760 bits
    const double SCALE_R = 0.125;
    const int    SC_POSITIONAL_SAC = 500; // independent trials at each fixed relative bit position
    const int    SC_SAC = 200, SC_SAC_LAST = 100, SC_BIC = 50, SC_BUC = 30, SC_TIME_REPS = 7;   // Tables 2, 3: prototype vs variants
    // reduced sample sizes for the 27-variant sweep (432 configurations)
    const int    SW_SAC = 2000;
    const int    SW_BIC = 1000;
    const int    SW_BUC = 1000;
    const int    SW_TIME_REPS = 9;
    // SAC_stream (protocol of baseline_mod1_metrics.cpp)
    const int    STREAM_FRAMES = 300;
    const int    STREAM_TRIALS = 100;
    const int    STREAM_OFFSET_RANGE = 2560;   // offset drawn from [0, min(N, 2560))
    const bool   WRITE_NIST_FILES = true;
    const int    NIST_N = 163840;      // R = 4096 rows (power of two, required by M4)
    const double NIST_R = 0.1;
    const int    NIST_RUNS = 1000;
    const uint64_t SEED_INPUT = 0xA5A5A5A512345678ULL;
    const uint64_t SEED_PROTO = 0x243F6A8885A308D3ULL;
    const uint64_t SEED_VAR = 0x13198A2E03707344ULL;
}

// ----------------------------------------------------------------------------
// Bit utilities
// ----------------------------------------------------------------------------
static inline int popc(uint64_t x)
{
#if defined(_MSC_VER) && defined(_M_X64)
    return static_cast<int>(__popcnt64(x));
#elif defined(__GNUC__) || defined(__clang__)
    return __builtin_popcountll(x);
#else
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    return static_cast<int>((x * 0x0101010101010101ULL) >> 56);
#endif
}

static inline uint64_t maskN(int n)
{
    if (n <= 0) return 0ULL;
    if (n >= 64) return ~0ULL;
    return (1ULL << n) - 1ULL;
}

// rotation inside C bits toward higher bit index (bit j -> bit j+s)
static inline uint64_t rotlC(uint64_t x, int s, int C)
{
    s %= C;
    if (s < 0) s += C;
    if (s == 0) return x & maskN(C);
    return ((x << s) | (x >> (C - s))) & maskN(C);
}
// rotation inside C bits toward lower bit index (bit j -> bit j-s)
static inline uint64_t rotrC(uint64_t x, int s, int C)
{
    s %= C;
    if (s < 0) s += C;
    return rotlC(x, (C - s) % C, C);
}

// Fast rotations for 0 <= s < C, x already masked to C bits (no modulo).
// Used by BOTH methods in the hot loops.
static inline uint64_t rl(uint64_t x, int s, int C, uint64_t mk)
{
    return s ? (((x << s) | (x >> (C - s))) & mk) : x;
}
static inline uint64_t rr(uint64_t x, int s, int C, uint64_t mk)
{
    return s ? (((x >> s) | (x << (C - s))) & mk) : x;
}

static inline int words(size_t nbits) { return static_cast<int>((nbits + 63) / 64); }

// bits [pos, pos+count) of a packed vector of nbits bits; zero beyond nbits
static inline uint64_t getBits(const uint64_t* v, size_t nbits, size_t pos, int count)
{
    if (count <= 0 || pos >= nbits) return 0ULL;
    const size_t nw = (nbits + 63) / 64;
    const size_t wi = pos >> 6;
    const int off = static_cast<int>(pos & 63);
    uint64_t r = v[wi] >> off;
    if (off != 0 && wi + 1 < nw) r |= v[wi + 1] << (64 - off);
    r &= maskN(count);
    if (pos + static_cast<size_t>(count) > nbits) r &= maskN(static_cast<int>(nbits - pos));
    return r;
}

// OR val (count bits) into position pos; the vector must be large enough
static inline void orBits(uint64_t* v, size_t pos, int count, uint64_t val)
{
    if (count <= 0) return;
    val &= maskN(count);
    const size_t wi = pos >> 6;
    const int off = static_cast<int>(pos & 63);
    v[wi] |= val << off;
    if (off != 0 && off + count > 64) v[wi + 1] |= val >> (64 - off);
}

static inline bool getBit(const uint64_t* v, size_t i) { return ((v[i >> 6] >> (i & 63)) & 1ULL) != 0; }
static inline void flipBit(uint64_t* v, size_t i) { v[i >> 6] ^= 1ULL << (i & 63); }

static void randomFill(std::vector<uint64_t>& v, size_t nbits, std::mt19937_64& rng)
{
    for (auto& w : v) w = rng();
    if (nbits % 64) v[nbits / 64] &= maskN(static_cast<int>(nbits % 64));
    for (size_t i = nbits / 64 + (nbits % 64 ? 1 : 0); i < v.size(); ++i) v[i] = 0;
}

static int hamming(const uint64_t* a, const uint64_t* b, int nw)
{
    int d = 0;
    for (int i = 0; i < nw; ++i) d += popc(a[i] ^ b[i]);
    return d;
}

// Multi-word bitset of nbits bits: dst = cyclic rotation "down" by s,
// i.e. dst bit i = src bit (i - s) mod nbits. scratch has W words.
static void rotDownBits(const uint64_t* src, uint64_t* dst, uint64_t* scratch, int nbits, int s)
{
    const int W = words(nbits);
    s %= nbits;
    if (s < 0) s += nbits;
    if (s == 0) { std::memcpy(dst, src, sizeof(uint64_t) * W); return; }
    // dst = src << s
    {
        const int ws = s / 64, bs = s % 64;
        for (int i = W - 1; i >= 0; --i) {
            uint64_t v = 0;
            const int j = i - ws;
            if (j >= 0) {
                v = src[j] << bs;
                if (bs && j - 1 >= 0) v |= src[j - 1] >> (64 - bs);
            }
            dst[i] = v;
        }
    }
    // scratch = src >> (nbits - s)
    {
        const int sh = nbits - s;
        const int ws = sh / 64, bs = sh % 64;
        for (int i = 0; i < W; ++i) {
            uint64_t v = 0;
            const int j = i + ws;
            if (j < W) {
                v = src[j] >> bs;
                if (bs && j + 1 < W) v |= src[j + 1] << (64 - bs);
            }
            scratch[i] = v;
        }
    }
    for (int i = 0; i < W; ++i) dst[i] |= scratch[i];
    if (nbits % 64) dst[W - 1] &= maskN(nbits % 64);
}

// 64x64 bit transpose, LSB convention: after the call a[i] bit j = old a[j] bit i
static void transpose64(uint64_t a[64])
{
    uint64_t m = 0x00000000FFFFFFFFULL;
    for (int j = 32; j != 0; j >>= 1, m ^= (m << j)) {
        for (int k = 0; k < 64; k = ((k | j) + 1) & ~j) {
            const uint64_t t = ((a[k] >> j) ^ a[k | j]) & m;
            a[k] ^= t << j;
            a[k | j] ^= t;
        }
    }
}

static int ceilLog2(size_t x)
{
    if (x <= 1) return 0;
    int t = 0;
    size_t v = x - 1;
    while (v) { v >>= 1; ++t; }
    return t;
}

// ----------------------------------------------------------------------------
// Compression maps (port of make_compression_map from ca_2d_new_experiments)
// ----------------------------------------------------------------------------
static std::vector<std::vector<int>> compressionMap(int C, int Cout, int variant)
{
    if (Cout <= 0 || Cout > C) throw std::runtime_error("invalid Cout");
    std::vector<std::vector<int>> g(Cout);
    if (variant == 1) {
        const int base = C / Cout, extra = C % Cout;
        int pos = 0;
        for (int o = 0; o < Cout; ++o) {
            const int cnt = base + (o < extra ? 1 : 0);
            for (int j = 0; j < cnt; ++j) g[o].push_back(pos++);
        }
    }
    else if (variant == 2) {
        if (C >= 3 && Cout < 2) throw std::runtime_error("Cout must be >= 2 for shared mask");
        const int shared = (std::min)(2, C);
        for (int o = 0; o < Cout; ++o)
            for (int c = 0; c < shared; ++c) g[o].push_back(c);
        const int rem = C - shared, base = rem / Cout, extra = rem % Cout;
        int pos = shared;
        for (int o = 0; o < Cout; ++o) {
            const int cnt = base + (o < extra ? 1 : 0);
            for (int j = 0; j < cnt; ++j) g[o].push_back(pos++);
        }
    }
    else {
        const int s = (C + Cout - 1) / Cout;
        for (int o = 0; o < Cout; ++o) {
            const int start = static_cast<int>((static_cast<long long>(o) * C) / Cout);
            for (int j = 0; j < s; ++j) g[o].push_back((start + j) % C);
        }
    }
    return g;
}

static std::vector<uint64_t> groupMasks(const std::vector<std::vector<int>>& g)
{
    std::vector<uint64_t> m(g.size(), 0ULL);
    for (size_t o = 0; o < g.size(); ++o)
        for (int c : g[o]) m[o] ^= (1ULL << c);   // XOR: a column listed twice cancels, as in bit XOR
    return m;
}

// ----------------------------------------------------------------------------
// Common interface
// ----------------------------------------------------------------------------
struct Hasher {
    std::string name;
    virtual ~Hasher() {}
    virtual int inBits() const = 0;
    virtual int outBits() const = 0;
    // x: inBits packed bits; y: outWords() words, fully overwritten
    virtual void process(const uint64_t* x, uint64_t* y) = 0;
    virtual size_t workingBytes() const = 0; // estimated owned buffers, capacity-based
    int inWords() const { return words(static_cast<size_t>(inBits())); }
    int outWords() const { return words(static_cast<size_t>(outBits())); }
};

// Public numbering used in the article: L3 = Rule 171 + chi (internal 4),
// M2 = sparse pseudo-random row mixing (internal 5), M3 = butterfly (internal 4)
static int pubLam(int a) { return a == 4 ? 3 : a; }
static int pubTh(int b) { return b == 4 ? 3 : (b == 5 ? 2 : b); }
static std::string vname(int lam, int pi, int th)
{
    std::ostringstream os;
    os << "L" << pubLam(lam) << "P" << pi << "M" << pubTh(th);
    return os.str();
}

// ----------------------------------------------------------------------------
// Proposed variants (word-level implementation)
//   lam : 1 = Rule 171 (5 cells), 2 = Moore 3x3 (9 cells), 3 = von Neumann r=2 (13),
//         4 = Rule 171 followed by chi on 5-bit groups (Keccak-type, nonlinear, invertible)
//   pi  : 1 = fixed row shift sigma(i),
//         2 = sigma(i) + weight of row i of S_init   (key-dependent, linear in X),
//         3 = sigma(i) + weight of row i+1 of the current state (data-dependent, nonlinear)
//   th  : 1 = sequential column mixing, 2 = parallel neighbour, 3 = multiscale,
//         4 = butterfly: K lifting stages per iteration, rows i and i|d, d = 2^(s mod lg)
//   gam : compression 1, 2, 3
// ----------------------------------------------------------------------------
class Variant : public Hasher {
public:
    Variant(int N, double r, int C, int T, int a, int b, int c, uint64_t seed)
        : Variant(N, r, C, T, a, 1, b, c, seed, true) {
    }

    Variant(int N, double r, int C, int T, int lam, int pi, int th, int gam, uint64_t seed, bool optimizedButterfly = true)
        : N_(N), C_(C), T_(T), a_(lam), p_(pi), b_(th), c_(gam), fastBfly_(optimizedButterfly)
    {
        if (N % C != 0) throw std::runtime_error("Variant: N must be divisible by C");
        if (C > 64) throw std::runtime_error("Variant: C must be <= 64");
        if (lam == 4 && C % 5 != 0) throw std::runtime_error("Variant: chi needs C divisible by 5");
        R_ = N / C;
        if (th == 4 && (R_ & (R_ - 1)) != 0)
            throw std::runtime_error("Variant: butterfly (M4) needs R = N / C to be a power of two");
        W_ = words(static_cast<size_t>(R_));
        Cout_ = static_cast<int>(std::llround(r * C));
        if (Cout_ < 1 || Cout_ > C) throw std::runtime_error("Variant: bad Cout");
        M_ = R_ * Cout_;
        mk_ = maskN(C_);
        std::ostringstream os;
        os << vname(lam, pi, th) << "_T" << T;
        name = os.str();

        std::mt19937_64 rng(seed);
        init_.resize(R_);
        for (int i = 0; i < R_; ++i) init_[i] = rng() & mk_;

        gm_ = groupMasks(compressionMap(C_, Cout_, c_));
        sigma_.resize(R_);
        for (int i = 0; i < R_; ++i) {
            const int rr = i + 1;
            int s = (rr & 1) ? rr : (C_ / 2 - rr);
            s %= C_;
            if (s < 0) s += C_;
            sigma_[i] = s;
            if (p_ == 2) sigma_[i] = (s + popc(init_[i])) % C_;   // key-dependent
        }
        // chi on 5-bit groups: B5 = top bit of every group
        b5_ = 0;
        for (int j = 4; j < C_; j += 5) b5_ |= 1ULL << j;
        // butterfly parameters
        // distances d = 1, 2, ..., 2^(lg-1) with lg = ceil(log2 R): for R that is not
        // a power of two the top distance is still needed to connect all rows
        lg_ = ceilLog2(static_cast<size_t>(R_));
        if (lg_ < 1) lg_ = 1;
        K_ = (lg_ + T_ - 1) / T_ + cfg::BFLY_K_EXTRA;   // stages per iteration

        S_.assign(R_, 0);
        S2_.assign(R_, 0);
        if (p_ == 3) wt_.assign(R_, 0);
        if (b_ == 5) {
            std::mt19937_64 prng(0x5EED5EED12345678ULL ^ static_cast<uint64_t>(R_));
            perm1_.resize(static_cast<size_t>(T_) * R_);
            perm2_.resize(static_cast<size_t>(T_) * R_);
            for (int t = 0; t < T_; ++t) {
                int* a1 = &perm1_[static_cast<size_t>(t) * R_];
                int* a2 = &perm2_[static_cast<size_t>(t) * R_];
                for (int i = 0; i < R_; ++i) { a1[i] = i; a2[i] = i; }
                // own Fisher-Yates: std::shuffle is implementation-defined (MSVC and GCC
                // would give different permutations)
                for (int i = R_ - 1; i > 0; --i) std::swap(a1[i], a1[prng() % static_cast<uint64_t>(i + 1)]);
                for (int i = R_ - 1; i > 0; --i) std::swap(a2[i], a2[prng() % static_cast<uint64_t>(i + 1)]);
            }
        }
        // Butterfly and sparse row mixing do not use transposed column buffers.
        if (b_ != 4 && b_ != 5) {
            colA_.assign(static_cast<size_t>(C_) * W_, 0);
            colB_.assign(static_cast<size_t>(C_) * W_, 0);
            t1_.assign(W_, 0);
            t2_.assign(W_, 0);
            scr_.assign(W_, 0);
        }
    }

    int inBits() const override { return N_; }
    int outBits() const override { return M_; }
    size_t workingBytes() const override {
        size_t n = sizeof(*this);
        auto u64 = [&](const std::vector<uint64_t>& v) { n += v.capacity() * sizeof(uint64_t); };
        auto ints = [&](const std::vector<int>& v) { n += v.capacity() * sizeof(int); };
        u64(init_); u64(gm_); ints(sigma_); ints(wt_); ints(perm1_); ints(perm2_);
        u64(S_); u64(S2_); u64(colA_); u64(colB_); u64(t1_); u64(t2_); u64(scr_);
        return n;
    }
    int rows() const { return R_; }
    bool linear() const { return a_ != 4 && p_ != 3; }
    const std::vector<uint64_t>& initRows() const { return init_; }

    void process(const uint64_t* x, uint64_t* y) override
    {
        for (int r = 0; r < R_; ++r)
            S_[r] = getBits(x, static_cast<size_t>(N_), static_cast<size_t>(r) * C_, C_) ^ init_[r];

        for (int it = 0; it < T_; ++it) {
            localStep(S_.data(), S2_.data());
            std::swap(S_, S2_);
            rowShift();
            if (b_ == 4) {
                butterfly(it);
            }
            else if (b_ == 5) {
                sparseMix(it);
            }
            else if (b_ == 6) {
                diagShift(it);
            }
            else {
                rowsToCols(S_.data(), colA_.data());
                mix(it);
                colsToRows(colA_.data(), S_.data());
            }
        }

        const int ow = outWords();
        std::memset(y, 0, sizeof(uint64_t) * ow);
        const int G = static_cast<int>(gm_.size());
        for (int r = 0; r < R_; ++r) {
            uint64_t val = 0;
            for (int g = 0; g < G; ++g)
                val |= static_cast<uint64_t>(popc(S_[r] & gm_[g]) & 1) << g;
            orBits(y, static_cast<size_t>(r) * Cout_, Cout_, val);
        }
    }

private:
    uint64_t* col(std::vector<uint64_t>& v, int j) { return v.data() + static_cast<size_t>(j) * W_; }

    // rotation by one position inside each 5-bit group (bit k <- bit k+1, bit 4 <- bit 0)
    inline uint64_t rot5(uint64_t x) const
    {
        return (((x >> 1) & ~b5_) | ((x << 4) & b5_)) & mk_;
    }

    void localStep(const uint64_t* in, uint64_t* out) const
    {
        const int R = R_, C = C_;
        const uint64_t mk = mk_;
        for (int r = 0; r < R; ++r) {
            const uint64_t self = in[r];
            const uint64_t up = in[r == 0 ? R - 1 : r - 1];
            const uint64_t dn = in[r == R - 1 ? 0 : r + 1];
            uint64_t v;
            if (a_ == 1 || a_ == 4) {
                v = self ^ up ^ dn ^ rl(self, 1, C, mk) ^ rr(self, 1, C, mk);
                if (a_ == 4) {                       // chi: v ^= (~rot1(v)) & rot2(v)
                    const uint64_t r1 = rot5(v);
                    const uint64_t r2 = rot5(r1);
                    v ^= (~r1 & mk) & r2;
                }
            }
            else if (a_ == 2) {
                v = self ^ up ^ dn
                    ^ rl(self, 1, C, mk) ^ rr(self, 1, C, mk)
                    ^ rl(up, 1, C, mk) ^ rr(up, 1, C, mk)
                    ^ rl(dn, 1, C, mk) ^ rr(dn, 1, C, mk);
            }
            else {
                const uint64_t up2 = in[r >= 2 ? r - 2 : r - 2 + R];
                const uint64_t dn2 = in[r + 2 < R ? r + 2 : r + 2 - R];
                v = self ^ up ^ dn ^ up2 ^ dn2
                    ^ rl(self, 1, C, mk) ^ rr(self, 1, C, mk)
                    ^ rl(self, 2, C, mk) ^ rr(self, 2, C, mk)
                    ^ rl(up, 1, C, mk) ^ rr(up, 1, C, mk)
                    ^ rl(dn, 1, C, mk) ^ rr(dn, 1, C, mk);
            }
            out[r] = v & mk;
        }
    }

    void rowShift()
    {
        if (p_ == 3) {
            // data-dependent: shift of row i uses the weight of row i+1 (snapshot)
            for (int r = 0; r < R_; ++r) wt_[r] = popc(S_[r == R_ - 1 ? 0 : r + 1]);
            for (int r = 0; r < R_; ++r) {
                int s = sigma_[r] + wt_[r];
                if (s >= C_) s -= C_;
                if (s >= C_) s -= C_;
                S_[r] = rl(S_[r], s, C_, mk_);
            }
            return;
        }
        for (int r = 0; r < R_; ++r) S_[r] = rl(S_[r], sigma_[r], C_, mk_);
    }

    // Theta_4: lifting butterfly, invertible for any parameters:
    //   S_i ^= rl(S_j, b) ^ rl(S_j, c);  S_j ^= rl(S_i, e);   j = i | d, (i & d) == 0
    // Theta candidate 5: sparse pseudo-random mixing of rows (parallel, depth 1):
    //   new S_i = S_i ^ rl^{a_t}(S_{p1_t(i)}) ^ rl^{b_t}(S_{p2_t(i)}),
    //   p1_t, p2_t - fixed pseudo-random permutations of rows (public, part of the hash)
    void sparseMix(int it)
    {
        const int* p1 = &perm1_[static_cast<size_t>(it) * R_];
        const int* p2 = &perm2_[static_cast<size_t>(it) * R_];
        const int a = (2 * it + 1) % C_, b = (5 * it + 3) % C_;
        for (int i = 0; i < R_; ++i)
            S2_[i] = S_[i] ^ rl(S_[p1[i]], a, C_, mk_) ^ rl(S_[p2[i]], b, C_, mk_);
        std::swap(S_, S2_);
    }
    // Theta candidate 6: diagonal column shift: column j moves down by j * (R / C) rows
    void diagShift(int it)
    {
        (void)it;
        rowsToCols(S_.data(), colA_.data());
        const int step = (std::max)(1, R_ / C_);
        for (int j = 1; j < C_; ++j) {
            uint64_t* cj = col(colA_, j);
            rotDownBits(cj, t1_.data(), scr_.data(), R_, (j * step) % R_);
            std::memcpy(cj, t1_.data(), sizeof(uint64_t) * W_);
        }
        colsToRows(colA_.data(), S_.data());
    }

    void butterfly(int it)
    {
        for (int q = 0; q < K_; ++q) {
            const int st = it * K_ + q;
            const int d = 1 << (st % lg_);
            const int b = (2 * st + 1) % C_;
            const int c = (5 * st + 3) % C_;
            int e = (3 * st + 7) % C_;
            if (e == 0) e = 1;
            if (fastBfly_) {
                // Same ascending pair order as the reference loop, but no per-row
                // bit test or OR calculation. R is a power of two for butterfly.
                for (int base = 0; base < R_; base += 2 * d) {
                    const int end = base + d;
                    for (int i = base; i < end; ++i) {
                        const int j = i + d;
                        const uint64_t right = S_[j];
                        const uint64_t left = S_[i] ^ rl(right, b, C_, mk_) ^ rl(right, c, C_, mk_);
                        S_[i] = left;
                        S_[j] = right ^ rl(left, e, C_, mk_);
                    }
                }
            } else {
                for (int i = 0; i < R_; ++i) {
                    if (i & d) continue;
                    const int j = i | d;
                    if (j >= R_) continue;
                    S_[i] ^= rl(S_[j], b, C_, mk_) ^ rl(S_[j], c, C_, mk_);
                    S_[j] ^= rl(S_[i], e, C_, mk_);
                }
            }
        }
    }

    void rowsToCols(const uint64_t* rows, uint64_t* cols)
    {
        for (int q = 0; q < W_; ++q) {
            for (int i = 0; i < 64; ++i) {
                const int r = q * 64 + i;
                blk_[i] = (r < R_) ? rows[r] : 0ULL;
            }
            transpose64(blk_);
            for (int j = 0; j < C_; ++j) cols[static_cast<size_t>(j) * W_ + q] = blk_[j];
        }
    }

    void colsToRows(const uint64_t* cols, uint64_t* rows)
    {
        for (int q = 0; q < W_; ++q) {
            for (int j = 0; j < 64; ++j) blk_[j] = (j < C_) ? cols[static_cast<size_t>(j) * W_ + q] : 0ULL;
            transpose64(blk_);
            for (int i = 0; i < 64; ++i) {
                const int r = q * 64 + i;
                if (r < R_) rows[r] = blk_[i] & mk_;
            }
        }
    }

    void mix(int it)
    {
        const int C = C_, R = R_, W = W_;
        if (b_ == 1) {
            for (int j = 1; j < C; ++j) {
                uint64_t* prev = col(colA_, j - 1);
                uint64_t* cur = col(colA_, j);
                rotDownBits(prev, t1_.data(), scr_.data(), R, j % R);
                for (int w = 0; w < W; ++w) cur[w] ^= prev[w] ^ t1_[w];
            }
            return;
        }
        if (b_ == 2) {
            for (int j = 0; j < C; ++j) {
                const uint64_t* cj = col(colA_, j);
                const uint64_t* cl = col(colA_, (j - 1 + C) % C);
                const uint64_t* cr = col(colA_, (j + 1) % C);
                rotDownBits(cr, t1_.data(), scr_.data(), R, (j + 1) % R);
                uint64_t* o = col(colB_, j);
                for (int w = 0; w < W; ++w) o[w] = cj[w] ^ cl[w] ^ t1_[w];
            }
            std::swap(colA_, colB_);
            return;
        }
        int d = (1 << it) % C;
        if (d == 0) d = 1;
        for (int j = 0; j < C; ++j) {
            const int s = (j + 1) % R;
            const uint64_t* cj = col(colA_, j);
            const uint64_t* cl = col(colA_, ((j - d) % C + C) % C);
            const uint64_t* cr = col(colA_, (j + d) % C);
            rotDownBits(cl, t1_.data(), scr_.data(), R, s);
            rotDownBits(cr, t2_.data(), scr_.data(), R, (R - s) % R);
            uint64_t* o = col(colB_, j);
            for (int w = 0; w < W; ++w) o[w] = cj[w] ^ t1_[w] ^ t2_[w];
        }
        std::swap(colA_, colB_);
    }

    int N_, C_, T_, a_, p_, b_, c_;
    bool fastBfly_ = true;
    int R_ = 0, W_ = 0, Cout_ = 0, M_ = 0, lg_ = 1, K_ = 1;
    uint64_t mk_ = 0, b5_ = 0;
    std::vector<uint64_t> init_, gm_;
    std::vector<int> sigma_, wt_, perm1_, perm2_;
    std::vector<uint64_t> S_, S2_, colA_, colB_, t1_, t2_, scr_;
    uint64_t blk_[64];
};

// ----------------------------------------------------------------------------
// Prototype [18] + MOD1, generalized compression C -> rC columns (Gamma_1)
// ----------------------------------------------------------------------------
class ProtoMOD1 : public Hasher {
public:
    // rotMode: 0 = no through shift (article scheme), 2 = shift before every round (article scheme),
    //          1 = legacy scheme of baseline_mod1_metrics.cpp (shift once per block, output from
    //              the modified state, first M bits) - used only in the self-test
    //          (baseline_mod1_metrics.cpp), 2 = before every CA round (default)
    // layout : 0 = frame as K rows of length m*C, block t = columns tC..tC+C-1
    //          (baseline_mod1_metrics.cpp), 1 = consecutive blocks of K*C bits (default)
    ProtoMOD1(int N, double r, int C, int KB, uint64_t seed, int Mout = -1, int rotMode = 2, int layout = 1)
        : N_(N), C_(C), KB_(KB), rot_(rotMode), lay_(layout)
    {
        // a frame shorter than one block: the block is shrunk to the frame (no zero padding),
        // as K is a free parameter of [18]; not applied to the legacy scheme of the self-test
        if (rotMode != 1 && N % C == 0 && N / C < KB) KB_ = N / C;
        if (C > 64) throw std::runtime_error("Proto: C must be <= 64");
        Cout_ = static_cast<int>(std::llround(r * C));
        if (Cout_ < 1 || Cout_ > C) throw std::runtime_error("Proto: bad Cout");
        const size_t bb = static_cast<size_t>(KB_) * C;
        m_ = static_cast<int>((static_cast<size_t>(N) + bb - 1) / bb);
        if (m_ == 0) m_ = 1;
        Mt_ = static_cast<size_t>(m_) * C;
        tau_ = ceilLog2(bb);
        M_ = (Mout > 0) ? Mout : static_cast<int>(std::llround(r * N));
        name = "proto_MOD1";

        gm_ = groupMasks(compressionMap(C_, Cout_, 1));
        mk_ = maskN(C_);

        std::mt19937_64 rng(seed);
        G0_.resize(KB_);
        for (int i = 0; i < KB_; ++i) G0_[i] = rng() & mk_;
        avoidZero(G0_, 0xA5A5A5A5A5A5A5A5ULL);
        G_.assign(KB_, 0);
        Gn_.assign(KB_, 0);
        S_.assign(KB_, 0);
        inter_.assign(KB_, 0);
    }

    int inBits() const override { return N_; }
    int outBits() const override { return M_; }
    size_t workingBytes() const override {
        size_t n = sizeof(*this);
        auto u64 = [&](const std::vector<uint64_t>& v) { n += v.capacity() * sizeof(uint64_t); };
        u64(gm_); u64(G0_); u64(G_); u64(Gn_); u64(S_); u64(inter_); u64(full_);
        return n;
    }
    int blocks() const { return m_; }
    size_t rowLen() const { return Mt_; }
    int blockRows() const { return KB_; }
    int cols() const { return C_; }
    int layout() const { return lay_; }

    void process(const uint64_t* x, uint64_t* y) override
    {
        if (rot_ != 1) { processNew(x, y); return; }
        const int ow = outWords();
        std::memset(y, 0, sizeof(uint64_t) * ow);
        G_ = G0_;
        const int G = static_cast<int>(gm_.size());
        for (int t = 0; t < m_; ++t) {
            for (int s = 0; s < tau_; ++s) {
                if (rot_ == 2) rotateGridByOne(G_);
                caStep();
            }
            S_ = G_;
            if (rot_ == 1) rotateGridByOne(S_);
            for (int k = 0; k < KB_; ++k) {
                const size_t pos = (lay_ == 1)
                    ? (static_cast<size_t>(t) * KB_ + k) * C_
                    : static_cast<size_t>(k) * Mt_ + static_cast<size_t>(t) * C_;
                const uint64_t blk = getBits(x, static_cast<size_t>(N_), pos, C_);
                const int ones = popc(S_[k] & mk_);
                const int zeros = C_ - ones;
                // [18] step 3: more zeros -> shift left by #ones, else right by #zeros
                // (left = toward lower bit index, as in baseline_mod1_metrics.cpp)
                const uint64_t sh = (zeros > ones) ? rr(blk, ones, C_, mk_) : rl(blk, zeros, C_, mk_);
                inter_[k] = (sh ^ S_[k]) & mk_;
            }
            for (int k = 0; k < KB_; ++k) {
                const size_t base = (static_cast<size_t>(t) * KB_ + k) * Cout_;
                if (base >= static_cast<size_t>(M_)) break;
                uint64_t val = 0;
                for (int g = 0; g < G; ++g)
                    val |= static_cast<uint64_t>(popc(inter_[k] & gm_[g]) & 1) << g;
                const int cnt = static_cast<int>((std::min)(static_cast<size_t>(Cout_), static_cast<size_t>(M_) - base));
                orBits(y, base, cnt, val);
            }
            G_ = inter_;
            avoidZero(G_, static_cast<uint64_t>(t) + 1);
        }
    }

private:
    // Scheme used in the article (version 6):
    //   G~_k = Pi_{G_k}(mat(S_k)) xor G_k,          k = 0..m-1, G_0 = initial state
    //   G_{k+1} = Lambda_0^tau(G~_k),               Lambda_0 = rot1 (if rot_ == 2) + Rule 171
    //   H_{k+1} = Gamma_1(G_{k+1})                  output AFTER the automaton rounds
    //   Y = last M bits of H_1 || ... || H_m
    void processNew(const uint64_t* x, uint64_t* y)
    {
        const int ow = outWords();
        std::memset(y, 0, sizeof(uint64_t) * ow);
        const size_t total = static_cast<size_t>(m_) * KB_ * Cout_;
        const size_t skip = total > static_cast<size_t>(M_) ? total - static_cast<size_t>(M_) : 0;
        full_.assign(words(total), 0ULL);
        G_ = G0_;
        const int G = static_cast<int>(gm_.size());
        for (int t = 0; t < m_; ++t) {
            for (int k = 0; k < KB_; ++k) {
                const size_t pos = (lay_ == 1)
                    ? (static_cast<size_t>(t) * KB_ + k) * C_
                    : static_cast<size_t>(k) * Mt_ + static_cast<size_t>(t) * C_;
                const uint64_t blk = getBits(x, static_cast<size_t>(N_), pos, C_);
                const int ones = popc(G_[k] & mk_);
                const int zeros = C_ - ones;
                const uint64_t sh = (zeros > ones) ? rr(blk, ones, C_, mk_) : rl(blk, zeros, C_, mk_);
                inter_[k] = (sh ^ G_[k]) & mk_;
            }
            G_ = inter_;
            avoidZero(G_, static_cast<uint64_t>(t) + 1);
            for (int s = 0; s < tau_; ++s) {
                if (rot_ == 2) rotateGridByOne(G_);
                caStep();
            }
            for (int k = 0; k < KB_; ++k) {
                uint64_t val = 0;
                for (int g = 0; g < G; ++g)
                    val |= static_cast<uint64_t>(popc(G_[k] & gm_[g]) & 1) << g;
                orBits(full_.data(), (static_cast<size_t>(t) * KB_ + k) * Cout_, Cout_, val);
            }
        }
        if (skip == 0) {
            std::memcpy(y, full_.data(), sizeof(uint64_t) * (std::min)(static_cast<size_t>(ow), full_.size()));
            const int tail = M_ & 63;
            if (tail) y[ow - 1] &= (1ULL << tail) - 1ULL;
        }
        else {
            for (int i = 0; i < M_; i += 64) {
                const int cnt = (std::min)(64, M_ - i);
                y[i >> 6] = getBits(full_.data(), total, skip + static_cast<size_t>(i), cnt);
            }
        }
    }

    void caStep()
    {
        const int K = KB_;
        for (int i = 0; i < K; ++i) {
            const uint64_t cur = G_[i];
            const uint64_t up = G_[i == 0 ? K - 1 : i - 1];
            const uint64_t dn = G_[i == K - 1 ? 0 : i + 1];
            Gn_[i] = (cur ^ up ^ dn ^ rl(cur, 1, C_, mk_) ^ rr(cur, 1, C_, mk_)) & mk_;
        }
        std::swap(G_, Gn_);
    }

    void rotateGridByOne(std::vector<uint64_t>& g) const
    {
        const uint64_t hi = 1ULL << (C_ - 1);
        bool carry = (g[KB_ - 1] & hi) != 0;
        for (int k = 0; k < KB_; ++k) {
            const bool out = (g[k] & hi) != 0;
            g[k] = ((g[k] << 1) & mk_) | (carry ? 1ULL : 0ULL);
            carry = out;
        }
    }

    void avoidZero(std::vector<uint64_t>& s, uint64_t tweak) const
    {
        for (int i = 0; i < KB_; ++i) if (s[i]) return;
        for (int i = 0; i < KB_; ++i)
            s[i] = (tweak + 0x9E3779B97F4A7C15ULL * static_cast<uint64_t>(i + 1)) & mk_;
        s[0] |= 1ULL;
    }

    int N_, C_, KB_, rot_, lay_;
    int Cout_ = 0, m_ = 0, tau_ = 0, M_ = 0;
    size_t Mt_ = 0;
    uint64_t mk_ = 0;
    std::vector<uint64_t> gm_, G0_, G_, Gn_, S_, inter_, full_;
};

// ----------------------------------------------------------------------------
// Self-tests
// ----------------------------------------------------------------------------
namespace ref {

    // bit-level port of ca_2d_new_experiments.cpp (local_step, row_shift,
    // mix_step, compress_grid), used only to verify the fast Variant class
    static std::vector<uint64_t> variant(int N, double r, int C, int T, int a, int b, int c,
        const std::vector<uint64_t>& init, const std::vector<uint64_t>& x)
    {
        const int K = N / C;
        const int Cout = static_cast<int>(std::llround(r * C));
        const int M = K * Cout;
        auto get = [&](const std::vector<uint64_t>& g, int rr, int cc) -> uint64_t {
            rr = ((rr % K) + K) % K; cc = ((cc % C) + C) % C;
            return (g[rr] >> cc) & 1ULL; };
        auto set = [&](std::vector<uint64_t>& g, int rr, int cc, uint64_t v) {
            if (v) g[rr] |= (1ULL << cc); else g[rr] &= ~(1ULL << cc); };

        std::vector<uint64_t> S(K, 0);
        for (int rr = 0; rr < K; ++rr)
            for (int cc = 0; cc < C; ++cc)
                if (getBit(x.data(), static_cast<size_t>(rr) * C + cc)) S[rr] |= 1ULL << cc;
        for (int rr = 0; rr < K; ++rr) S[rr] ^= init[rr];

        for (int it = 0; it < T; ++it) {
            // local: explicit enumeration of the neighborhood
            std::vector<uint64_t> L(K, 0);
            for (int rr = 0; rr < K; ++rr)
                for (int cc = 0; cc < C; ++cc) {
                    uint64_t v = 0;
                    for (int d1 = -2; d1 <= 2; ++d1)
                        for (int d2 = -2; d2 <= 2; ++d2) {
                            bool in = false;
                            if (a == 1) in = std::abs(d1) + std::abs(d2) <= 1;
                            else if (a == 2) in = std::abs(d1) <= 1 && std::abs(d2) <= 1;
                            else in = std::abs(d1) + std::abs(d2) <= 2;
                            if (in) v ^= get(S, rr + d1, cc + d2);
                        }
                    set(L, rr, cc, v);
                }
            S = L;
            // row shift
            for (int rr = 0; rr < K; ++rr) {
                const int r1 = rr + 1;
                int s = (r1 & 1) ? r1 : (C / 2 - r1);
                s %= C; if (s < 0) s += C;
                S[rr] = rotlC(S[rr], s, C);
            }
            // mixing (literal port of mix_step)
            std::vector<uint64_t> out = S;
            if (b == 1) {
                for (int cc = 0; cc < C - 1; ++cc) {
                    const int shift = (cc + 1) % K;
                    for (int rr = 0; rr < K; ++rr) {
                        const int src = ((rr - shift) % K + K) % K;
                        set(out, rr, cc + 1, get(out, rr, cc + 1) ^ get(out, rr, cc) ^ get(out, src, cc));
                    }
                }
            }
            else {
                int d = 1;
                if (b == 3) { d = (1 << it) % C; if (d == 0) d = 1; }
                for (int cc = 0; cc < C; ++cc) {
                    const int left = ((cc - d) % C + C) % C;
                    const int right = (cc + d) % C;
                    for (int rr = 0; rr < K; ++rr) {
                        uint64_t v = get(S, rr, cc);
                        const int sh = (cc + 1) % K;
                        if (b == 2) { v ^= get(S, rr, left); v ^= get(S, rr - sh, right); }
                        else { v ^= get(S, rr - sh, left); v ^= get(S, rr + sh, right); }
                        set(out, rr, cc, v);
                    }
                }
            }
            S = out;
        }
        auto cmap = compressionMap(C, Cout, c);
        std::vector<uint64_t> y(words(static_cast<size_t>(M)), 0);
        for (int rr = 0; rr < K; ++rr)
            for (int o = 0; o < Cout; ++o) {
                uint64_t bit = 0;
                for (int ic : cmap[o]) bit ^= get(S, rr, ic);
                if (bit) y[(static_cast<size_t>(rr) * Cout + o) >> 6] |= 1ULL << ((static_cast<size_t>(rr) * Cout + o) & 63);
            }
        return y;
    }

    // literal port of Baseline::amplify (baseline_mod1_metrics.cpp), applyMod1 = true
    static std::vector<uint64_t> protoOriginal(const std::vector<uint64_t>& X, int n, int K, int C,
        uint64_t seed, int l)
    {
        const uint64_t mask = maskN(C);
        const uint64_t hi = 1ULL << (C - 1);
        const size_t bb = static_cast<size_t>(K) * C;
        size_t m = (static_cast<size_t>(n) + bb - 1) / bb;
        if (m == 0) m = 1;
        const size_t M = m * C;
        const int tau = ceilLog2(bb);
        std::mt19937_64 rng(seed);
        std::vector<uint64_t> st(K), nx(K);
        auto avoidZero = [&](std::vector<uint64_t>& s, uint64_t tweak) {
            for (int i = 0; i < K; ++i) if (s[i]) return;
            for (int i = 0; i < K; ++i) s[i] = (tweak + 0x9E3779B97F4A7C15ULL * static_cast<uint64_t>(i + 1)) & mask;
            s[0] |= 1ULL; };
        for (int i = 0; i < K; ++i) st[i] = rng() & mask;
        avoidZero(st, 0xA5A5A5A5A5A5A5A5ULL);
        std::vector<uint64_t> out(words(m * K), 0), blk(K), inter(K);
        for (size_t t = 0; t < m; ++t) {
            for (int s = 0; s < tau; ++s) {
                uint64_t up = st[K - 1];
                for (int i = 0; i < K; ++i) {
                    const uint64_t cur = st[i];
                    const uint64_t down = st[(i + 1 == K) ? 0 : i + 1];
                    const uint64_t left = ((cur << 1) & mask) | ((cur & hi) ? 1ULL : 0ULL);
                    const uint64_t right = (cur >> 1) | ((cur & 1ULL) ? hi : 0ULL);
                    nx[i] = (cur ^ up ^ down ^ left ^ right) & mask;
                    up = cur;
                }
                st.swap(nx);
            }
            std::vector<uint64_t> S = st;
            bool carry = (S[K - 1] & hi) != 0;
            for (int k = 0; k < K; ++k) {
                const bool o = (S[k] & hi) != 0;
                S[k] = ((S[k] << 1) & mask) | (carry ? 1ULL : 0ULL);
                carry = o;
            }
            for (int k = 0; k < K; ++k) blk[k] = getBits(X.data(), static_cast<size_t>(n), k * M + t * C, C);
            for (int k = 0; k < K; ++k) {
                const int ones = popc(S[k] & mask), zeros = C - ones;
                uint64_t sh;
                if (zeros > ones) { const int s = ones % C; sh = s ? (((blk[k] >> s) | (blk[k] << (C - s))) & mask) : (blk[k] & mask); }
                else { const int s = zeros % C; sh = s ? (((blk[k] << s) | (blk[k] >> (C - s))) & mask) : (blk[k] & mask); }
                inter[k] = (sh ^ S[k]) & mask;
            }
            for (int k = 0; k < K; ++k)
                if (popc(inter[k]) & 1) { const size_t i = t * K + k; out[i >> 6] |= 1ULL << (i & 63); }
            for (int i = 0; i < K; ++i) st[i] = inter[i] & mask;
            avoidZero(st, static_cast<uint64_t>(t) + 1);
        }
        std::vector<uint64_t> res(words(static_cast<size_t>(l)), 0);
        for (int i = 0; i < l; ++i) if (getBit(out.data(), i)) res[i >> 6] |= 1ULL << (i & 63);
        return res;
    }

} // namespace ref

static bool selfTest()
{
    bool ok = true;
    // 1) transpose
    {
        std::mt19937_64 rng(1);
        uint64_t a[64], b[64];
        for (int i = 0; i < 64; ++i) a[i] = b[i] = rng();
        transpose64(b);
        for (int i = 0; i < 64 && ok; ++i)
            for (int j = 0; j < 64; ++j)
                if (((b[i] >> j) & 1ULL) != ((a[j] >> i) & 1ULL)) { ok = false; break; }
        std::cout << "  transpose64 ............................ " << (ok ? "PASS" : "FAIL") << "\n";
        if (!ok) return false;
    }
    // 2) fast variants vs bit-level reference, all 27 combinations
    {
        int bad = 0, total = 0;
        const int NT[2] = { 1280, 2560 };
        const double RT[3] = { 0.125, 0.3, 0.425 };
        for (int a = 1; a <= 3; ++a) for (int b = 1; b <= 3; ++b) for (int c = 1; c <= 3; ++c)
            for (int ni = 0; ni < 2; ++ni) for (int ri = 0; ri < 3; ++ri) {
                Variant v(NT[ni], RT[ri], cfg::C, cfg::T_ITER, a, b, c, 777 + a * 100 + b * 10 + c);
                std::mt19937_64 rng(42 + ni * 7 + ri);
                std::vector<uint64_t> x(v.inWords()), y(v.outWords());
                for (int s = 0; s < 3; ++s) {
                    randomFill(x, static_cast<size_t>(v.inBits()), rng);
                    v.process(x.data(), y.data());
                    const auto yr = ref::variant(NT[ni], RT[ri], cfg::C, cfg::T_ITER, a, b, c, v.initRows(), x);
                    ++total;
                    if (yr != y) ++bad;
                }
            }
        std::cout << "  27 variants vs bit-level reference ..... " << (bad ? "FAIL" : "PASS")
            << " (" << total - bad << "/" << total << ")\n";
        if (bad) ok = false;
    }
    // 3) full rank of the linear map (Y = A(X ^ s)) for linear new candidates:
    //    rank A = M means every output bit combination is reachable (BUC precondition)
    {
        int bad = 0, total = 0;
        const int Ls[2] = { 1, 2 }, Ps[2] = { 1, 2 }, Ms[2] = { 1, 4 };
        for (int L : Ls) for (int P : Ps) for (int Mx : Ms) for (int T = 1; T <= 3; ++T) {
            const int N = 1280;
            Variant v(N, 0.425, cfg::C, T, L, P, Mx, 1, 99);
            const int M = v.outBits(), ow = v.outWords();
            std::vector<uint64_t> x(v.inWords(), 0), y0(ow), y(ow);
            v.process(x.data(), y0.data());
            std::vector<std::vector<uint64_t>> cols;
            for (int i = 0; i < N; ++i) {
                std::fill(x.begin(), x.end(), 0ULL);
                flipBit(x.data(), static_cast<size_t>(i));
                v.process(x.data(), y.data());
                for (int w = 0; w < ow; ++w) y[w] ^= y0[w];
                cols.push_back(y);
            }
            // Gaussian elimination over GF(2) on the N column vectors of length M
            int rank = 0;
            for (int bit = 0; bit < M && rank < N; ++bit) {
                int piv = -1;
                for (int i = rank; i < N; ++i) if (getBit(cols[i].data(), static_cast<size_t>(bit))) { piv = i; break; }
                if (piv < 0) continue;
                std::swap(cols[rank], cols[piv]);
                for (int i = 0; i < N; ++i)
                    if (i != rank && getBit(cols[i].data(), static_cast<size_t>(bit)))
                        for (int w = 0; w < ow; ++w) cols[i][w] ^= cols[rank][w];
                ++rank;
            }
            ++total;
            if (rank != M) ++bad;
        }
        std::cout << "  linear candidates: rank A = M ........ " << (bad ? "FAIL" : "PASS")
            << " (" << total - bad << "/" << total << ")\n";
        if (bad) ok = false;
    }
    // 4) generalized prototype vs original baseline (K=256, C=10, r=0.1)
    {
        int bad = 0;
        const int NT[3] = { 2560, 10240, 25600 };
        for (int ni = 0; ni < 3; ++ni) {
            const int n = NT[ni];
            ProtoMOD1 p(n, 0.1, 10, 256, cfg::SEED_PROTO, n / 10, 1, 0);
            std::mt19937_64 rng(5 + ni);
            std::vector<uint64_t> x(p.inWords()), y(p.outWords());
            for (int s = 0; s < 3; ++s) {
                randomFill(x, static_cast<size_t>(n), rng);
                p.process(x.data(), y.data());
                if (ref::protoOriginal(x, n, 256, 10, cfg::SEED_PROTO, n / 10) != y) ++bad;
            }
        }
        std::cout << "  prototype vs baseline_mod1 (256x10) .... " << (bad ? "FAIL" : "PASS") << "\n";
        if (bad) ok = false;
    }
    return ok;
}

// ----------------------------------------------------------------------------
// Metrics
// ----------------------------------------------------------------------------
struct Quality {
    double sac = 0, sacStd = 0, sacLast = -1, sacStream = -1;
    double bicMean = 0, bicMax = 0, bicP = 0;
    double buc = 0;
    double coll2 = -1;     // % of trials: 2 flipped bits in one 40-bit row -> identical key
};

struct Timing {
    double tMed = 0, tMin = 0, tQ1 = 0, tQ3 = 0;   // seconds per frame
};

// positions of the prototype's last block (row-major K_B x (m*C) layout)
struct LastBlock {
    int KB, C, m;
    size_t Mt;
    int layout;
};

struct Samples {
    int sac, sacLast, bic, buc;
    int coll = 0;
};

static Quality measureQuality(Hasher& h, uint64_t seedCfg, const LastBlock* lb, const Samples& ns)
{
    Quality q;
    const int N = h.inBits(), M = h.outBits();
    const int iw = h.inWords(), ow = h.outWords();
    std::vector<uint64_t> x(iw), x2(iw), y(ow), y2(ow);

    // SAC, random positions (identical sequence for all methods)
    {
        std::mt19937_64 rng(seedCfg ^ 0x1111111111111111ULL);
        double s = 0, s2 = 0;
        for (int t = 0; t < ns.sac; ++t) {
            randomFill(x, static_cast<size_t>(N), rng);
            const size_t i = static_cast<size_t>(rng() % static_cast<uint64_t>(N));
            x2 = x;
            flipBit(x2.data(), i);
            h.process(x.data(), y.data());
            h.process(x2.data(), y2.data());
            const double f = static_cast<double>(hamming(y.data(), y2.data(), ow)) / M;
            s += f; s2 += f * f;
        }
        const double mean = s / ns.sac;
        q.sac = 100.0 * mean;
        q.sacStd = 100.0 * std::sqrt((std::max)(0.0, s2 / ns.sac - mean * mean));
    }
    // SAC, flips inside the prototype's last block
    if (lb != nullptr && ns.sacLast > 0) {
        std::mt19937_64 rng(seedCfg ^ 0x2222222222222222ULL);
        double s = 0;
        for (int t = 0; t < ns.sacLast; ++t) {
            randomFill(x, static_cast<size_t>(N), rng);
            size_t i;
            do {
                const int k = static_cast<int>(rng() % static_cast<uint64_t>(lb->KB));
                const int j = static_cast<int>(rng() % static_cast<uint64_t>(lb->C));
                i = (lb->layout == 1)
                    ? (static_cast<size_t>(lb->m - 1) * lb->KB + k) * lb->C + j
                    : static_cast<size_t>(k) * lb->Mt + static_cast<size_t>(lb->m - 1) * lb->C + j;
            } while (i >= static_cast<size_t>(N));
            x2 = x;
            flipBit(x2.data(), i);
            h.process(x.data(), y.data());
            h.process(x2.data(), y2.data());
            s += static_cast<double>(hamming(y.data(), y2.data(), ow)) / M;
        }
        q.sacLast = 100.0 * s / ns.sacLast;
    }
    // BIC on change vectors D = h(x) xor h(x xor e_nu), cyclic distance s = 1..64;
    // p = share of ones among all bits of all D (measured)
    {
        std::mt19937_64 rng(seedCfg ^ 0x3333333333333333ULL);
        const int S = (std::min)(cfg::BIC_SHIFTS, M - 1);
        std::vector<long long> joint(S + 1, 0);
        long long ones = 0;
        std::vector<uint64_t> dv(ow), z(ow), scr(ow);
        for (int f = 0; f < ns.bic; ++f) {
            randomFill(x, static_cast<size_t>(N), rng);
            const size_t nu = static_cast<size_t>(rng() % static_cast<uint64_t>(N));
            x2 = x;
            flipBit(x2.data(), nu);
            h.process(x.data(), y.data());
            h.process(x2.data(), y2.data());
            for (int w = 0; w < ow; ++w) { dv[w] = y[w] ^ y2[w]; ones += popc(dv[w]); }
            for (int s = 1; s <= S; ++s) {
                rotDownBits(dv.data(), z.data(), scr.data(), M, s);
                long long jn = 0;
                for (int w = 0; w < ow; ++w) jn += popc(dv[w] & z[w]);
                joint[s] += jn;
            }
        }
        const double tot = static_cast<double>(ns.bic) * M;
        const double p = ones / tot;
        const double var = p * (1.0 - p);
        q.bicP = p;
        double sum = 0, mx = 0;
        for (int s = 1; s <= S; ++s) {
            const double rho = var > 0 ? (joint[s] / tot - p * p) / var : 0.0;
            sum += std::fabs(rho);
            mx = (std::max)(mx, std::fabs(rho));
        }
        q.bicMean = sum / S;
        q.bicMax = mx;
    }
    // collisions: two distinct bits flipped inside one row (C consecutive bits)
    if (ns.coll > 0) {
        std::mt19937_64 rng(seedCfg ^ 0x8888888888888888ULL);
        const int chunks = N / cfg::C;
        int same = 0;
        for (int t = 0; t < ns.coll; ++t) {
            randomFill(x, static_cast<size_t>(N), rng);
            const size_t c = static_cast<size_t>(rng() % static_cast<uint64_t>(chunks));
            const int j1 = static_cast<int>(rng() % static_cast<uint64_t>(cfg::C));
            const int j2 = (j1 + 1 + static_cast<int>(rng() % static_cast<uint64_t>(cfg::C - 1))) % cfg::C;
            x2 = x;
            flipBit(x2.data(), c * cfg::C + j1);
            flipBit(x2.data(), c * cfg::C + j2);
            h.process(x.data(), y.data());
            h.process(x2.data(), y2.data());
            if (hamming(y.data(), y2.data(), ow) == 0) ++same;
        }
        q.coll2 = 100.0 * same / ns.coll;
    }
    // BUC: chi^2/255 of output bytes
    {
        std::mt19937_64 rng(seedCfg ^ 0x4444444444444444ULL);
        std::array<long long, 256> cnt{};
        long long total = 0;
        const int nb = M / 8;
        for (int f = 0; f < ns.buc; ++f) {
            randomFill(x, static_cast<size_t>(N), rng);
            h.process(x.data(), y.data());
            for (int b = 0; b < nb; ++b) {
                ++cnt[static_cast<size_t>(getBits(y.data(), static_cast<size_t>(M), static_cast<size_t>(b) * 8, 8))];
                ++total;
            }
        }
        const double e = static_cast<double>(total) / 256.0;
        double chi2 = 0;
        for (long long c : cnt) { const double d = c - e; chi2 += d * d / e; }
        q.buc = chi2 / 255.0;
    }
    return q;
}

static double quantile(std::vector<double> v, double p)
{
    std::sort(v.begin(), v.end());
    const double pos = p * (v.size() - 1);
    const size_t i = static_cast<size_t>(pos);
    const double fr = pos - i;
    return (i + 1 < v.size()) ? v[i] * (1 - fr) + v[i + 1] * fr : v[i];
}

// interleaved timing of all methods on the same frame
static std::vector<Timing> measureTiming(std::vector<Hasher*>& hs, uint64_t seedCfg, unsigned long long& checksum,
    int reps = cfg::TIME_REPS)
{
    using Clock = std::chrono::steady_clock;
    const size_t H = hs.size();
    std::mt19937_64 rng(seedCfg ^ 0x5555555555555555ULL);
    std::vector<uint64_t> x(hs[0]->inWords());
    randomFill(x, static_cast<size_t>(hs[0]->inBits()), rng);

    std::vector<std::vector<uint64_t>> ys(H);
    std::vector<int> batch(H, 1);
    for (size_t k = 0; k < H; ++k) {
        ys[k].assign(hs[k]->outWords(), 0);
        for (int w = 0; w < 5; ++w) hs[k]->process(x.data(), ys[k].data());      // warm-up
        const auto t0 = Clock::now();
        for (int w = 0; w < 20; ++w) hs[k]->process(x.data(), ys[k].data());
        const double one = std::chrono::duration<double>(Clock::now() - t0).count() / 20.0;
        batch[k] = (std::max)(20, static_cast<int>(cfg::TIME_BATCH_SEC / (std::max)(one, 1e-9)));
    }
    std::vector<std::vector<double>> per(H);
    for (int rep = 0; rep < reps; ++rep)
        for (size_t o = 0; o < H; ++o) {
            const size_t k = (o + rep) % H;           // rotate order to spread drift
            const auto t0 = Clock::now();
            for (int b = 0; b < batch[k]; ++b) {
                hs[k]->process(x.data(), ys[k].data());
                checksum ^= ys[k][0] + static_cast<unsigned long long>(b);
            }
            per[k].push_back(std::chrono::duration<double>(Clock::now() - t0).count() / batch[k]);
        }
    std::vector<Timing> res(H);
    for (size_t k = 0; k < H; ++k) {
        res[k].tMed = quantile(per[k], 0.5);
        res[k].tMin = *std::min_element(per[k].begin(), per[k].end());
        res[k].tQ1 = quantile(per[k], 0.25);
        res[k].tQ3 = quantile(per[k], 0.75);
    }
    return res;
}

// classes of the paper (section 4): 0 = pass, 1 = soft fail, 2 = hard fail
static int clsSAC(double s) { return (s >= 49 && s <= 51) ? 0 : ((s >= 45 && s <= 55) ? 1 : 2); }
static int clsBIC(double b) { return b <= 0.005 ? 0 : (b <= 0.010 ? 1 : 2); }
static int clsBUC(double u) { const double d = std::fabs(u - 1); return d <= 0.2 ? 0 : (d <= 0.3 ? 1 : 2); }
static bool acceptable(const Quality& q)
{
    const int c[3] = { clsSAC(q.sac), clsBIC(q.bicMean), clsBUC(q.buc) };
    int soft = 0, hard = 0;
    for (int v : c) { if (v == 1) ++soft; if (v == 2) ++hard; }
    return hard == 0 && soft <= 1;
}

// ----------------------------------------------------------------------------
// SAC_stream: protocol of baseline_mod1_metrics.cpp
// One fixed random stream of F frames; in each trial the same offset is
// flipped in every frame; changed share over the whole output.
// ----------------------------------------------------------------------------
static void copyBits(const uint64_t* src, size_t srcPos, uint64_t* dst, int nbits)
{
    const int nw = words(static_cast<size_t>(nbits));
    for (int w = 0; w < nw; ++w) {
        const int cnt = (std::min)(64, nbits - 64 * w);
        dst[w] = getBits(src, srcPos + static_cast<size_t>(nbits), srcPos + 64 * static_cast<size_t>(w), cnt);
    }
}

// prototype: the F frames form ONE chained input (as in the baseline code)
static double streamSacWhole(int N, double r, uint64_t protoSeed, uint64_t seedCfg, int rotMode = 2)
{
    const int F = cfg::STREAM_FRAMES;
    const int NN = N * F;
    ProtoMOD1 p(NN, r, cfg::C, cfg::KB, protoSeed, -1, rotMode, 1);
    std::mt19937_64 rng(seedCfg ^ 0x7777777777777777ULL);
    std::vector<uint64_t> x(p.inWords()), x2(p.inWords()), y(p.outWords()), y2(p.outWords());
    randomFill(x, static_cast<size_t>(NN), rng);
    p.process(x.data(), y.data());
    const int range = (std::min)(N, cfg::STREAM_OFFSET_RANGE);
    double s = 0;
    for (int t = 0; t < cfg::STREAM_TRIALS; ++t) {
        const size_t off = static_cast<size_t>(rng() % static_cast<uint64_t>(range));
        x2 = x;
        for (int f = 0; f < F; ++f) flipBit(x2.data(), static_cast<size_t>(f) * N + off);
        p.process(x2.data(), y2.data());
        s += static_cast<double>(hamming(y.data(), y2.data(), p.outWords())) / p.outBits();
    }
    return 100.0 * s / cfg::STREAM_TRIALS;
}

// variants: each frame is hashed independently (their architecture)
static double streamSacFrames(Hasher& h, uint64_t seedCfg)
{
    const int F = cfg::STREAM_FRAMES;
    const int N = h.inBits(), M = h.outBits();
    const size_t NN = static_cast<size_t>(N) * F;
    std::mt19937_64 rng(seedCfg ^ 0x7777777777777777ULL);
    std::vector<uint64_t> X(words(NN));
    randomFill(X, NN, rng);
    std::vector<uint64_t> fx(h.inWords()), y(h.outWords()), y2(h.outWords());
    std::vector<std::vector<uint64_t>> base(F);
    for (int f = 0; f < F; ++f) {
        copyBits(X.data(), static_cast<size_t>(f) * N, fx.data(), N);
        h.process(fx.data(), y.data());
        base[f] = y;
    }
    const int range = (std::min)(N, cfg::STREAM_OFFSET_RANGE);
    double s = 0;
    for (int t = 0; t < cfg::STREAM_TRIALS; ++t) {
        const size_t off = static_cast<size_t>(rng() % static_cast<uint64_t>(range));
        long long d = 0;
        for (int f = 0; f < F; ++f) {
            copyBits(X.data(), static_cast<size_t>(f) * N, fx.data(), N);
            flipBit(fx.data(), off);
            h.process(fx.data(), y2.data());
            d += hamming(base[f].data(), y2.data(), h.outWords());
        }
        s += static_cast<double>(d) / (static_cast<double>(M) * F);
    }
    return 100.0 * s / cfg::STREAM_TRIALS;
}

static int clsSAC(double s);
static int clsBIC(double b);
static int clsBUC(double u);
static bool acceptable(const Quality& q);

// ----------------------------------------------------------------------------
// Table 1: 27 variants of the new grid (Lambda x Pi x Theta, Gamma fixed),
// unified metrics, averaged over 16 pairs (N, r); returns the two fastest
// acceptable variants as {lam, pi, th}
// ----------------------------------------------------------------------------
struct Spec { int lam, pi, th; };

static uint64_t cfgSeed(int N, double r)
{
    return cfg::SEED_INPUT ^ (static_cast<uint64_t>(N) * 0x9E3779B97F4A7C15ULL)
        ^ static_cast<uint64_t>(std::llround(r * 1e6));
}
static uint64_t varSeed(int N, int ri)
{
    return cfg::SEED_VAR ^ static_cast<uint64_t>(N) ^ (static_cast<uint64_t>(ri) << 32);
}

static std::vector<Spec> runSweepGrid(unsigned long long& checksum)
{
    std::vector<Spec> grid;
    for (int L : cfg::GRID_L) for (int P : cfg::GRID_P) for (int Mx : cfg::GRID_M) grid.push_back({ L, P, Mx });
    const int G = static_cast<int>(grid.size());
    std::cout << "\n=== Sweep: " << G << " variants x 16 pairs, T=" << cfg::T_ITER << ", Gamma_" << cfg::GRID_GAMMA << " ===\n"
        << "Samples: SAC=" << cfg::SW_SAC << ", BIC=" << cfg::SW_BIC << ", BUC=" << cfg::SW_BUC
        << ", timing reps=" << cfg::SW_TIME_REPS << " (interleaved)\n";

    struct Acc { double sac = 0, sacMin = 100, bic = 0, bicMax = 0, buc = 0, sumT = 0, sumN = 0; int pairsOk = 0; };
    std::vector<Acc> acc(G);
    std::vector<std::string> nm(G);
    std::ofstream raw("sweep27_432.csv");
    raw << "variant,N,r,M,sac,bic_mean,bic_max,buc,t_med_us,speed_mbps,acceptable\n";
    const Samples ns{ cfg::SW_SAC, 0, cfg::SW_BIC, cfg::SW_BUC };

    int pairNo = 0;
    for (int ni = 0; ni < 4; ++ni)
        for (int ri = 0; ri < 4; ++ri) {
            const int N = cfg::NS[ni];
            const double r = cfg::RS[ri];
            const uint64_t seedCfg = cfgSeed(N, r);
            std::vector<std::unique_ptr<Hasher>> hs;
            for (auto& g : grid)
                hs.emplace_back(new Variant(N, r, cfg::C, cfg::T_ITER, g.lam, g.pi, g.th, cfg::GRID_GAMMA, varSeed(N, ri)));
            std::vector<Quality> q(G);
            for (int k = 0; k < G; ++k) { q[k] = measureQuality(*hs[k], seedCfg, nullptr, ns); nm[k] = hs[k]->name; }
            std::vector<Hasher*> rawp;
            for (auto& p : hs) rawp.push_back(p.get());
            const std::vector<Timing> t = measureTiming(rawp, seedCfg, checksum, cfg::SW_TIME_REPS);
            for (int k = 0; k < G; ++k) {
                acc[k].sac += q[k].sac / 16.0;
                acc[k].sacMin = (std::min)(acc[k].sacMin, q[k].sac);
                acc[k].bic += q[k].bicMean / 16.0;
                acc[k].bicMax += q[k].bicMax / 16.0;
                acc[k].buc += q[k].buc / 16.0;
                acc[k].sumT += t[k].tMed;
                acc[k].sumN += N;
                if (acceptable(q[k])) ++acc[k].pairsOk;
                raw << nm[k] << ',' << N << ',' << r << ',' << hs[k]->outBits() << ','
                    << std::setprecision(6) << q[k].sac << ',' << q[k].bicMean << ',' << q[k].bicMax << ','
                    << q[k].buc << ',' << t[k].tMed * 1e6 << ',' << N / t[k].tMed / 1e6 << ','
                    << (acceptable(q[k]) ? 1 : 0) << '\n';
            }
            std::cout << "  pair " << ++pairNo << "/16 done (N=" << N << ", r=" << r << ")\n";
        }

    std::vector<int> idx(G);
    for (int k = 0; k < G; ++k) idx[k] = k;
    std::sort(idx.begin(), idx.end(), [&](int a, int b) {
        return acc[a].sumN / acc[a].sumT > acc[b].sumN / acc[b].sumT; });

    std::ofstream t1("table1.csv");
    t1 << "rank,variant,sac,sac_min,bic_mean,bic_max,buc,speed_mbps,cls_sac,cls_bic,cls_buc,pairs_ok,acceptable\n";
    const char* cl[3] = { "pass", "soft", "hard" };
    std::cout << "\n=== Table 1: new grid, means over 16 pairs, sorted by speed ===\n"
        << " #  variant        SAC,%  SACmin  BICmean   BUC   speed,Mbit/s   SAC  BIC  BUC  pairs+  verdict\n";
    std::vector<Spec> top;
    for (int pos = 0; pos < G; ++pos) {
        const int k = idx[pos];
        Quality qq; qq.sac = acc[k].sac; qq.bicMean = acc[k].bic; qq.buc = acc[k].buc;
        const bool ok = acceptable(qq) && acc[k].pairsOk == 16;
        const double v = acc[k].sumN / acc[k].sumT / 1e6;
        if (ok) top.push_back(grid[k]);
        std::cout << std::setw(2) << pos + 1 << "  " << std::left << std::setw(12) << nm[k] << std::right
            << std::fixed << std::setprecision(2) << std::setw(8) << acc[k].sac << std::setw(8) << acc[k].sacMin
            << std::setprecision(5) << std::setw(9) << acc[k].bic
            << std::setprecision(3) << std::setw(7) << acc[k].buc
            << std::setprecision(2) << std::setw(14) << v
            << "   " << std::setw(4) << cl[clsSAC(acc[k].sac)] << " " << std::setw(4) << cl[clsBIC(acc[k].bic)]
            << " " << std::setw(4) << cl[clsBUC(acc[k].buc)] << std::setw(7) << acc[k].pairsOk
            << "    " << (ok ? "+" : "-") << '\n';
        t1 << pos + 1 << ',' << nm[k] << ',' << std::setprecision(6) << acc[k].sac << ',' << acc[k].sacMin << ','
            << acc[k].bic << ',' << acc[k].bicMax << ',' << acc[k].buc << ',' << v << ','
            << cl[clsSAC(acc[k].sac)] << ',' << cl[clsBIC(acc[k].bic)] << ',' << cl[clsBUC(acc[k].buc)] << ','
            << acc[k].pairsOk << ',' << (ok ? 1 : 0) << '\n';
    }
    std::cout << "(verdict +: acceptable on the means AND in all 16 pairs)\nAcceptable at T=3 (" << top.size() << "): ";
    for (auto& t : top) std::cout << vname(t.lam, t.pi, t.th) << " ";
    std::cout << "\n";
    return top;
}

// ----------------------------------------------------------------------------
// Minimal number of iterations T for a selected variant: the smallest T at
// which the variant is acceptable in all 16 pairs (criteria fixed in advance)
// ----------------------------------------------------------------------------
static int minimalT(const Spec& sp)
{
    const Samples ns{ cfg::N_SAC, 0, cfg::N_BIC, cfg::N_BUC };
    int chosen = cfg::T_ITER;
    for (int T = 1; T <= cfg::T_STUDY_MAX; ++T) {
        int okPairs = 0;
        double sac = 0, sacMin = 100, buc = 0;
        for (int ni = 0; ni < 4; ++ni)
            for (int ri = 0; ri < 4; ++ri) {
                const int N = cfg::NS[ni];
                const double r = cfg::RS[ri];
                Variant v(N, r, cfg::C, T, sp.lam, sp.pi, sp.th, cfg::GRID_GAMMA, varSeed(N, ri));
                const Quality q = measureQuality(v, cfgSeed(N, r), nullptr, ns);
                if (acceptable(q)) ++okPairs;
                sac += q.sac / 16; sacMin = (std::min)(sacMin, q.sac); buc += q.buc / 16;
            }
        std::cout << "  " << vname(sp.lam, sp.pi, sp.th) << "  T=" << T
            << "  SAC=" << std::fixed << std::setprecision(2) << sac << " (min " << sacMin << ")"
            << "  BUC=" << std::setprecision(3) << buc
            << "  pairs+ " << okPairs << "/16\n";
        if (okPairs == 16) { chosen = T; break; }
    }
    return chosen;
}

// ----------------------------------------------------------------------------
// Speed of all acceptable variants at their own minimal T: for each pair (N, r)
// the batches of all variants are interleaved (as in Table 1); v = sumN / sumT
// ----------------------------------------------------------------------------
static std::vector<double> speedAtMinimalT(const std::vector<Spec>& sp, const std::vector<int>& T,
    unsigned long long& checksum)
{
    std::vector<double> sumT(sp.size(), 0.0);
    double sumN = 0;
    for (int ni = 0; ni < 4; ++ni)
        for (int ri = 0; ri < 4; ++ri) {
            const int N = cfg::NS[ni];
            const double r = cfg::RS[ri];
            std::vector<std::unique_ptr<Variant>> vs;
            std::vector<Hasher*> raw;
            for (size_t k = 0; k < sp.size(); ++k) {
                vs.emplace_back(new Variant(N, r, cfg::C, T[k], sp[k].lam, sp[k].pi, sp[k].th, cfg::GRID_GAMMA, varSeed(N, ri)));
                raw.push_back(vs.back().get());
            }
            const std::vector<Timing> t = measureTiming(raw, cfgSeed(N, r), checksum, cfg::SW_TIME_REPS);
            for (size_t k = 0; k < sp.size(); ++k) sumT[k] += t[k].tMed;
            sumN += N;
        }
    std::vector<double> v(sp.size());
    for (size_t k = 0; k < sp.size(); ++k) v[k] = sumN / sumT[k] / 1e6;
    return v;
}

// ----------------------------------------------------------------------------
// Original configuration of [18] (K = 256, C = 10, r = 1/C, key = row parities):
// share of identical keys after flipping two bits of one row of one block,
// without the through shift (rotMode 0) and with it (rotMode 2)
// ----------------------------------------------------------------------------
static void originalCollisionCheck()
{
    std::cout << "\n=== [18] original configuration 256x10, r = 0.1: identical keys after 2 flips in one row ===\n";
    for (int mode : { 0, 2 })
        for (int N : { 2560, 10240, 25600 }) {
            ProtoMOD1 p(N, 0.1, 10, 256, cfg::SEED_PROTO, N / 10, mode, 1);
            std::mt19937_64 rng(77);
            std::vector<uint64_t> x(p.inWords()), x2, y(p.outWords()), y2(p.outWords());
            int same = 0;
            const int T = 2000;
            for (int t = 0; t < T; ++t) {
                randomFill(x, static_cast<size_t>(N), rng);
                const size_t c = static_cast<size_t>(rng() % static_cast<uint64_t>(N / 10));
                const int j1 = static_cast<int>(rng() % 10), j2 = (j1 + 1 + static_cast<int>(rng() % 9)) % 10;
                x2 = x;
                flipBit(x2.data(), c * 10 + j1);
                flipBit(x2.data(), c * 10 + j2);
                p.process(x.data(), y.data());
                p.process(x2.data(), y2.data());
                if (hamming(y.data(), y2.data(), p.outWords()) == 0) ++same;
            }
            std::cout << "  " << (mode == 0 ? "without shift" : "with shift   ") << "  N=" << std::setw(6) << N
                << "  blocks m=" << std::setw(2) << p.blocks() << "  identical keys: " << std::fixed
                << std::setprecision(1) << 100.0 * same / T << " %\n";
        }
}

// Positional avalanche: one fixed input bit at floor(alpha*(N-1)), fresh random frames.
// Identical input sequences and positions are used for every method.
static double positionalSAC(Hasher& h, uint64_t seedCfg, double alpha, int trials)
{
    if (trials <= 0) return -1.0;
    const int N = h.inBits(), M = h.outBits();
    const size_t pos = static_cast<size_t>(std::floor(alpha * (N - 1)));
    std::mt19937_64 rng(seedCfg ^ 0xD1B54A32D192ED03ULL);
    std::vector<uint64_t> x(h.inWords()), x2(h.inWords());
    std::vector<uint64_t> y(h.outWords()), y2(h.outWords());
    double sum = 0.0;
    for (int t = 0; t < trials; ++t) {
        randomFill(x, static_cast<size_t>(N), rng);
        x2 = x;
        flipBit(x2.data(), pos);
        h.process(x.data(), y.data());
        h.process(x2.data(), y2.data());
        sum += static_cast<double>(hamming(y.data(), y2.data(), h.outWords())) / M;
    }
    return 100.0 * sum / trials;
}

// Bit-for-bit regression checks against the ORIGINAL butterfly traversal.
// Both implementations use identical initialization and inputs.
static bool verifyOptimizedButterfly()
{
    std::mt19937_64 rng(0x516151615161ULL);
    for (int N : { 1280, 40960, 163840, 655360 }) {
        for (int pi : { 1, 2 }) {
            const uint64_t seed = 0xABCD01234567ULL + static_cast<uint64_t>(N);
            Variant oldV(N, 0.125, 40, 1, 1, pi, 4, 1, seed, false);
            Variant newV(N, 0.125, 40, 1, 1, pi, 4, 1, seed, true);
            std::vector<uint64_t> x(oldV.inWords());
            std::vector<uint64_t> y0(oldV.outWords()), y1(newV.outWords());
            for (int t = 0; t < 6; ++t) {
                randomFill(x, static_cast<size_t>(N), rng);
                oldV.process(x.data(), y0.data());
                newV.process(x.data(), y1.data());
                if (y0 != y1) {
                    std::cerr << "Mismatch: N=" << N << " pi=" << pi << " t=" << t << "\n";
                    return false;
                }
            }
        }
    }
    std::cout << "  optimized butterfly vs original ........ PASS\n";
    return true;
}

// ----------------------------------------------------------------------------
// Block-size experiment: TWO prototype block sizes and THREE proposed variants.
// All use the same input frame N, compression ratio r, initial seeds,
// and per-position SAC sample streams. Gamma_1 retained for comparability;
// no claim is made that this reproduces the truncation proposal in comments.
// ----------------------------------------------------------------------------
static void runBlockComparison(unsigned long long& checksum)
{
    const int protoRows[2] = { cfg::BLOCK_SMALL_ROWS, cfg::BLOCK_LARGE_ROWS };
    const int V = 5;
    const char* labels[V] = {
        "proto_K8_C40_B320", "proto_K32_C40_B1280",
        "L1P1M3_T1", "L1P2M3_T1", "L1P3M2_T3"
    };
    std::cout << "\n=== Block comparison: two prototype blocks and three variants, r="
              << std::fixed << std::setprecision(3) << cfg::SCALE_R << " ===\n";
    std::cout << "Positional SAC trials=" << cfg::SC_POSITIONAL_SAC
              << ", ordinary SAC=" << cfg::SC_SAC
              << ", BIC=" << cfg::SC_BIC << ", BUC=" << cfg::SC_BUC
              << ", timing batches=" << cfg::SC_TIME_REPS << "\n";
    std::ofstream csv("scaling_blocks.csv");
    if (!csv) throw std::runtime_error("cannot open scaling_blocks.csv");
    csv << "method,method_type,block_bits,block_rows,automaton_rounds_per_block,N,M,r,"
           "sac,sac_001,sac_099,bic_mean,bic_max,buc,"
           "t_med_us,t_q1_us,t_q3_us,speed_mbps,"
           "working_memory_bytes,io_buffers_bytes,estimated_total_bytes,"
           "positional_trials,sac_trials,bic_trials,buc_trials\n";
    std::ofstream ab("optimization_speed.csv");
    ab << "N,method,old_us,optimized_us,speedup_old_over_optimized\n";
    const Samples ns{ cfg::SC_SAC, cfg::SC_SAC_LAST, cfg::SC_BIC, cfg::SC_BUC };
    for (int k : cfg::SCALE_K) {
        const int N = cfg::C << k;
        const uint64_t seedCfg = cfgSeed(N, cfg::SCALE_R);
        std::vector<std::unique_ptr<Hasher>> hs;
        for (int p = 0; p < 2; ++p) {
            // Same initialization for the prototypes at each N; each has its own row count.
            hs.emplace_back(new ProtoMOD1(N, cfg::SCALE_R, cfg::C, protoRows[p],
                cfg::SEED_PROTO ^ static_cast<uint64_t>(N), -1, 2, 1));
        }
        const uint64_t seed = varSeed(N, 0);
        hs.emplace_back(new Variant(N, cfg::SCALE_R, cfg::C, 1, 1, 1, 4, cfg::GRID_GAMMA, seed));
        hs.emplace_back(new Variant(N, cfg::SCALE_R, cfg::C, 1, 1, 2, 4, cfg::GRID_GAMMA, seed));
        hs.emplace_back(new Variant(N, cfg::SCALE_R, cfg::C, 3, 1, 3, 5, cfg::GRID_GAMMA, seed));
        if (hs.size() != V) throw std::runtime_error("unexpected method count");
        std::vector<Hasher*> raw;
        for (auto& p : hs) {
            if (p->inBits() != N || p->outBits() != static_cast<int>(std::llround(N * cfg::SCALE_R)))
                throw std::runtime_error("block comparison input/output size mismatch");
            raw.push_back(p.get());
        }
        // Two reference (unoptimized) implementations for an A/B performance
        // comparison in the SAME interleaved timing experiment.
        std::unique_ptr<Variant> old1(new Variant(N, cfg::SCALE_R, cfg::C, 1, 1, 1, 4, cfg::GRID_GAMMA, seed, false));
        std::unique_ptr<Variant> old2(new Variant(N, cfg::SCALE_R, cfg::C, 1, 1, 2, 4, cfg::GRID_GAMMA, seed, false));
        raw.push_back(old1.get());
        raw.push_back(old2.get());
        const auto tm = measureTiming(raw, seedCfg, checksum, cfg::SC_TIME_REPS);
        std::cout << "N=" << N << " M=" << hs[0]->outBits() << "\n";
        for (int i = 0; i < V; ++i) {
            const Quality q = measureQuality(*hs[i], seedCfg, nullptr, ns);
            const double sac001 = positionalSAC(*hs[i], seedCfg, 0.01, cfg::SC_POSITIONAL_SAC);
            const double sac099 = positionalSAC(*hs[i], seedCfg, 0.99, cfg::SC_POSITIONAL_SAC);
            const size_t owned = hs[i]->workingBytes();
            const size_t io = static_cast<size_t>(hs[i]->inWords() + hs[i]->outWords()) * sizeof(uint64_t);
            const int blockBits = (i < 2) ? protoRows[i] * cfg::C : 0;
            const int blockRows = (i < 2) ? protoRows[i] : 0;
            const int tau = (i < 2) ? ceilLog2(static_cast<size_t>(blockBits)) : 0;
            const double speed = N / tm[i].tMed / 1e6;
            std::cout << "  " << std::left << std::setw(23) << labels[i] << std::right
                      << "  SAC01=" << std::fixed << std::setprecision(3) << sac001
                      << " SAC99=" << sac099 << " SAC=" << q.sac
                      << "  t=" << tm[i].tMed * 1e6 << " us"
                      << "  mem~=" << (owned + io) / 1048576.0 << " MiB\n";
            csv << labels[i] << ',' << (i < 2 ? "prototype" : "variant") << ','
                << blockBits << ',' << blockRows << ',' << tau << ','
                << N << ',' << hs[i]->outBits() << ',' << cfg::SCALE_R << ','
                << std::setprecision(9) << q.sac << ',' << sac001 << ',' << sac099 << ','
                << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                << tm[i].tMed * 1e6 << ',' << tm[i].tQ1 * 1e6 << ',' << tm[i].tQ3 * 1e6 << ','
                << speed << ',' << owned << ',' << io << ',' << owned + io << ','
                << cfg::SC_POSITIONAL_SAC << ',' << cfg::SC_SAC << ',' << cfg::SC_BIC << ',' << cfg::SC_BUC << '\n';
        }
        for (int z = 0; z < 2; ++z) {
            const int fast = 2 + z, old = 5 + z;
            ab << N << ',' << labels[fast] << ',' << tm[old].tMed * 1e6
               << ',' << tm[fast].tMed * 1e6 << ',' << tm[old].tMed / tm[fast].tMed << '\n';
        }
        ab.flush();
        csv.flush();
    }
    std::cout << "Saved scaling_blocks.csv and optimization_speed.csv\n";
}

// ----------------------------------------------------------------------------
// NIST input files
// ----------------------------------------------------------------------------
static void writeNist(Hasher& h, const std::string& file)
{
    std::mt19937_64 rng(cfg::SEED_INPUT ^ 0x6666666666666666ULL);
    std::vector<uint64_t> x(h.inWords()), y(h.outWords());
    std::vector<unsigned char> bytes;
    bytes.reserve(static_cast<size_t>(cfg::NIST_RUNS) * h.outBits() / 8 + 1);
    unsigned char cur = 0;
    int nbit = 0;
    for (int run = 0; run < cfg::NIST_RUNS; ++run) {
        randomFill(x, static_cast<size_t>(h.inBits()), rng);
        h.process(x.data(), y.data());
        for (int i = 0; i < h.outBits(); ++i) {
            cur = static_cast<unsigned char>((cur << 1) | (getBit(y.data(), static_cast<size_t>(i)) ? 1 : 0));
            if (++nbit == 8) { bytes.push_back(cur); cur = 0; nbit = 0; }
        }
    }
    if (nbit) bytes.push_back(static_cast<unsigned char>(cur << (8 - nbit)));
    std::ofstream f(file, std::ios::binary);
    f.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    std::cout << "  " << file << ": " << bytes.size() * 8 << " bits\n";
}

// ----------------------------------------------------------------------------
// main
// ----------------------------------------------------------------------------
static void quickSpeedCheck()
{
    unsigned long long checksum = 0;
    std::cout << "\nA/B quick speed check (same binary, interleaved):\n";
    for (int N : { 655360, 10485760 }) {
        const uint64_t seed = varSeed(N, 0);
        const double r = 0.125;
        ProtoMOD1 p320(N, r, 40, 8, cfg::SEED_PROTO ^ static_cast<uint64_t>(N));
        ProtoMOD1 p1280(N, r, 40, 32, cfg::SEED_PROTO ^ static_cast<uint64_t>(N));
        Variant fast1(N, r, 40, 1, 1, 1, 4, 1, seed, true);
        Variant fast2(N, r, 40, 1, 1, 2, 4, 1, seed, true);
        Variant slow1(N, r, 40, 1, 1, 1, 4, 1, seed, false);
        Variant slow2(N, r, 40, 1, 1, 2, 4, 1, seed, false);
        std::vector<Hasher*> hs{ &p320, &p1280, &fast1, &fast2, &slow1, &slow2 };
        auto t = measureTiming(hs, cfgSeed(N, r), checksum, 7);
        std::cout << "N=" << N << " us: proto320=" << t[0].tMed * 1e6
                  << " proto1280=" << t[1].tMed * 1e6
                  << " fast1=" << t[2].tMed * 1e6 << " fast2=" << t[3].tMed * 1e6
                  << " old1=" << t[4].tMed * 1e6 << " old2=" << t[5].tMed * 1e6 << "\n";
    }
    std::cout << "checksum=" << checksum << "\n";
}

struct Row {
    int N; double r; int M;
    std::vector<Quality> q;
    std::vector<Timing> t;
};


// ============================================================================
// v11: supplementary long-frame table and counter-based NIST sequences.
// The four methods in Table 6 are evaluated at the EXACT two requested sizes.
// ============================================================================
static void incrementPackedCounter(std::vector<uint64_t>& x, int nbits)
{
    for (size_t i = 0; i < x.size(); ++i) {
        ++x[i];
        if (x[i] != 0) break; // propagate carry across 64-bit words
    }
    if (nbits % 64) x.back() &= maskN(nbits % 64);
}

static void writeNistCounter(Hasher& h, const std::string& filename, int frames)
{
    std::mt19937_64 rng(cfg::SEED_INPUT ^ 0x6666666666666666ULL);
    std::vector<uint64_t> x(h.inWords()), y(h.outWords());
    randomFill(x, static_cast<size_t>(h.inBits()), rng); // random SEED only ONCE
    std::ofstream f(filename.c_str(), std::ios::binary);
    if (!f) throw std::runtime_error("cannot write " + filename);
    unsigned char cur = 0;
    int packed = 0;
    for (int k = 0; k < frames; ++k) {
        h.process(x.data(), y.data());
        for (int j = 0; j < h.outBits(); ++j) {
            cur = static_cast<unsigned char>((cur << 1) | (getBit(y.data(), static_cast<size_t>(j)) ? 1 : 0));
            if (++packed == 8) { f.put(static_cast<char>(cur)); cur = 0; packed = 0; }
        }
        incrementPackedCounter(x, h.inBits()); // x_(k+1) = x_k + 1 (mod 2^N)
    }
    if (packed) f.put(static_cast<char>(cur << (8 - packed)));
    if (!f) throw std::runtime_error("write failure: " + filename);
    std::cout << filename << ": " << static_cast<unsigned long long>(frames) * h.outBits() << " bits\n";
}

static void runCounterNist()
{
    const int N = cfg::NIST_N, C = cfg::C;
    const double r = cfg::NIST_R;
    const int frames = cfg::NIST_RUNS;
    // Keep the SAME public initializations across methods and runs.
    ProtoMOD1 p320(N, r, C, cfg::BLOCK_SMALL_ROWS, cfg::SEED_PROTO ^ static_cast<uint64_t>(N));
    ProtoMOD1 p1280(N, r, C, cfg::BLOCK_LARGE_ROWS, cfg::SEED_PROTO ^ static_cast<uint64_t>(N));
    const uint64_t seed = varSeed(N, 0);
    Variant v113(N, r, C, 1, 1, 1, 4, 1, seed);
    Variant v123(N, r, C, 1, 1, 2, 4, 1, seed);
    writeNistCounter(p320, "nist_counter_proto_320.bin", frames);
    writeNistCounter(p1280, "nist_counter_proto_1280.bin", frames);
    writeNistCounter(v113, "nist_counter_113.bin", frames);
    writeNistCounter(v123, "nist_counter_123.bin", frames);
    std::ofstream meta("nist_counter_parameters.csv");
    meta << "N,r,frames,bits_per_file,source,increment,byte_order\n";
    meta << N << ',' << r << ',' << frames << ',' << static_cast<long long>(frames) * v113.outBits()
         << ",one_random_seed_per_method,integer_plus_one_with_carry,MSB_first_output_bits\n";
    std::cout << "NIST input files created. Run the NIST STS separately to obtain pass/fail results.\n";
}

static double globalSacOnly(Hasher& h, uint64_t seedCfg, int trials)
{
    const int N=h.inBits(), M=h.outBits();
    std::mt19937_64 rng(seedCfg ^ 0x1111111111111111ULL);
    std::vector<uint64_t> x(h.inWords()), x2(h.inWords());
    std::vector<uint64_t> y(h.outWords()), y2(h.outWords());
    double sum = 0;
    for (int k=0;k<trials;++k) {
        randomFill(x, static_cast<size_t>(N), rng);
        const size_t pos=static_cast<size_t>(rng() % static_cast<uint64_t>(N));
        x2=x; flipBit(x2.data(),pos);
        h.process(x.data(),y.data());
        h.process(x2.data(),y2.data());
        sum += static_cast<double>(hamming(y.data(),y2.data(),h.outWords()))/M;
    }
    return 100.0*sum/trials;
}

// Large frames: avoid 20 warm-ups and >=20 repetitions per timing batch.
static std::vector<Timing> measureTimingLong(std::vector<Hasher*>& hs, uint64_t seedCfg,
                                             unsigned long long& checksum, int reps)
{
    using Clock = std::chrono::steady_clock;
    std::mt19937_64 rng(seedCfg ^ 0x5555555555555555ULL);
    std::vector<uint64_t> x(hs[0]->inWords());
    randomFill(x, static_cast<size_t>(hs[0]->inBits()), rng);
    std::vector<std::vector<uint64_t>> ys(hs.size());
    std::vector<std::vector<double>> ts(hs.size());
    for (size_t k=0;k<hs.size();++k) {
        ys[k].resize(hs[k]->outWords());
        hs[k]->process(x.data(),ys[k].data());
    }
    for(int rep=0;rep<reps;++rep) {
        for(size_t order=0;order<hs.size();++order) {
            size_t k=(order+rep)%hs.size();
            const auto start=Clock::now();
            hs[k]->process(x.data(),ys[k].data());
            const auto end=Clock::now();
            checksum ^= ys[k][0] + static_cast<unsigned long long>(rep);
            ts[k].push_back(std::chrono::duration<double>(end-start).count());
        }
    }
    std::vector<Timing> res(hs.size());
    for(size_t k=0;k<hs.size();++k) {
        res[k].tMed=quantile(ts[k],.5);
        res[k].tQ1=quantile(ts[k],.25);
        res[k].tQ3=quantile(ts[k],.75);
    }
    return res;
}

static void runLongTable(int positionTrials, int sacTrials, int timeReps)
{
    if (positionTrials < 1 || sacTrials < 1 || timeReps < 1)
        throw std::runtime_error("trial counts must be >= 1");
    const int Ns[2] = { 41943040, 167772160 };
    const double r = cfg::SCALE_R;
    std::ofstream csv("table6_extra_rows.csv");
    csv << "N,method,SAC_percent,SAC_001_percent,SAC_099_percent,t_med_us,"
           "position_trials,sac_trials,block_bits\n";
    unsigned long long checksum = 0;
    for (int N : Ns) {
        std::cout << "Long frame N=" << N << "\n";
        const uint64_t seed = varSeed(N, 0);
        std::vector<std::unique_ptr<Hasher>> hs;
        hs.emplace_back(new ProtoMOD1(N, r, 40, 8, cfg::SEED_PROTO ^ static_cast<uint64_t>(N)));
        hs.emplace_back(new ProtoMOD1(N, r, 40, 32, cfg::SEED_PROTO ^ static_cast<uint64_t>(N)));
        hs.emplace_back(new Variant(N, r, 40, 1, 1, 1, 4, 1, seed));
        hs.emplace_back(new Variant(N, r, 40, 1, 1, 2, 4, 1, seed));
        const char* names[] = { "Izv_320", "Izv_1280", "Var_113", "Var_123" };
        std::vector<Hasher*> raw;
        for (auto& h : hs) raw.push_back(h.get());
        const auto timing = measureTimingLong(raw, cfgSeed(N, r), checksum, timeReps);
        for (int i = 0; i < 4; ++i) {
            // Lightweight SAC-only routine: avoid BIC/BUC at very large N.
            const double allSAC = globalSacOnly(*hs[i], cfgSeed(N, r), sacTrials);
            const double s1 = positionalSAC(*hs[i], cfgSeed(N, r), 0.01, positionTrials);
            const double s99 = positionalSAC(*hs[i], cfgSeed(N, r), 0.99, positionTrials);
            csv << N << ',' << names[i] << ',' << std::setprecision(9)
                << allSAC << ',' << s1 << ',' << s99 << ',' << timing[i].tMed * 1e6 << ','
                << positionTrials << ',' << sacTrials << ',' << (i==0?320:(i==1?1280:0)) << '\n';
            csv.flush();
            std::cout << "  " << names[i] << " SAC=" << allSAC << " SAC01=" << s1
                      << " SAC99=" << s99 << "\n";
        }
    }
    std::cout << "Saved table6_extra_rows.csv\n";
}

static void runSacStudy()
{
    const int Ns[2] = { 40960, 655360 };
    const int samples[2] = { 50000, 10000 };
    std::ofstream csv("sac_study.csv");
    csv << "N,method,alpha,trials,SAC_percent\n";
    for (int ix = 0; ix < 2; ++ix) {
        int N = Ns[ix];
        const uint64_t seed = varSeed(N, 0);
        Variant a(N, cfg::SCALE_R, 40, 1, 1, 1, 4, 1, seed);
        Variant b(N, cfg::SCALE_R, 40, 1, 1, 2, 4, 1, seed);
        for (int j = 0; j < 2; ++j) {
            Hasher& h = j == 0 ? static_cast<Hasher&>(a) : static_cast<Hasher&>(b);
            for (double alpha : {0.01, 0.99}) {
                const double v = positionalSAC(h, cfgSeed(N, cfg::SCALE_R), alpha, samples[ix]);
                csv << N << ',' << (j==0?"113":"123") << ',' << alpha << ',' << samples[ix] << ','
                    << std::setprecision(9) << v << '\n';
                csv.flush();
                std::cout << "SAC: N=" << N << " variant=" << (j==0?"113":"123")
                          << " alpha=" << alpha << " SAC=" << v << "\n";
            }
        }
    }
}

int main(int argc, char** argv)
{
    try {
#ifdef _DEBUG
        std::cout << "WARNING: Debug build. Timings are meaningless - switch to Release | x64.\n\n";
#endif
#if defined(_MSC_FULL_VER)
        std::cout << "Compiler: MSVC " << _MSC_FULL_VER;
#elif defined(__clang__)
        std::cout << "Compiler: clang " << __clang_major__ << "." << __clang_minor__;
#elif defined(__GNUC__)
        std::cout << "Compiler: GCC " << __GNUC__ << "." << __GNUC_MINOR__;
#else
        std::cout << "Compiler: unknown";
#endif
        std::cout << ", " << sizeof(void*) * 8 << "-bit build\n";
        std::cout << "Self-test:\n";
        if (!selfTest()) { std::cerr << "Self-test FAILED, stopping.\n"; return 1; }
        if (!verifyOptimizedButterfly()) { std::cerr << "Butterfly regression FAILED.\n"; return 2; }
        if (argc > 1 && std::string(argv[1]) == "--table6-long") {
            const int positional = argc > 2 ? std::stoi(argv[2]) : 100;
            const int global = argc > 3 ? std::stoi(argv[3]) : 100;
            runLongTable(positional, global, 5);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--nist-counter") { runCounterNist(); return 0; }
        if (argc > 1 && std::string(argv[1]) == "--sac-study") { runSacStudy(); return 0; }
        if (argc > 1 && std::string(argv[1]) == "--verify") return 0;
        if (argc > 1 && std::string(argv[1]) == "--speed-check") { quickSpeedCheck(); return 0; }
        unsigned long long checksum = 0;
        if (cfg::RUN_BLOCK_COMPARISON_ONLY) {
            runBlockComparison(checksum);
            std::cout << "checksum " << checksum << "\n";
            return 0;
        }
        originalCollisionCheck();
        std::vector<Spec> top = { {1,1,4}, {1,2,4} };     // L1P1M3, L1P2M3: selected by the full run
        if (cfg::RUN_SWEEP27) {
            std::vector<Spec> t = runSweepGrid(checksum);
            if (!t.empty()) top = t;
        }
        std::vector<int> topT(top.size(), cfg::T_ITER);
        if (cfg::RUN_T_STUDY) {
            // Every variant acceptable at T = 3 gets its minimal T (1..3); the variants are then
            // ranked by speed at their own minimal T and the two fastest are selected.
            // (Ranking at a common T = 3 would penalize variants that need fewer rounds.)
            std::cout << "\n=== Minimal T for every acceptable variant (butterfly stages per iteration = ceil(lg/T) + "
                << cfg::BFLY_K_EXTRA << ") ===\n";
            for (size_t k = 0; k < top.size(); ++k) topT[k] = minimalT(top[k]);
            const std::vector<double> sp = speedAtMinimalT(top, topT, checksum);
            std::vector<size_t> order(top.size());
            for (size_t k = 0; k < order.size(); ++k) order[k] = k;
            std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return sp[a] > sp[b]; });
            std::cout << "\n=== Acceptable variants ranked by speed at their minimal T (interleaved timing, "
                << cfg::SW_TIME_REPS << " batches) ===\n";
            for (size_t q = 0; q < order.size(); ++q) {
                const size_t k = order[q];
                std::cout << std::setw(3) << q + 1 << "  " << vname(top[k].lam, top[k].pi, top[k].th)
                    << "  T=" << topT[k] << "  speed=" << std::fixed << std::setprecision(1) << sp[k] << " Mbit/s\n";
            }
            std::vector<Spec> t2; std::vector<int> tt2;
            for (size_t q = 0; q < order.size() && q < 2; ++q) { t2.push_back(top[order[q]]); tt2.push_back(topT[order[q]]); }
            top = t2; topT = tt2;
        }
        else if (top.size() > 2) { top.resize(2); topT.resize(2); }
        else if (!cfg::RUN_SWEEP27) { for (auto& x : topT) x = 1; }   // both selected variants need T = 1
        std::cout << "Selected: ";
        for (size_t k = 0; k < top.size(); ++k) std::cout << vname(top[k].lam, top[k].pi, top[k].th) << "_T" << topT[k] << " ";
        std::cout << "\n";
        if (!cfg::RUN_COMPARE) { std::cout << "checksum " << checksum << "\n"; return 0; }

        std::vector<std::string> names = { "proto_MOD1" };
        for (size_t k = 0; k < top.size(); ++k) {
            std::ostringstream os;
            os << vname(top[k].lam, top[k].pi, top[k].th) << "_T" << topT[k];
            names.push_back(os.str());
        }
        names.push_back("proto_noshift");   // [18] without the through shift (rotMode 0)
        const size_t H = names.size();

        std::cout << "\nPrototype: block " << cfg::KB << "x" << cfg::C << ", tau="
            << ceilLog2(static_cast<size_t>(cfg::KB) * cfg::C) << ", MOD1, Gamma_1 compression\n"
            << "Variants : C=" << cfg::C << ", Gamma_" << cfg::GRID_GAMMA << ", T as selected above\n"
            << "Samples  : SAC=" << cfg::N_SAC << ", SAC_last=" << cfg::N_SAC_LAST
            << ", BIC=" << cfg::N_BIC << ", BUC=" << cfg::N_BUC
            << ", timing reps=" << cfg::TIME_REPS
            << ", SAC_stream: " << cfg::STREAM_FRAMES << " frames x " << cfg::STREAM_TRIALS << " trials\n\n";

        std::ofstream csv("compare_16.csv");
        csv << "method,N,r,M,sac,sac_std,sac_last,sac_stream,coll2,bic_p,bic_mean,bic_max,buc,"
            "t_med_us,t_min_us,t_q1_us,t_q3_us,speed_mbps,acceptable\n";

        std::vector<Row> rows;
        for (int ni = 0; ni < 4; ++ni)
            for (int ri = 0; ri < 4; ++ri) {
                const int N = cfg::NS[ni];
                const double r = cfg::RS[ri];
                const uint64_t seedCfg = cfg::SEED_INPUT ^ (static_cast<uint64_t>(N) * 0x9E3779B97F4A7C15ULL)
                    ^ static_cast<uint64_t>(std::llround(r * 1e6));

                std::vector<std::unique_ptr<Hasher>> hs;
                const uint64_t protoSeed = cfg::SEED_PROTO ^ static_cast<uint64_t>(N) ^ (static_cast<uint64_t>(ri) << 32);
                std::unique_ptr<ProtoMOD1> pp(new ProtoMOD1(N, r, cfg::C, cfg::KB, protoSeed));
                const LastBlock lb{ pp->blockRows(), cfg::C, pp->blocks(), pp->rowLen(), pp->layout() };
                hs.emplace_back(std::move(pp));
                for (size_t k = 0; k < top.size(); ++k)
                    hs.emplace_back(new Variant(N, r, cfg::C, topT[k], top[k].lam, top[k].pi, top[k].th,
                        cfg::GRID_GAMMA, varSeed(N, ri)));
                hs.emplace_back(new ProtoMOD1(N, r, cfg::C, cfg::KB, protoSeed, -1, 0, 1));
                hs.back()->name = "proto_noshift";

                Row row;
                row.N = N; row.r = r; row.M = hs[0]->outBits();
                for (size_t k = 1; k < H; ++k)
                    if (hs[k]->outBits() != row.M) throw std::runtime_error("output length mismatch");

                Samples ns{ cfg::N_SAC, cfg::N_SAC_LAST, cfg::N_BIC, cfg::N_BUC };
                for (size_t k = 0; k < H; ++k) row.q.push_back(measureQuality(*hs[k], seedCfg, &lb, ns));
                row.q[0].sacStream = streamSacWhole(N, r, protoSeed, seedCfg);
                for (size_t k = 1; k + 1 < H; ++k) row.q[k].sacStream = streamSacFrames(*hs[k], seedCfg);
                row.q[H - 1].sacStream = streamSacWhole(N, r, protoSeed, seedCfg, 0);
                std::vector<Hasher*> raw;
                for (auto& p : hs) raw.push_back(p.get());
                row.t = measureTiming(raw, seedCfg, checksum);

                std::cout << "N=" << std::setw(5) << N << " r=" << std::fixed << std::setprecision(3) << r
                    << " M=" << std::setw(4) << row.M << " (prototype blocks: " << lb.m << ")\n";
                for (size_t k = 0; k < H; ++k) {
                    const Quality& q = row.q[k];
                    const Timing& t = row.t[k];
                    const double v = N / t.tMed / 1e6;
                    std::cout << "  " << std::left << std::setw(11) << names[k] << std::right
                        << " SAC=" << std::setprecision(2) << std::setw(6) << q.sac
                        << " last=" << std::setw(6) << q.sacLast
                        << " stream=" << std::setw(6) << q.sacStream
                        << " coll=" << std::setw(5) << std::setprecision(1) << q.coll2 << std::setprecision(2)
                        << "  BICmean=" << std::setprecision(4) << q.bicMean
                        << " max=" << q.bicMax
                        << "  BUC=" << std::setprecision(3) << q.buc
                        << "  t=" << std::setprecision(2) << std::setw(8) << t.tMed * 1e6 << " us"
                        << "  v=" << std::setw(8) << v << " Mbit/s"
                        << (acceptable(q) ? "  +" : "  -") << "\n";
                    csv << names[k] << ',' << N << ',' << r << ',' << row.M << ','
                        << std::setprecision(6) << q.sac << ',' << q.sacStd << ',' << q.sacLast << ',' << q.sacStream << ',' << q.coll2 << ','
                        << q.bicP << ',' << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                        << t.tMed * 1e6 << ',' << t.tMin * 1e6 << ',' << t.tQ1 * 1e6 << ',' << t.tQ3 * 1e6 << ','
                        << v << ',' << (acceptable(q) ? 1 : 0) << '\n';
                }
                rows.push_back(row);
            }

        // ---------------- Table 2 ----------------
        std::cout << "\n=== Table 2: means over 16 pairs (N, r) ===\n";
        std::ofstream t2("table2.csv");
        t2 << "metric";
        for (auto& n : names) t2 << ',' << n;
        t2 << '\n';
        std::vector<double> mSac(H, 0), mSacLast(H, 0), mSacStream(H, 0), mBic(H, 0), mBicMax(H, 0), mBuc(H, 0),
            sumT(H, 0), sumN(H, 0), mColl(H, 0);
        std::vector<int> nAcc(H, 0);
        for (auto& row : rows)
            for (size_t k = 0; k < H; ++k) {
                mSac[k] += row.q[k].sac / rows.size();
                mSacLast[k] += row.q[k].sacLast / rows.size();
                mSacStream[k] += row.q[k].sacStream / rows.size();
                mColl[k] += row.q[k].coll2 / rows.size();
                mBic[k] += row.q[k].bicMean / rows.size();
                mBicMax[k] += row.q[k].bicMax / rows.size();
                mBuc[k] += row.q[k].buc / rows.size();
                sumT[k] += row.t[k].tMed;
                sumN[k] += row.N;
                if (acceptable(row.q[k])) ++nAcc[k];
            }
        auto line = [&](const std::string& label, const std::vector<double>& v, int prec) {
            std::cout << std::left << std::setw(30) << label << std::right;
            t2 << label;
            for (size_t k = 0; k < H; ++k) {
                std::cout << std::setw(14) << std::fixed << std::setprecision(prec) << v[k];
                t2 << ',' << std::setprecision(8) << v[k];
            }
            std::cout << '\n';
            t2 << '\n';
            };
        std::cout << std::left << std::setw(30) << "" << std::right;
        for (auto& n : names) std::cout << std::setw(14) << n;
        std::cout << '\n';
        line("SAC, % (strict, one bit)", mSac, 3);
        line("SAC last block, %", mSacLast, 3);
        line("SAC_stream, % (300 frames)", mSacStream, 3);
        line("BIC mean |rho|", mBic, 5);
        line("BIC max |rho|", mBicMax, 5);
        line("BUC chi2/df", mBuc, 3);
        std::vector<double> sumTus(H), vbar(H), acc(H);
        for (size_t k = 0; k < H; ++k) {
            sumTus[k] = sumT[k] * 1e6;
            vbar[k] = sumN[k] / sumT[k] / 1e6;
            acc[k] = nAcc[k];
        }
        line("Sum of t over 16 pairs, us", sumTus, 2);
        line("Mean speed sumN/sumT, Mbit/s", vbar, 2);
        line("Pairs acceptable (+) of 16", acc, 0);

        // ---------------- Table 3 ----------------
        std::cout << "\n=== Table 3: speed v = N/t, Mbit/s (median of " << cfg::TIME_REPS << " batches) ===\n";
        std::ofstream t3("table3.csv");
        t3 << "N,r,M";
        for (auto& n : names) t3 << ",v_" << n << ",relIQR_" << n;
        t3 << ",fastest,ratio_fastest_to_second,clear_win\n";
        std::cout << std::setw(6) << "N" << std::setw(7) << "r" << std::setw(6) << "M";
        for (auto& n : names) std::cout << std::setw(13) << n;
        std::cout << std::setw(13) << "fastest" << std::setw(8) << "ratio" << "  note\n";
        std::vector<int> winsVsProto(H, 0), clearWinsVsProto(H, 0);
        for (auto& row : rows) {
            std::vector<double> v(H), rel(H);
            for (size_t k = 0; k < H; ++k) {
                v[k] = row.N / row.t[k].tMed / 1e6;
                rel[k] = (row.t[k].tQ3 - row.t[k].tQ1) / row.t[k].tMed;
            }
            std::vector<size_t> idx(H);
            for (size_t k = 0; k < H; ++k) idx[k] = k;
            std::sort(idx.begin(), idx.end(), [&](size_t a, size_t b) { return v[a] > v[b]; });
            const double ratio = v[idx[0]] / v[idx[1]];
            const double noise = 2.0 * (std::max)(rel[idx[0]], rel[idx[1]]);
            const bool clear = (ratio - 1.0) > noise;
            for (size_t k = 1; k < H; ++k) {
                if (v[k] > v[0]) ++winsVsProto[k];
                const double rk = v[k] / v[0];
                if (rk - 1.0 > 2.0 * (std::max)(rel[k], rel[0])) ++clearWinsVsProto[k];
            }
            std::cout << std::setw(6) << row.N << std::setw(7) << std::setprecision(3) << row.r << std::setw(6) << row.M;
            t3 << row.N << ',' << row.r << ',' << row.M;
            for (size_t k = 0; k < H; ++k) {
                std::cout << std::setw(13) << std::setprecision(2) << v[k];
                t3 << ',' << std::setprecision(6) << v[k] << ',' << rel[k];
            }
            std::cout << std::setw(13) << names[idx[0]] << std::setw(8) << std::setprecision(3) << ratio
                << "  " << (clear ? "clear" : "within noise") << '\n';
            t3 << ',' << names[idx[0]] << ',' << ratio << ',' << (clear ? 1 : 0) << '\n';
        }
        std::cout << "\nWins over prototype (of 16 pairs): ";
        for (size_t k = 1; k < H; ++k)
            std::cout << names[k] << " " << winsVsProto[k] << " (clear " << clearWinsVsProto[k] << ")   ";
        std::cout << "\n(clear = advantage larger than 2x the relative IQR of the timings)\n";

        if (cfg::RUN_SCALING) {
            std::vector<Spec> sTop = top; std::vector<int> sT = topT;
            const Spec refs[2] = { {1,3,5}, {1,2,4} };   // L1P3M2 (sparse) and L1P2M3 (butterfly)
            const int refT[2] = { 3, 1 };
            for (int q = 0; q < 2; ++q) {
                bool have = false;
                for (auto& x : sTop) if (x.lam == refs[q].lam && x.pi == refs[q].pi && x.th == refs[q].th) have = true;
                if (!have) { sTop.push_back(refs[q]); sT.push_back(refT[q]); }
            }
            runBlockComparison(checksum);
        }

        // ---------------- NIST files ----------------
        if (cfg::WRITE_NIST_FILES) {
            std::cout << "\nNIST input files (N=" << cfg::NIST_N << ", r=" << cfg::NIST_R
                << ", runs=" << cfg::NIST_RUNS << "):\n";
            ProtoMOD1 p(cfg::NIST_N, cfg::NIST_R, cfg::C, cfg::KB, cfg::SEED_PROTO);
            writeNist(p, "nist_proto_MOD1.bin");
            for (size_t k = 0; k < top.size(); ++k) {
                Variant v(cfg::NIST_N, cfg::NIST_R, cfg::C, topT[k], top[k].lam, top[k].pi, top[k].th,
                    cfg::GRID_GAMMA, cfg::SEED_VAR);
                writeNist(v, "nist_" + v.name + ".bin");
            }
        }
        std::cout << "\nSaved: compare_16.csv, table2.csv, table3.csv"
            << (cfg::WRITE_NIST_FILES ? ", nist_*.bin" : "") << "\n";
        std::cout << "checksum " << checksum << "\n";
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << "\n";
        return 1;
    }
}