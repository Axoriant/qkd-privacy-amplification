// =========================================================================
// CONFIRMATION EXPERIMENT FOR SCIENTIFIC ARTICLE (2026-11-23)
// Default (no args): compare chosen SKIP_SMALL + split Pi with BASE_T1 at
// N = 655360 and 10485760, 113/123, r=.125/.425, 500/400/400 trials.
// --confirm-seeds: N=167772160, 3 independent initialization + data seeds.
// --confirm-quick: tiny technical smoke test; --confirm-plan: schedules only.
// This is a standalone C++17 file, compile Release x64 in Visual Studio 2022.
// CSV row by row, resumable in same working directory.
// ========================================================================
// TARGETED PAPER EXPERIMENT, 2026-11-23. Default (no arguments):
// N=167772160, T=2, 20 Theta total (10+10), two primitive layouts,
// DOC_UNIQUE/SKIP_SMALL/SKIP_SMALL_ZIGZAG; original T=1 baseline control.
// SAC/BIC/BUC 500/400/400, median of 7 timings. Results recorded to
// paper2026_t2_order_max_{results,summary,plan}.csv; resume supported.
// Quick mode: --t2-order-quick. All tests run on user's own PC.
// --------------------------------------------------------------------------
// PAPER 2026 experiment (new default): Lambda-Pi-Theta round scheduling.
// Run --paper-quick for smoke; --paper for full 3 frame sizes; --paper-max max only.
// Doc literal/dedup variants, identical K budgets, SAC/BIC/BUC 500/400/400.
// Kdoubleprime from teacher doc assumed L, and L is the number of levels.
// No cryptographic security proof; execute full trial on YOUR PC Release x64.
// ============================================================================
// TEACHER'S COMMON-ITERATOR DISTANCE EXPERIMENT — version 2026-11-17.
// Baseline vs SKIP_SMALL vs zigzag reorder vs literal pruning 2-of-3.
// New separate CSV file names prevent mixing with prior partial run.
// See theta_iterator_instructions.txt for exact definitions and limitations.
// ============================================================================
// THETA DISTANCE-SCHEDULE EXPERIMENT (2026-11-17).
// Original baseline T=1, versus T=2,3,4 with total Theta = K0-3*(T-1).
// Each candidate: Lambda -> Theta^(floor(k/2)) -> Pi -> Theta^(ceil(k/2)), T times.
// The GLOBAL stage number still controls butterfly rotation coefficients;
// only the DISTANCE exponent (pairing dimension) is varied:
//   PREFIX:    d = 2^0, 2^1, ..., 2^(S-1) (previous behavior)
//   SKIP_SMALL:largest S levels, i.e. 2^(L-S),...,2^(L-1)
//   SPREAD:    S evenly spaced levels over 0,...,L-1, including endpoints.
// S = total Theta stages; L = ceil(log2(N/40)). Original baseline unchanged.
// Default FULL: N=10,485,760 and 167,772,160, variants 113/123,
// r=.125/.425, SAC/BIC/BUC 500/400/400, timings 7 reps. Writes per-row CSV
// plus plan/summary. Resumable; preliminary statistical diagnostics only.
// --distance-quick runs small smoke test; --distance-max only maximum size.
// ==========================================================================
// ROUND-EXCHANGE EXPERIMENT (2026-11-17), single-file C++14.
// NEW DEFAULT: use original K0=ceil(log2(N/40))+1, T=1 baseline;
// for T=2,3,4 remove EXACTLY three Theta stages for each extra round:
//     theta_total = K0 - 3*(T-1).
// Preserve remainders when distributing stages over rounds, front-loaded;
// each round: Lambda -> Theta^floor(k/2) -> Pi -> Theta^ceil(k/2).
// Gamma only once. Global butterfly stage indices never reset across rounds.
// Full quality on 10,485,760 and 167,772,160 bits, variants 113/123,
// r=.125/.425, SAC=500/BIC=400/BUC=400, matched original input seeds.
// CSV flushed per row and resumable; test times come from YOUR machine.
// --exchange-quick checks machinery at N=40960 with reduced samples.
// IMPORTANT: SAC/BIC/BUC are screening metrics, NOT security evidence.
// ============================================================================
// BIG-FRAME OPTIMIZATION SWEEP for Visual Studio 2022, Release x64.
// Default no args: exhaustive K in the budget on 10,485,760 and 167,772,160-bit frames.
// --opt-boundary: largest K at each T (smaller check), --opt-quick: smoke only.
// SAC=500 BIC=400 BUC=400, as prior code; same rules and seeds.
// 113/123, rates 0.125/0.425, original baseline T=1, candidate T=2,3,4.
// Writes butterfly_optimization{_full}.csv, ..._summary.csv, ..._plan.csv.
// Resumable: after interrupt, re-run same mode from same working directory.
// These are screening statistics, not cryptographic proof.
// ============================================================================
// DEFAULT (no arguments), also --formula-large-stats: full previous SAC(500)/BIC(400)/BUC(400)
// statistics on 10,485,760-bit and 167,772,160-bit frames, original and three
// T=3 formulas, variants 113/123, r=0.125/0.425. Same thresholds, full outputs.
// Outputs: t3_formulas_large_statistics.csv and _summary.csv.
// The existing --formula-large TIMING-ONLY mode remains intact.
// This mode was compiled, not benchmarked here: execute it on your own PC.
// -------------------------------------------------------------------------
// THREE T=3 FORMULAS VS ORIGINAL, 2026-11-16.
// Visual Studio 2022: Release x64, Ctrl+F5. No arguments for full small-frame study.
// Outputs: t3_formulas_comparison.csv and t3_formulas_summary.csv.
// --formula-quick is a SMOKE TEST (NOT full statistics).
// --formula-large measures on ~10M and ~168M bit frames, speed ONLY.
// Baseline T0=1, K0=ceilLog2(N/40)+1. Three tested T3=3 formulas:
// F1 K3=trunc((K0-3)/3), F2 K3=trunc((K0-6)/3),
// F2.5 K3=trunc((K0-7.5)/3). Each round: Lambda -> floor(K3/2) Theta
// stages -> Pi -> ceil(K3/2) Theta stages, then Gamma once after T.
// K3=0 deliberately means NO butterfly; not silently clipped to 1.
// Explicit source-based self tests and fast/reference regression included.
// These tests screen selected statistical properties, not QKD security.
// -------------------------------------------------------------------------
// BUTTERFLY DEPTH SWEEP FOR SUPERVISOR, 2026-11-16.
// Fixed T=2; vary K (individual lifting-butterfly stages PER round).
// A: (Lambda -> Pi -> Theta^K) x 2
// B: (Lambda -> Theta^floor(K/2) -> Pi -> Theta^ceil(K/2)) x 2
// BASE_T1: original (Lambda -> Pi -> Theta^(lg+1)) x 1
// Identical variants 113,123, seeds and Gamma. K=1..lg+1 (lg=ceilLog2(N/40)).
// Original self-tests, reference butterfly, old experiments are retained.
// Output by default: butterfly_depth_sweep.csv, butterfly_depth_min.csv,
//                    butterfly_depth_summary.csv.
// --depth-quick checks compilation and pipeline with fewer sizes/trials;
// --depth-large [offset] benchmarks BASE_T1, A and B on large frames ONLY.
// No results are embedded in this source. Run Release x64 on the user's PC.
// SAC/BIC/BUC are screening metrics, NOT a cryptographic security proof.
// -------------------------------------------------------------------------
// BUTTERFLY LAYOUT EXPERIMENT, 2026-11-16.
// All schemes use the ORIGINAL Lambda_1, Pi_{1|2}, lifting Theta_3,
// and Gamma_1. Only the number and placement of butterfly stages differ.
// A: (Lambda -> Pi -> lg Theta) x 2
// B: (Lambda -> floor(lg/2) Theta -> Pi -> ceil(lg/2) Theta) x 2
// C5/C6: (Lambda -> Pi -> K Theta) x 3, K=ceil(lg/2) or ceil(lg/2)+1
// D5/D6: (Lambda -> floor(K/2) Theta -> Pi -> ceil(K/2) Theta) x 3
// At N=40960, lg=10, hence 10, 5+5, 5/6, 2+3/3+3 respectively.
// Baselines: BASE_T1, T2_COVERED (the prior corrected T=2 design).
// All butterfly stages advance by GLOBAL stage number, including across Pi.
// Gamma is applied ONCE at the very end; initial state is identical per (N,variant).
// DEFAULT: Release | x64, Ctrl+F5; produces butterfly_layout_comparison.csv,
//          butterfly_layout_summary.csv.
// --layout-quick : fast smoke test; --layout-large : timings on long frames only.
// SAC/BIC/BUC are preliminary metrics, NOT security proofs; speed from your machine.
// -----------------------------------------------------------------------------
// EXPERIMENT: corrected T=2 butterfly depth (full distance-level coverage), 2026-11-14.
// Same main algorithm, initial state and variants 113/123; only experiment K changes.
// T2_COVERED (NEW): K per round = ceil(ceilLog2(N/40)/2), T=2.
// Controls: BASE_T1; BASE_T2 (regular T=2); T2_REDUCED (old shortened formula).
// Visual Studio 2022 Release | x64: launch Ctrl+F5 without arguments.
// Files: t2_covered_comparison.csv, t2_covered_summary.csv.
// Options: --t2-covered-quick (smoke test), --t2-covered-large (time only).
// T2_COVERED has at least ceilLog2(N/40) theta stages across the two rounds.
// Original self-tests and code retained. Measurements belong to the machine running it.
// WARNING: SAC/BIC/BUC are screening metrics, not proof of QKD/cryptographic security.
// -----------------------------------------------------------------------------
// Supervisor-requested architecture study (2026-11-14).
// Visual Studio 2022: Release | x64, Ctrl+F5; no command-line arguments.
// Original implementation, prototype, and self-tests retained.
// Default runs architecture sweep I..IV with ONE butterfly stage per call.
// OUTPUT: architecture_sweep.csv, architecture_T_summary.csv,
//         architecture_comparison.csv (in Visual Studio working directory).
// Optional command line: --architecture-quick (small compilation smoke test)
// --------------------------------------------------------------------------
// EXPERIMENT A/B/C ON YOUR OWN PC. Visual Studio 2022: Release | x64, Ctrl+F5.
// No command-line arguments required. CSV is written to the current working folder.
// This program performs measurements locally; bundled source contains NO benchmark results.
//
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
#include <numeric>
#include <map>
#include <set>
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

    Variant(int N, double r, int C, int T, int lam, int pi, int th, int gam, uint64_t seed, bool optimizedButterfly = true, int butterflyStagesOverride = -1)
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
        K_ = (lg_ + T_ - 1) / T_ + cfg::BFLY_K_EXTRA;   // baseline: stages per iteration
        // Study-only override: keep the round count T independent of butterfly depth.
        if (butterflyStagesOverride != -1) {
            if (b_ != 4 || butterflyStagesOverride < 0)
                throw std::runtime_error("butterfly stage override requires Theta=butterfly and K>=0");
            K_ = butterflyStagesOverride;
        }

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
    // New study mode: only ONE butterfly stage in EACH Theta call.
    // The complete Lambda/Pi/Theta sequence is repeated T times.
    void setArchitecture(int pattern) {
        if (pattern < 1 || pattern > 4 || b_ != 4)
            throw std::runtime_error("Architecture study requires butterfly Theta and I..IV");
        architecture_ = pattern;
        K_ = 1;
    }
    // Insert Pi between two consecutive groups of Theta stages in each round.
    // K_ stages are still executed in every round: splitBeforePi stages first,
    // Pi once, then K_-splitBeforePi stages. For 0 keep original order.
    void setThetaSplitBeforePi(int splitBeforePi) {
        if (architecture_ != 0 || b_ != 4 || splitBeforePi < 1 || splitBeforePi >= K_)
            throw std::runtime_error("invalid Theta/Pi split; expected 1 <= split < K");
        splitTheta_ = splitBeforePi;
    }
    // Unequal per-round numbers of globally indexed butterfly stages.
    // A separate study mode: NO modification to the original baseline branch.
    void setRoundButterflyCounts(const std::vector<int>& counts, bool splitAroundPi = true) {
        if (architecture_ != 0 || b_ != 4 || static_cast<int>(counts.size()) != T_)
            throw std::runtime_error("round schedule requires T counts and butterfly Theta");
        int total = 0;
        for (int k : counts) {
            if (k < 0) throw std::runtime_error("negative butterfly count");
            total += k;
        }
        if (total < 1) throw std::runtime_error("empty butterfly schedule");
        roundButterflyCounts_ = counts;
        roundScheduleSplit_ = splitAroundPi;
        roundScheduleEnabled_ = true;
    }
    // Optional distance schedule for GLOBAL Theta stage numbers, 0..S-1.
    // Does not change the original butterfly coefficients b,c,e, just d.
    void setButterflyDistancePowers(const std::vector<int>& exponents) {
        if (b_ != 4 || !roundScheduleEnabled_)
            throw std::runtime_error("custom distance schedule requires scheduled butterfly rounds");
        int expected = 0;
        for (int k : roundButterflyCounts_) expected += k;
        if (static_cast<int>(exponents.size()) != expected)
            throw std::runtime_error("distance schedule length does not match Theta stages");
        for (int e : exponents)
            if (e < 0 || e >= lg_)
                throw std::runtime_error("distance exponent out of range");
        butterflyDistancePowers_ = exponents;
    }
    int thetaSplit() const { return splitTheta_; }
    int architecture() const { return architecture_; }
    int rows() const { return R_; }
    int butterflyStagesPerRound() const { return b_ == 4 ? K_ : 0; }
    int totalButterflyStages() const { return b_ == 4 ? T_ * K_ : 0; }
    bool linear() const { return a_ != 4 && p_ != 3; }
    const std::vector<uint64_t>& initRows() const { return init_; }

    void process(const uint64_t* x, uint64_t* y) override
    {
        for (int r = 0; r < R_; ++r)
            S_[r] = getBits(x, static_cast<size_t>(N_), static_cast<size_t>(r) * C_, C_) ^ init_[r];

        // IMPORTANT: original branch is kept unchanged for bitwise comparability.
        // Study branches I..IV use one butterfly stage per call; stages are numbered
        // globally across calls so distances progress d=1,2,4,... rather than
        // restarting at d=1 at every iteration of the complete scheme.
        int thetaCall = 0;
        int scheduledStage = 0; // GLOBAL stage index, including uneven rounds.
        for (int it = 0; it < T_; ++it) {
            if (roundScheduleEnabled_) {
                const int stages = roundButterflyCounts_[static_cast<size_t>(it)];
                const int before = roundScheduleSplit_ ? stages / 2 : 0;
                localStep(S_.data(), S2_.data());
                std::swap(S_, S2_);
                if (before) butterflyRange(scheduledStage, before);
                rowShift();
                if (stages - before) butterflyRange(scheduledStage + before, stages - before);
                scheduledStage += stages;
                continue;
            }
            if (architecture_ != 0) {
                const auto lambda = [&]() {
                    localStep(S_.data(), S2_.data());
                    std::swap(S_, S2_);
                    };
                const auto thetaOnce = [&]() { butterfly(thetaCall++); };
                switch (architecture_) {
                case 1: // I. Lambda -> Theta -> Pi -> Theta
                    lambda(); thetaOnce(); rowShift(); thetaOnce(); break;
                case 2: // II. Lambda -> Pi -> Theta -> Theta
                    lambda(); rowShift(); thetaOnce(); thetaOnce(); break;
                case 3: // III. Lambda -> Pi -> Theta
                    lambda(); rowShift(); thetaOnce(); break;
                case 4: // IV. Lambda -> Theta -> Pi
                    lambda(); thetaOnce(); rowShift(); break;
                default: throw std::runtime_error("invalid architecture");
                }
                continue;
            }
            localStep(S_.data(), S2_.data());
            std::swap(S_, S2_);
            if (b_ == 4 && splitTheta_ > 0) {
                // Interleaved architecture: Lambda -> Theta^a -> Pi -> Theta^(K-a).
                // Stage indices continue globally through the split and next round.
                butterflyRange(it * K_, splitTheta_);
                rowShift();
                butterflyRange(it * K_ + splitTheta_, K_ - splitTheta_);
            }
            else {
                // Original architecture unchanged for every existing experiment.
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

public:
    struct PrimitiveProfile {
        double init = 0, lambda = 0, pi = 0, theta = 0, gamma = 0, total = 0;
        std::vector<double> theta_stage_ms;
    };
    // Instrumented baseline, used ONLY with T=1. Measures complete sequential
    // array sweeps, not parallel execution or an independent timing prediction.
    PrimitiveProfile processBaselineProfile(const uint64_t* x, uint64_t* y) {
        if (T_ != 1 || b_ != 4 || roundScheduleEnabled_ || architecture_ != 0 || splitTheta_ != 0)
            throw std::runtime_error("profile requires exact original baseline T1");
        using Clock = std::chrono::steady_clock;
        auto elapsed = [](Clock::time_point from, Clock::time_point to) {
            return std::chrono::duration<double, std::milli>(to - from).count();
            };
        PrimitiveProfile d;
        const auto t0 = Clock::now();
        for (int r = 0; r < R_; ++r)
            S_[r] = getBits(x, (size_t)N_, (size_t)r * C_, C_) ^ init_[r];
        auto t1 = Clock::now(); d.init = elapsed(t0, t1);
        localStep(S_.data(), S2_.data()); std::swap(S_, S2_);
        auto t2 = Clock::now(); d.lambda = elapsed(t1, t2);
        rowShift();
        auto t3 = Clock::now(); d.pi = elapsed(t2, t3);
        d.theta_stage_ms.reserve((size_t)K_);
        for (int st = 0; st < K_; ++st) {
            auto a = Clock::now(); butterflyRange(st, 1); auto b = Clock::now();
            const double ms = elapsed(a, b);
            d.theta_stage_ms.push_back(ms); d.theta += ms;
        }
        const auto t4 = Clock::now();
        const int ow = outWords();
        std::memset(y, 0, sizeof(uint64_t) * ow);
        const int G = (int)gm_.size();
        for (int r = 0; r < R_; ++r) {
            uint64_t val = 0;
            for (int g = 0; g < G; ++g)
                val |= (uint64_t)(popc(S_[r] & gm_[g]) & 1) << g;
            orBits(y, (size_t)r * Cout_, Cout_, val);
        }
        const auto t5 = Clock::now(); d.gamma = elapsed(t4, t5);
        d.total = elapsed(t0, t5);
        return d;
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
        butterflyRange(it * K_, K_);
    }
    void butterflyRange(int startStage, int stageCount)
    {
        for (int q = 0; q < stageCount; ++q) {
            const int st = startStage + q;
            const int distanceExponent = butterflyDistancePowers_.empty() ? (st % lg_)
                : butterflyDistancePowers_.at(static_cast<size_t>(st));
            const int d = 1 << distanceExponent;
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
            }
            else {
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
    int architecture_ = 0;  // 0 = unchanged original; 1..4 = one-stage butterflies
    int splitTheta_ = 0;     // 0 = usual Lambda->Pi->Theta^K; >0 = Theta^a->Pi->Theta^(K-a)
    bool roundScheduleEnabled_ = false, roundScheduleSplit_ = true;
    std::vector<int> roundButterflyCounts_;
    std::vector<int> butterflyDistancePowers_;  // empty = exact original behavior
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
    ProtoMOD1 p320(N, r, C, cfg::BLOCK_SMALL_ROWS, cfg::SEED_PROTO ^ static_cast<uint64_t>(N));
    ProtoMOD1 p1280(N, r, C, cfg::BLOCK_LARGE_ROWS, cfg::SEED_PROTO ^ static_cast<uint64_t>(N));
    const uint64_t seed = varSeed(N, 0);
    writeNistCounter(p320, "nist_counter_proto_320.bin", frames);
    writeNistCounter(p1280, "nist_counter_proto_1280.bin", frames);
    for (int T = 1; T <= 3; ++T) {
        Variant v113(N, r, C, T, 1, 1, 4, 1, seed);
        Variant v123(N, r, C, T, 1, 2, 4, 1, seed);
        writeNistCounter(v113, "nist_counter_113_T" + std::to_string(T) + ".bin", frames);
        writeNistCounter(v123, "nist_counter_123_T" + std::to_string(T) + ".bin", frames);
    }
    std::ofstream meta("nist_counter_parameters.csv");
    meta << "N,r,frames,bits_per_file,source,increment,byte_order\n";
    meta << N << ',' << r << ',' << frames << ',' << static_cast<long long>(frames) * (N / C) * static_cast<int>(std::llround(r * C))
        << ",one_random_seed_per_method,integer_plus_one_with_carry,MSB_first_output_bits\n";
    std::cout << "NIST input files created.\n";
}

static double globalSacOnly(Hasher& h, uint64_t seedCfg, int trials)
{
    const int N = h.inBits(), M = h.outBits();
    std::mt19937_64 rng(seedCfg ^ 0x1111111111111111ULL);
    std::vector<uint64_t> x(h.inWords()), x2(h.inWords());
    std::vector<uint64_t> y(h.outWords()), y2(h.outWords());
    double sum = 0;
    for (int k = 0; k < trials; ++k) {
        randomFill(x, static_cast<size_t>(N), rng);
        const size_t pos = static_cast<size_t>(rng() % static_cast<uint64_t>(N));
        x2 = x; flipBit(x2.data(), pos);
        h.process(x.data(), y.data());
        h.process(x2.data(), y2.data());
        sum += static_cast<double>(hamming(y.data(), y2.data(), h.outWords())) / M;
    }
    return 100.0 * sum / trials;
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
    for (size_t k = 0; k < hs.size(); ++k) {
        ys[k].resize(hs[k]->outWords());
        hs[k]->process(x.data(), ys[k].data());
    }
    for (int rep = 0; rep < reps; ++rep) {
        for (size_t order = 0; order < hs.size(); ++order) {
            size_t k = (order + rep) % hs.size();
            const auto start = Clock::now();
            hs[k]->process(x.data(), ys[k].data());
            const auto end = Clock::now();
            checksum ^= ys[k][0] + static_cast<unsigned long long>(rep);
            ts[k].push_back(std::chrono::duration<double>(end - start).count());
        }
    }
    std::vector<Timing> res(hs.size());
    for (size_t k = 0; k < hs.size(); ++k) {
        res[k].tMed = quantile(ts[k], .5);
        res[k].tQ1 = quantile(ts[k], .25);
        res[k].tQ3 = quantile(ts[k], .75);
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
                << positionTrials << ',' << sacTrials << ',' << (i == 0 ? 320 : (i == 1 ? 1280 : 0)) << '\n';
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
                csv << N << ',' << (j == 0 ? "113" : "123") << ',' << alpha << ',' << samples[ix] << ','
                    << std::setprecision(9) << v << '\n';
                csv.flush();
                std::cout << "SAC: N=" << N << " variant=" << (j == 0 ? "113" : "123")
                    << " alpha=" << alpha << " SAC=" << v << "\n";
            }
        }
    }
}


// ----------------------------------------------------------------------------
// Independent round/butterfly-depth study (NEW, not part of the published tables)
// Compare A: T=1, K=lg+1; B: T=3, K=ceil(lg/3)+1;
// C: T=3, K=ceil((lg+1)/5). All other parameters and seed identical.
// Within each frame size and output ratio, all six configurations receive
// IDENTICAL SAC/BIC/BUC input streams and timed inputs.
// ----------------------------------------------------------------------------
static void runRoundStudy(unsigned long long& checksum)
{
    const int Ns[] = { 1280, 2560, 5120, 10240, 40960 };
    const double ratios[] = { 0.125, 0.425 };
    const Samples samples{ 500, 0, 400, 400 };
    const int positionalTrials = 200;
    const int timeReps = 7;
    std::ofstream csv("round_study.csv");
    if (!csv) throw std::runtime_error("cannot open round_study.csv");
    csv << "variant,scheme,N,R,r,M,T,K_per_round,K_total,lg,"
        "sac_percent,sac_std_percent,sac_001_percent,sac_099_percent,"
        "bic_mean_abs_rho,bic_max_abs_rho,bic_p,buc_chi2_per_df,"
        "t_med_us,t_q1_us,t_q3_us,speed_mbps,acceptable,"
        "sac_trials,bic_trials,buc_trials,positional_trials,time_reps\n";
    std::cout << "\n=== NEW ROUND STUDY: A=T1 default, B=T3 default, C=T3 K=ceil((lg+1)/5) ===\n";
    for (int N : Ns) for (double r : ratios) {
        const int R = N / cfg::C;
        const int lg = ceilLog2(static_cast<size_t>(R));
        const int baseK = lg + cfg::BFLY_K_EXTRA;
        const int usual3K = (lg + 2) / 3 + cfg::BFLY_K_EXTRA;
        const int short3K = (baseK + 4) / 5;
        const int Ts[] = { 1, 3, 3 };
        const int Ks[] = { baseK, usual3K, short3K };
        const char* schemes[] = { "A_current_T1", "B_usual_T3", "C_short_T3" };
        const uint64_t seedCfg = cfgSeed(N, r);
        // Single initialization seed for both variants and all schemes.
        const uint64_t seedInit = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        std::vector<std::unique_ptr<Variant>> vs;
        std::vector<Hasher*> hs;
        for (int pi = 1; pi <= 2; ++pi) for (int s = 0; s < 3; ++s) {
            vs.emplace_back(new Variant(N, r, cfg::C, Ts[s], 1, pi, 4, 1,
                seedInit, true, Ks[s]));
            vs.back()->name = std::string(pi == 1 ? "113_" : "123_") + schemes[s];
            hs.push_back(vs.back().get());
        }
        // Regression: explicit depths A/B must equal the original built-in rule.
        // All custom depths must agree bit-for-bit with the reference butterfly loop.
        {
            std::mt19937_64 checkRng(seedCfg ^ 0xC011EC7ED0C0FFEEULL);
            std::vector<uint64_t> input(words(static_cast<size_t>(N)));
            for (size_t z = 0; z < vs.size(); ++z) {
                const int pi = static_cast<int>(z) / 3 + 1;
                const int sc = static_cast<int>(z) % 3;
                Variant refSlow(N, r, cfg::C, Ts[sc], 1, pi, 4, 1,
                    seedInit, false, Ks[sc]);
                std::vector<uint64_t> yOpt(vs[z]->outWords()), ySlow(refSlow.outWords());
                for (int trial = 0; trial < 3; ++trial) {
                    randomFill(input, N, checkRng);
                    vs[z]->process(input.data(), yOpt.data());
                    refSlow.process(input.data(), ySlow.data());
                    if (yOpt != ySlow)
                        throw std::runtime_error("Optimized/reference butterfly mismatch");
                    if (sc != 2) {
                        Variant refDefault(N, r, cfg::C, Ts[sc], 1, pi, 4, 1, seedInit);
                        std::vector<uint64_t> yDefault(refDefault.outWords());
                        refDefault.process(input.data(), yDefault.data());
                        if (yOpt != yDefault)
                            throw std::runtime_error("Explicit A/B stage depth does not match original algorithm");
                    }
                }
            }
        }
        const auto tm = measureTiming(hs, seedCfg, checksum, timeReps);
        std::cout << "N=" << N << " R=" << R << " r=" << r
            << " K(A/B/C)=" << Ks[0] << "/" << Ks[1] << "/" << Ks[2] << "\n";
        for (size_t z = 0; z < vs.size(); ++z) {
            const int pi = static_cast<int>(z) / 3 + 1;
            const int s = static_cast<int>(z) % 3;
            Variant& v = *vs[z];
            const Quality q = measureQuality(v, seedCfg, nullptr, samples);
            const double left = positionalSAC(v, seedCfg, 0.01, positionalTrials);
            const double right = positionalSAC(v, seedCfg, 0.99, positionalTrials);
            const double speed = N / tm[z].tMed / 1e6;
            const bool pass = acceptable(q);
            std::cout << "  " << v.name << " totalK=" << v.totalButterflyStages()
                << " SAC=" << std::fixed << std::setprecision(2) << q.sac
                << " SAC01=" << left << " SAC99=" << right
                << " BIC=" << std::setprecision(5) << q.bicMean
                << " BUC=" << std::setprecision(3) << q.buc
                << " t=" << std::setprecision(2) << tm[z].tMed * 1e6 << "us"
                << " " << (pass ? "ACCEPT" : "REJECT") << "\n";
            csv << (pi == 1 ? "113" : "123") << ',' << schemes[s] << ','
                << N << ',' << R << ',' << std::setprecision(6) << r << ',' << v.outBits() << ','
                << Ts[s] << ',' << v.butterflyStagesPerRound() << ',' << v.totalButterflyStages()
                << ',' << lg << ',' << std::setprecision(9) << q.sac << ',' << q.sacStd
                << ',' << left << ',' << right << ',' << q.bicMean << ',' << q.bicMax
                << ',' << q.bicP << ',' << q.buc << ',' << tm[z].tMed * 1e6
                << ',' << tm[z].tQ1 * 1e6 << ',' << tm[z].tQ3 * 1e6
                << ',' << speed << ',' << (pass ? 1 : 0) << ','
                << samples.sac << ',' << samples.bic << ',' << samples.buc << ','
                << positionalTrials << ',' << timeReps << '\n';
        }
        csv.flush();
    }
    std::cout << "Saved round_study.csv; checksum=" << checksum << "\n";
}


// ============================================================================
// REQUESTED SUPERVISOR EXPERIMENT: CHANGE THE ORDER OF PRIMITIVES.
// Theta in patterns I..IV is ONE elementary butterfly stage per invocation.
// T repeats the WHOLE Lambda/Pi/Theta architecture, not Theta internally.
// Original implementation remains intact as BASE_T1 and BASE_T3 controls.
// ============================================================================
static void architectureRegression()
{
    const int N = 2560;
    const double ratio = 0.125;
    for (int pi = 1; pi <= 2; ++pi) {
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        Variant original(N, ratio, cfg::C, 1, 1, pi, 4, 1, seed, true, 1);
        Variant newIII(N, ratio, cfg::C, 1, 1, pi, 4, 1, seed, true);
        newIII.setArchitecture(3);
        Variant slowIII(N, ratio, cfg::C, 1, 1, pi, 4, 1, seed, false);
        slowIII.setArchitecture(3);
        std::vector<uint64_t> x(original.inWords()), y1(original.outWords()),
            y2(newIII.outWords()), y3(slowIII.outWords());
        std::mt19937_64 rng(0xA1B2C3D4E5F6ULL);
        for (int q = 0; q < 5; ++q) {
            randomFill(x, N, rng);
            original.process(x.data(), y1.data());
            newIII.process(x.data(), y2.data());
            slowIII.process(x.data(), y3.data());
            if (y1 != y2 || y2 != y3)
                throw std::runtime_error("Architecture III T=1 differs from old K=1 / slow reference");
        }
    }
    std::cout << "Architecture regression: PASS (III T=1 == original K=1)\n";
}

static const char* archLabel(int a) {
    const char* names[] = { "BASE", "I_L_T_P_T", "II_L_P_T_T", "III_L_P_T", "IV_L_T_P" };
    return (a >= 0 && a <= 4) ? names[a] : "?";
}
static int thetaCallsPerRound(int a) { return (a == 1 || a == 2) ? 2 : 1; }
static int sequentialOps(int a, int T, int N) {
    const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
    if (a == 0) return T * (2 + (lg + T - 1) / T + cfg::BFLY_K_EXTRA) + 1;
    return T * (2 + thetaCallsPerRound(a)) + 1;
}

// Default full sweep: five frame sizes, two output ratios, both variants,
// architectures I..IV, T=1..12. Quick smoke test is --architecture-quick.
static void runArchitectureStudy(unsigned long long& checksum, bool quick = false)
{
    architectureRegression();
    const std::vector<int> Ns = quick
        ? std::vector<int>{1280, 2560}
    : std::vector<int>{ 1280, 2560, 5120, 10240, 40960 };
    const std::vector<double> ratios{ 0.125, 0.425 };
    const int maxT = quick ? 4 : 12;
    // Screening is deliberately cheaper than the final comparison.
    const Samples screening{ quick ? 40 : 250, 0, quick ? 30 : 150, quick ? 30 : 150 };
    const Samples finalSamples{ quick ? 80 : 500, 0, quick ? 50 : 400, quick ? 50 : 400 };
    const int timeReps = quick ? 3 : 7;
    const int caseCount = static_cast<int>(Ns.size() * ratios.size());

    std::ofstream sweep("architecture_sweep.csv");
    std::ofstream summary("architecture_T_summary.csv");
    std::ofstream final("architecture_comparison.csv");
    if (!sweep || !summary || !final)
        throw std::runtime_error("Could not open architecture CSV output files");
    sweep << "variant,architecture,N,r,T,theta_calls_per_round,total_theta_stages,"
        << "distinct_distances_available,seq_ops,sac_percent,bic_mean_abs_rho,buc_chi2_per_df,"
        << "acceptable,sac_trials,bic_trials,buc_trials\n";
    summary << "variant,architecture,T,accepted_cases,total_cases,selected_for_final\n";
    final << "variant,architecture,N,r,T,theta_calls_per_round,total_theta_stages,"
        << "seq_ops,sac_percent,bic_mean_abs_rho,buc_chi2_per_df,acceptable,"
        << "t_med_us,t_q1_us,t_q3_us,speed_mbps,sac_trials,bic_trials,buc_trials,time_reps\n";

    // Keep all hit counts to avoid a misleading claim that the first 10/10
    // configuration necessarily passes under independent, larger samples.
    std::vector<std::vector<std::vector<int>>> passed(
        3, std::vector<std::vector<int>>(5, std::vector<int>(maxT + 1, 0)));
    int selectedT[3][5] = {};

    std::cout << "\nONE-STAGE THETA STUDY: I, II, III, IV, T=1.." << maxT << "\n"
        << "Each Theta call performs exactly ONE pair-mixing stage.\n"
        << "Distances progress globally: 1,2,4,...,2^(lg-1),1,...\n";

    for (int pi = 1; pi <= 2; ++pi) {
        for (int a = 1; a <= 4; ++a) {
            for (int T = 1; T <= maxT; ++T) {
                int nPass = 0;
                for (int N : Ns) for (double r : ratios) {
                    const uint64_t seedCfg = cfgSeed(N, r);
                    const uint64_t seedInit = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
                    Variant v(N, r, cfg::C, T, 1, pi, 4, 1, seedInit);
                    v.setArchitecture(a);
                    const Quality q = measureQuality(v, seedCfg, nullptr, screening);
                    const bool ok = acceptable(q);
                    nPass += ok ? 1 : 0;
                    sweep << (pi == 1 ? 113 : 123) << ',' << archLabel(a) << ',' << N
                        << ',' << r << ',' << T << ',' << thetaCallsPerRound(a)
                        << ',' << T * thetaCallsPerRound(a)
                        << ',' << (std::min)(T * thetaCallsPerRound(a), ceilLog2(static_cast<size_t>(N / cfg::C)))
                        << ',' << sequentialOps(a, T, N)
                        << ',' << std::setprecision(9) << q.sac << ',' << q.bicMean << ',' << q.buc
                        << ',' << (ok ? 1 : 0) << ',' << screening.sac << ',' << screening.bic << ',' << screening.buc << '\n';
                }
                passed[pi][a][T] = nPass;
                std::cout << "  " << (pi == 1 ? 113 : 123) << ' ' << archLabel(a)
                    << " T=" << std::setw(2) << T << " : " << nPass << '/' << caseCount << " pass\n";
                sweep.flush();
            }
            // Select smallest T with all cases passing; if none exists,
            // show the best preliminary candidate explicitly as unconfirmed.
            int chosen = 0, best = -1;
            for (int T = 1; T <= maxT; ++T) {
                const int n = passed[pi][a][T];
                if (n == caseCount) { chosen = T; break; }
                if (n > best) { best = n; chosen = T; }
            }
            selectedT[pi][a] = chosen;
            std::cout << "  PRELIMINARY T for " << (pi == 1 ? 113 : 123)
                << ' ' << archLabel(a) << ": " << chosen
                << " (" << passed[pi][a][chosen] << '/' << caseCount
                << ", needs final verification)\n";
            for (int T = 1; T <= maxT; ++T)
                summary << (pi == 1 ? 113 : 123) << ',' << archLabel(a) << ',' << T
                << ',' << passed[pi][a][T] << ',' << caseCount
                << ',' << (T == chosen ? 1 : 0) << '\n';
            summary.flush();
        }
    }

    // The final comparison re-measures the original implementation and all
    // candidate architectures using identical inputs and INTERLEAVED timing.
    // It includes schemes at T=3 for a fair T=3 vs T=3 comparison, AND
    // at their independently selected minimal plausible T.
    for (int N : Ns) for (double r : ratios) {
        const uint64_t seedCfg = cfgSeed(N, r);
        const uint64_t seedInit = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        std::vector<std::unique_ptr<Variant>> vs;
        std::vector<Hasher*> hs;
        struct RowSpec { int pi; int a; int T; std::string label; };
        std::vector<RowSpec> desc;
        auto add = [&](int pi, int a, int T, const std::string& label) {
            vs.emplace_back(new Variant(N, r, cfg::C, T, 1, pi, 4, 1, seedInit));
            if (a != 0) vs.back()->setArchitecture(a);
            vs.back()->name = label;
            hs.push_back(vs.back().get());
            desc.push_back({ pi, a, T, label });
            };
        for (int pi = 1; pi <= 2; ++pi) {
            add(pi, 0, 1, "BASE_T1");
            add(pi, 0, 3, "BASE_T3");
            for (int a = 1; a <= 4; ++a) {
                add(pi, a, 3, std::string(archLabel(a)) + "_T3");
                if (selectedT[pi][a] != 3)
                    add(pi, a, selectedT[pi][a], std::string(archLabel(a)) + "_TSELECT");
            }
        }
        const auto timings = measureTiming(hs, seedCfg, checksum, timeReps);
        std::cout << "\nFINAL N=" << N << " r=" << r << " lg=" << lg << '\n';
        for (size_t j = 0; j < vs.size(); ++j) {
            const auto& d = desc[j];
            const Quality q = measureQuality(*vs[j], seedCfg, nullptr, finalSamples);
            const bool ok = acceptable(q);
            const int totalTheta = d.a ? d.T * thetaCallsPerRound(d.a)
                : d.T * ((lg + d.T - 1) / d.T + cfg::BFLY_K_EXTRA);
            const double tUs = timings[j].tMed * 1e6;
            std::cout << "  " << (d.pi == 1 ? 113 : 123) << ' ' << d.label
                << " | SAC=" << std::fixed << std::setprecision(2) << q.sac
                << " BIC=" << std::setprecision(5) << q.bicMean
                << " BUC=" << std::setprecision(3) << q.buc
                << " | " << std::setprecision(2) << tUs << " us "
                << (ok ? "PASS" : "FAIL") << '\n';
            final << (d.pi == 1 ? 113 : 123) << ',' << d.label << ',' << N << ',' << r
                << ',' << d.T << ',' << (d.a ? thetaCallsPerRound(d.a) : (lg + d.T - 1) / d.T + cfg::BFLY_K_EXTRA)
                << ',' << totalTheta << ',' << sequentialOps(d.a, d.T, N)
                << ',' << std::setprecision(9) << q.sac << ',' << q.bicMean << ',' << q.buc
                << ',' << (ok ? 1 : 0) << ',' << tUs
                << ',' << timings[j].tQ1 * 1e6 << ',' << timings[j].tQ3 * 1e6
                << ',' << N / timings[j].tMed / 1e6
                << ',' << finalSamples.sac << ',' << finalSamples.bic << ',' << finalSamples.buc
                << ',' << timeReps << '\n';
        }
        final.flush();
    }
    std::cout << "\nSAVED: architecture_sweep.csv, architecture_T_summary.csv, "
        "architecture_comparison.csv\n"
        << "NOTE: SAC/BIC/BUC are screening metrics, not cryptographic security proofs.\n";
}


// ============================================================================
// Comparison of the corrected and the earlier shortened T=2 formulas.
// All modes: Lambda_1 -> Pi_{1|2} -> K consecutive Theta_3 stages per
// complete round, Gamma_1 ONCE after all rounds; same seed and compression.
// Original:    T=1, K=lg+1
// Regular T2:  T=2, K=ceil(lg/2)+1
// Old T2:      T=2, K=ceil((lg+1)/2)-1 (fails to cover all distances for odd lg)
// NEW T2:      T=2, K=ceil(lg/2) (covers all lg distinct distance levels)
// Here lg = ceilLog2(N/40), for the tested power-of-two row counts.
// Sequential operations = T*(1 Lambda + 1 Pi + K Theta) + 1 Gamma.
// ============================================================================
struct T2Case {
    const char* name;
    int T;
    int K;
};
static int t2BaseK(int N) {
    return ceilLog2(static_cast<size_t>(N / cfg::C)) + cfg::BFLY_K_EXTRA;
}
static int t2ReducedK(int N) {
    // Integer version of ceil(K_base/2) - 1.
    return (t2BaseK(N) + 1) / 2 - 1;
}
static int t2CoveredK(int N) {
    // ceil(lg / 2), computed with integer arithmetic. Two rounds cover
    // d = 1, 2, 4, ..., 2^(lg-1) at least once.
    const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
    return (lg + 1) / 2;
}
static std::vector<T2Case> t2Modes(int N) {
    const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
    const int base = t2BaseK(N);
    const int standard = (lg + 1) / 2 + cfg::BFLY_K_EXTRA;
    const int reduced = t2ReducedK(N);   // OLD proposal, kept for comparison
    const int covered = t2CoveredK(N);   // NEW formula to test
    if (reduced < 1 || covered < 1)
        throw std::runtime_error("T2 butterfly K must be >=1");
    if (2 * covered < lg)
        throw std::runtime_error("T2 covered formula does not cover all distances");
    return { {"BASE_T1", 1, base}, {"BASE_T2", 2, standard},
             {"T2_REDUCED", 2, reduced}, {"T2_COVERED", 2, covered} };
}
static int t2SeqOps(const T2Case& c) {
    // Lambda and Pi per full round; each theta stage = one operation;
    // Gamma is applied once after T complete rounds.
    return c.T * (2 + c.K) + 1;
}
static void t2Regression()
{
    const int frames[] = { 1280, 2560, 5120, 10240, 40960 };
    for (int N : frames) for (int pi = 1; pi <= 2; ++pi) {
        const double r = 0.125;
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const auto modes = t2Modes(N);
        // No-override original must coincide bitwise with the explicit old K.
        Variant oldDefault(N, r, cfg::C, 1, 1, pi, 4, 1, seed);
        Variant oldExplicit(N, r, cfg::C, 1, 1, pi, 4, 1, seed, true, modes[0].K);
        // Check BOTH T2 reduced formulas against the reference butterfly.
        Variant reducedFast(N, r, cfg::C, 2, 1, pi, 4, 1, seed, true, modes[2].K);
        Variant reducedSlow(N, r, cfg::C, 2, 1, pi, 4, 1, seed, false, modes[2].K);
        Variant coveredFast(N, r, cfg::C, 2, 1, pi, 4, 1, seed, true, modes[3].K);
        Variant coveredSlow(N, r, cfg::C, 2, 1, pi, 4, 1, seed, false, modes[3].K);
        std::vector<uint64_t> x(oldDefault.inWords()), y0(oldDefault.outWords()),
            y1(oldDefault.outWords()), y2(oldDefault.outWords()), y3(oldDefault.outWords()),
            y4(oldDefault.outWords()), y5(oldDefault.outWords());
        std::mt19937_64 rng(0x9E3779B97F4A7C15ULL ^ static_cast<uint64_t>(N) ^ static_cast<uint64_t>(pi));
        for (int trial = 0; trial < 5; ++trial) {
            randomFill(x, N, rng);
            oldDefault.process(x.data(), y0.data());
            oldExplicit.process(x.data(), y1.data());
            reducedFast.process(x.data(), y2.data());
            reducedSlow.process(x.data(), y3.data());
            coveredFast.process(x.data(), y4.data());
            coveredSlow.process(x.data(), y5.data());
            if (y0 != y1 || y2 != y3 || y4 != y5)
                throw std::runtime_error("T2 regression failed: default/override or fast/reference butterfly mismatch");
        }
    }
    std::cout << "T2 regression: PASS (old baseline identical; both T2 formulas fast/ref identical)\n";
}

static void runT2Reduced(unsigned long long& checksum, bool quick)
{
    t2Regression();
    const std::vector<int> Ns = quick
        ? std::vector<int>{1280, 2560}
    : std::vector<int>{ 1280, 2560, 5120, 10240, 40960 };
    const std::vector<double> Rs{ 0.125, 0.425 };
    const Samples samples{ quick ? 80 : 500, 0, quick ? 50 : 400, quick ? 50 : 400 };
    const int reps = quick ? 3 : 7;
    std::ofstream out("t2_covered_comparison.csv");
    std::ofstream summary("t2_covered_summary.csv");
    if (!out || !summary) throw std::runtime_error("Could not open T2 CSV files");
    out << "variant,mode,N,r,M,T,K_per_round,theta_stages_total,"
        << "available_distance_levels,distinct_levels_used,lambda_calls,pi_calls,gamma_calls,"
        << "seq_ops,sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        << "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        << "t_median_us,t_q1_us,t_q3_us,speed_mbps,sac_trials,bic_trials,buc_trials,time_reps\n";
    summary << "variant,mode,accepted_cases,total_cases,mean_time_ratio_to_base_t1,"
        << "median_time_ratio_to_base_t1,theta_stages_at_N40960,seq_ops_at_N40960\n";
    struct Acc { int passed = 0; std::vector<double> ratios; };
    Acc acc[2][4];
    const int casesPerVariant = static_cast<int>(Ns.size() * Rs.size());
    std::cout << "\n=== T2 CORRECTED BUTTERFLY DEPTH STUDY ===\n"
        << "Original: T=1, K=lg+1; T2 regular: K=ceil(lg/2)+1; "
        << "T2 OLD reduced: K=ceil((lg+1)/2)-1; "
        << "T2 NEW covered: K=ceil(lg/2).\n"
        << "Full rounds: Lambda -> Pi -> K butterfly stages; Gamma after all rounds.\n"
        << "All modes use identical input and initial state for same (variant,N,r).\n";
    for (int N : Ns) for (double r : Rs) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const uint64_t seedCfg = cfgSeed(N, r);
        const uint64_t seedInit = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const auto modes = t2Modes(N);
        // Create all modes, both Pi variants; interleaved benchmark spreads drift.
        std::vector<std::unique_ptr<Variant>> variants;
        std::vector<Hasher*> hs;
        for (int pi = 1; pi <= 2; ++pi) for (const auto& c : modes) {
            variants.emplace_back(new Variant(N, r, cfg::C, c.T, 1, pi, 4, 1,
                seedInit, true, c.K));
            hs.push_back(variants.back().get());
        }
        const auto times = measureTiming(hs, seedCfg, checksum, reps);
        std::cout << "\nN=" << N << " r=" << r << " lg=" << lg
            << " original_K=" << modes[0].K << " old_K=" << modes[2].K
            << " covered_K=" << modes[3].K << "\n";
        for (int piIndex = 0; piIndex < 2; ++piIndex) {
            const int variantId = piIndex == 0 ? 113 : 123;
            const double tRef = times[static_cast<size_t>(piIndex) * 4].tMed;
            for (int k = 0; k < 4; ++k) {
                const auto& c = modes[k];
                const int idx = piIndex * 4 + k;
                const Quality q = measureQuality(*variants[idx], seedCfg, nullptr, samples);
                const bool ok = acceptable(q);
                Acc& a = acc[piIndex][k];
                a.passed += ok ? 1 : 0;
                a.ratios.push_back(times[idx].tMed / tRef);
                const int theta = c.T * c.K;
                const int usedLevels = (std::min)(lg, theta);
                out << variantId << ',' << c.name << ',' << N << ',' << r << ','
                    << variants[idx]->outBits() << ',' << c.T << ',' << c.K << ','
                    << theta << ',' << lg << ',' << usedLevels << ','
                    << c.T << ',' << c.T << ",1," << t2SeqOps(c) << ','
                    << std::setprecision(9) << q.sac << ',' << q.sacStd << ',' << q.bicMean
                    << ',' << q.bicMax << ',' << q.buc << ','
                    << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                    << (ok ? 1 : 0) << ','
                    << times[idx].tMed * 1e6 << ',' << times[idx].tQ1 * 1e6 << ','
                    << times[idx].tQ3 * 1e6 << ',' << (N / times[idx].tMed / 1e6) << ','
                    << samples.sac << ',' << samples.bic << ',' << samples.buc << ',' << reps << '\n';
                std::cout << "  " << variantId << ' ' << std::setw(11) << c.name
                    << " stages=" << std::setw(2) << theta
                    << " seq=" << std::setw(2) << t2SeqOps(c)
                    << " SAC=" << std::fixed << std::setprecision(2) << q.sac
                    << " BIC=" << std::setprecision(5) << q.bicMean
                    << " BUC=" << std::setprecision(3) << q.buc
                    << " time=" << std::setprecision(2) << times[idx].tMed * 1e6 << "us"
                    << (ok ? " PASS" : " FAIL") << '\n';
            }
        }
        out.flush();
    }
    std::cout << "\nSUMMARY: acceptable cases, not NIST test passes.\n";
    const auto modes40960 = t2Modes(40960);
    for (int piIndex = 0; piIndex < 2; ++piIndex) for (int k = 0; k < 4; ++k) {
        const auto& c = modes40960[k];
        Acc& a = acc[piIndex][k];
        double mean = 0;
        for (double x : a.ratios) mean += x;
        mean /= a.ratios.size();
        const double med = quantile(a.ratios, 0.5);
        summary << (piIndex == 0 ? 113 : 123) << ',' << c.name << ','
            << a.passed << ',' << casesPerVariant << ',' << std::setprecision(9)
            << mean << ',' << med << ',' << c.T * c.K << ',' << t2SeqOps(c) << '\n';
        std::cout << "  " << (piIndex == 0 ? 113 : 123) << ' ' << c.name << " : "
            << a.passed << '/' << casesPerVariant
            << ", mean_time/base_T1=" << std::fixed << std::setprecision(3) << mean << '\n';
    }
    std::cout << "SAVED: t2_covered_comparison.csv, t2_covered_summary.csv\n"
        << "WARNING: averaged single-bit-flip sensitivity (SAC proxy), BIC, BUC "
        << "cannot establish cryptographic security.\n";
}

// Optional LARGE FRAME timing without expensive SAC/BIC/BUC and without
// holding all six large-frame variant states in memory at the same time.
// Uses deterministic identical timing input for every mode at fixed N,r.
static void runT2Large(unsigned long long& checksum)
{
    t2Regression();
    const int Ns[] = { 10485760, 167772160 };
    const double Rs[] = { 0.125, 0.425 };
    std::ofstream out("t2_covered_large_timing.csv");
    if (!out) throw std::runtime_error("Could not open T2 large CSV file");
    out << "variant,mode,N,r,T,K_per_round,theta_stages_total,available_distance_levels,"
        "seq_ops,t_median_ms,t_q1_ms,t_q3_ms,time_reps,statistics_checked\n";
    std::cout << "\n=== OPTIONAL LARGE-FRAME TIMING ONLY ===\n"
        << "One variant in memory at a time; SAC/BIC/BUC NOT checked here.\n";
    for (int N : Ns) for (double r : Rs) {
        const uint64_t seedCfg = cfgSeed(N, r);
        const uint64_t seedInit = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const auto modes = t2Modes(N);
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        for (int pi = 1; pi <= 2; ++pi) for (const auto& c : modes) {
            Variant v(N, r, cfg::C, c.T, 1, pi, 4, 1, seedInit, true, c.K);
            std::vector<Hasher*> hs{ &v };
            const auto ms = measureTimingLong(hs, seedCfg, checksum, 7)[0];
            out << (pi == 1 ? 113 : 123) << ',' << c.name << ',' << N << ',' << r
                << ',' << c.T << ',' << c.K << ',' << c.T * c.K << ',' << lg
                << ',' << t2SeqOps(c) << ',' << std::setprecision(9)
                << ms.tMed * 1e3 << ',' << ms.tQ1 * 1e3 << ',' << ms.tQ3 * 1e3
                << ",7,0\n";
            std::cout << "  " << N << " r=" << r << " " << (pi == 1 ? 113 : 123)
                << " " << c.name << " K=" << c.K << " stages=" << c.T * c.K
                << " seq=" << t2SeqOps(c) << " time=" << std::fixed << std::setprecision(3)
                << ms.tMed * 1e3 << "ms\n";
            out.flush();
        }
    }
    std::cout << "SAVED: t2_covered_large_timing.csv\n";
}


// ============================================================================
// Supervisor study: layouts A/B at T=2 and C5/C6/D5/D6 at T=3.
// All stage counts scale with lg=ceilLog2(N/40). Labels refer to N=40960,
// where lg=10. This scaling rule is an experimental convention, not a theorem.
// ============================================================================
struct LayoutCase {
    const char* id;
    int T;
    int K;        // butterfly stages PER complete round
    int split;    // 0 means Pi before all Theta stages; otherwise Pi after split Theta
};
static std::vector<LayoutCase> layoutCases(int N)
{
    const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
    const int half = (lg + 1) / 2;
    return {
        {"BASE_T1",    1, lg + cfg::BFLY_K_EXTRA, 0},
        {"T2_COVERED", 2, half, 0},
        {"A_T2",       2, lg, 0},
        {"B_T2",       2, lg, lg / 2},
        {"C5_T3",      3, half, 0},
        {"D5_T3",      3, half, half / 2},
        {"C6_T3",      3, half + 1, 0},
        {"D6_T3",      3, half + 1, (half + 1) / 2}
    };
}
static int layoutSeqOps(const LayoutCase& c) {
    // 1 Lambda + 1 Pi + K individual Theta stages per round; single Gamma.
    return c.T * (2 + c.K) + 1;
}
static void layoutCheck()
{
    const int sizes[] = { 1280, 2560, 5120, 10240, 40960 };
    int different = 0;
    for (int N : sizes) {
        const auto cases = layoutCases(N);
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        for (const auto& c : cases) {
            if (c.K < 1 || c.T * c.K < lg || c.split < 0 || c.split >= c.K)
                throw std::runtime_error("Invalid layout stage count/split");
            if (c.split == 0 && (std::string(c.id) == "B_T2" ||
                std::string(c.id) == "D5_T3" ||
                std::string(c.id) == "D6_T3"))
                throw std::runtime_error("Interleaved layout has no stages before Pi");
        }
        for (int pi = 1; pi <= 2; ++pi) {
            const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
            for (const auto& c : cases) {
                Variant fast(N, .125, cfg::C, c.T, 1, pi, 4, 1, seed, true, c.K);
                Variant ref(N, .125, cfg::C, c.T, 1, pi, 4, 1, seed, false, c.K);
                if (c.split) {
                    fast.setThetaSplitBeforePi(c.split);
                    ref.setThetaSplitBeforePi(c.split);
                }
                std::mt19937_64 rng(0x9E3779B97F4A7C15ULL ^ static_cast<uint64_t>(N)
                    ^ static_cast<uint64_t>(pi) ^ static_cast<uint64_t>(c.T * 256 + c.K * 16 + c.split));
                std::vector<uint64_t> x(fast.inWords()), y(fast.outWords()), yr(fast.outWords());
                for (int trial = 0; trial < 3; ++trial) {
                    randomFill(x, N, rng);
                    fast.process(x.data(), y.data());
                    ref.process(x.data(), yr.data());
                    if (y != yr) throw std::runtime_error(std::string("Layout butterfly fast/reference differ: ") + c.id);
                }
            }
            // Baseline regression: unchanged original constructor and explicit K.
            Variant oldDefault(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
            Variant oldExplicit(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, true, cases[0].K);
            std::vector<uint64_t> x(oldDefault.inWords()), y(oldDefault.outWords()), ye(oldDefault.outWords());
            std::mt19937_64 rng(0x132457689abcdefULL ^ static_cast<uint64_t>(N));
            randomFill(x, N, rng);
            oldDefault.process(x.data(), y.data());
            oldExplicit.process(x.data(), ye.data());
            if (y != ye) throw std::runtime_error("Original baseline bitwise regression failed");
            // Ensure this is a meaningful reordering, not an accidental alias.
            Variant A(N, .125, cfg::C, 2, 1, pi, 4, 1, seed, true, cases[2].K);
            Variant B(N, .125, cfg::C, 2, 1, pi, 4, 1, seed, true, cases[3].K);
            B.setThetaSplitBeforePi(cases[3].split);
            std::vector<uint64_t> ya(A.outWords()), yb(A.outWords());
            A.process(x.data(), ya.data()); B.process(x.data(), yb.data());
            if (ya != yb) ++different;
        }
    }
    if (different == 0) throw std::runtime_error("Split-vs-unsplit unexpectedly identical");
    std::cout << "Layout regression PASS: fast/reference, baseline bitwise equivalence, "
        << "and distinct split outputs (" << different << " checks).\n";
}

static void runLayoutStudy(unsigned long long& checksum, bool quick)
{
    layoutCheck();
    const std::vector<int> Ns = quick ? std::vector<int>{1280, 40960}
    : std::vector<int>{ 1280,2560,5120,10240,40960 };
    const std::vector<double> Rs{ .125,.425 };
    const Samples samples{ quick ? 100 : 500, 0, quick ? 70 : 400, quick ? 70 : 400 };
    const int reps = quick ? 3 : 7;
    std::ofstream out("butterfly_layout_comparison.csv");
    std::ofstream summary("butterfly_layout_summary.csv");
    if (!out || !summary) throw std::runtime_error("Cannot write butterfly-layout CSV in current working directory");
    out << "variant,layout,N,r,M,T,K_per_round,theta_before_pi,theta_after_pi,theta_total,"
        << "distance_levels,distinct_levels_used,lambda_calls,pi_calls,gamma_calls,seq_ops,"
        << "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,buc_chi2_per_df,"
        << "sac_class,bic_class,buc_class,acceptable,t_median_us,t_q1_us,t_q3_us,"
        << "speed_mbps,sac_trials,bic_trials,buc_trials,time_reps\n";
    summary << "variant,layout,accepted_cases,total_cases,mean_time_ratio_to_base_t1,"
        << "median_time_ratio_to_base_t1,theta_total_at_N40960,seq_ops_at_N40960\n";
    struct Acc { int passed = 0; std::vector<double> ratios; };
    Acc acc[2][8];
    const int casesPerVariant = static_cast<int>(Ns.size() * Rs.size());
    std::cout << "\n=== BUTTERFLY LAYOUT STUDY: A,B,C5,D5,C6,D6 ===\n"
        << "NOTE: for N=40960 (lg=10): A=10, B=5+5, C5=5, D5=2+3, C6=6, D6=3+3.\n"
        << "Stage index progresses globally, Gamma applied once after T rounds.\n"
        << "SAC/BIC/BUC are screening metrics ONLY.\n";
    for (int N : Ns) for (double r : Rs) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const uint64_t seedInit = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t seedCfg0 = cfgSeed(N, r);
        const auto modes = layoutCases(N);
        std::vector<std::unique_ptr<Variant>> vs;
        std::vector<Hasher*> raw;
        for (int pi = 1; pi <= 2; ++pi) for (const auto& c : modes) {
            vs.emplace_back(new Variant(N, r, cfg::C, c.T, 1, pi, 4, 1, seedInit, true, c.K));
            if (c.split) vs.back()->setThetaSplitBeforePi(c.split);
            raw.push_back(vs.back().get());
        }
        auto tm = measureTiming(raw, seedCfg0, checksum, reps);
        std::cout << "\nN=" << N << " r=" << r << " lg=" << lg << '\n';
        for (int p = 0; p < 2; ++p) {
            const double tref = tm[static_cast<size_t>(p) * modes.size()].tMed;
            for (size_t j = 0; j < modes.size(); ++j) {
                const auto& c = modes[j];
                const size_t i = static_cast<size_t>(p) * modes.size() + j;
                const Quality q = measureQuality(*vs[i], seedCfg0, nullptr, samples);
                const bool ok = acceptable(q);
                Acc& a = acc[p][j];
                a.passed += ok ? 1 : 0;
                a.ratios.push_back(tm[i].tMed / tref);
                const int theta = c.T * c.K;
                out << (p == 0 ? 113 : 123) << ',' << c.id << ',' << N << ',' << r << ','
                    << vs[i]->outBits() << ',' << c.T << ',' << c.K << ',' << c.split << ','
                    << (c.K - c.split) << ',' << theta << ',' << lg << ',' << (std::min)(theta, lg)
                    << ',' << c.T << ',' << c.T << ",1," << layoutSeqOps(c) << ','
                    << std::setprecision(9) << q.sac << ',' << q.sacStd << ',' << q.bicMean
                    << ',' << q.bicMax << ',' << q.buc << ',' << clsSAC(q.sac) << ','
                    << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ',' << (ok ? 1 : 0) << ','
                    << tm[i].tMed * 1e6 << ',' << tm[i].tQ1 * 1e6 << ',' << tm[i].tQ3 * 1e6
                    << ',' << N / tm[i].tMed / 1e6 << ',' << samples.sac << ',' << samples.bic
                    << ',' << samples.buc << ',' << reps << '\n';
                std::cout << "  " << (p == 0 ? 113 : 123) << ' ' << std::setw(11) << c.id
                    << " stages=" << std::setw(2) << theta << " seq=" << std::setw(2) << layoutSeqOps(c)
                    << " SAC=" << std::fixed << std::setprecision(2) << q.sac
                    << " BIC=" << std::setprecision(5) << q.bicMean
                    << " BUC=" << std::setprecision(3) << q.buc
                    << " time=" << std::setprecision(2) << tm[i].tMed * 1e6 << "us "
                    << (ok ? "PASS" : "FAIL") << '\n';
            }
        }
        out.flush();
    }
    const auto ref = layoutCases(40960);
    std::cout << "\nSUMMARY: PASS cases (not NIST).\n";
    for (int p = 0; p < 2; ++p) for (size_t j = 0; j < ref.size(); ++j) {
        auto& a = acc[p][j];
        double mean = 0; for (double x : a.ratios) mean += x;
        mean /= a.ratios.size();
        const double med = quantile(a.ratios, .5);
        summary << (p == 0 ? 113 : 123) << ',' << ref[j].id << ',' << a.passed << ',' << casesPerVariant
            << ',' << std::setprecision(9) << mean << ',' << med << ','
            << ref[j].K * ref[j].T << ',' << layoutSeqOps(ref[j]) << '\n';
        std::cout << "  " << (p == 0 ? 113 : 123) << " " << ref[j].id << ": "
            << a.passed << '/' << casesPerVariant << ", mean/base_t1="
            << std::setprecision(3) << mean << '\n';
    }
    std::cout << "SAVED: butterfly_layout_comparison.csv, butterfly_layout_summary.csv\n";
}

static void runLayoutLarge(unsigned long long& checksum)
{
    layoutCheck();
    const int Ns[] = { 10485760,167772160 };
    const double Rs[] = { .125,.425 };
    std::ofstream out("butterfly_layout_large_timing.csv");
    if (!out) throw std::runtime_error("Cannot write butterfly_layout_large_timing.csv");
    out << "variant,layout,N,r,T,K_per_round,theta_before_pi,theta_after_pi,"
        "theta_total,distance_levels,seq_ops,t_median_ms,t_q1_ms,t_q3_ms,time_reps,statistics_checked\n";
    std::cout << "\n=== LARGE-FRAME TIMING ONLY; SAC/BIC/BUC NOT TESTED ===\n";
    for (int N : Ns) for (double r : Rs) {
        const auto cases = layoutCases(N);
        const uint64_t seedInit = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t seedCfg0 = cfgSeed(N, r);
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        for (int pi = 1; pi <= 2; ++pi) for (const auto& c : cases) {
            Variant v(N, r, cfg::C, c.T, 1, pi, 4, 1, seedInit, true, c.K);
            if (c.split) v.setThetaSplitBeforePi(c.split);
            std::vector<Hasher*> hs{ &v };
            const Timing tm = measureTimingLong(hs, seedCfg0, checksum, 7)[0];
            out << (pi == 1 ? 113 : 123) << ',' << c.id << ',' << N << ',' << r << ','
                << c.T << ',' << c.K << ',' << c.split << ',' << c.K - c.split << ','
                << c.T * c.K << ',' << lg << ',' << layoutSeqOps(c) << ','
                << std::setprecision(9) << tm.tMed * 1e3 << ',' << tm.tQ1 * 1e3
                << ',' << tm.tQ3 * 1e3 << ",7,0\n";
            out.flush();
            std::cout << "  " << N << " r=" << r << " " << (pi == 1 ? 113 : 123)
                << ' ' << c.id << " stages=" << c.T * c.K
                << " ops=" << layoutSeqOps(c) << " t=" << std::fixed
                << std::setprecision(3) << tm.tMed * 1e3 << "ms\n";
        }
    }
    std::cout << "SAVED: butterfly_layout_large_timing.csv\n";
}

// ============================================================================
// Butterfly DEPTH experiment: what is the minimum butterfly depth at fixed T=2?
// Search ALL integer K from 1 to lg+1 on the full 20-condition grid.
// Same total butterfly depth for A and B at a given K.
// A: Lambda -> Pi -> K butterfly stages; repeated 2 times.
// B: Lambda -> floor(K/2) butterfly stages -> Pi -> remaining; repeated 2.
// Stage indices advance globally across both groups and both T rounds.
// Gamma only once after the final round.
// ============================================================================
struct DepthCase {
    const char* layout;
    int T;
    int K;
    int split;
};
struct DepthObservation {
    int variant, N, lg, K, T, split, seqOps;
    double r, timeUs, sac, bic, buc, baselineUs;
    bool pass;
    std::string layout;
};
static int depthOps(const DepthCase& c) { return c.T * (c.K + 2) + 1; }
static int depthKForOffset(int N, int offset) {
    const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
    const int half = (lg + 1) / 2;
    return (std::max)(1, (std::min)(lg + 1, half + offset));
}
static bool depthSame(const DepthObservation& o, int variant, int N, double r,
    const std::string& layout, int K) {
    return o.variant == variant && o.N == N && std::fabs(o.r - r) < 1e-8 &&
        o.layout == layout && o.K == K;
}
static void depthCheck() {
    // For all sizes A and B use the same theta stages, but in a different order.
    // Fast and reference butterfly must be identical for both layouts.
    const int ns[] = { 1280, 2560, 5120, 10240, 40960 };
    int distinct = 0;
    for (int N : ns) for (int pi = 1; pi <= 2; ++pi) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        std::mt19937_64 rng(0x6B2036BB3210ULL ^ static_cast<uint64_t>(N * pi));
        Variant original(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
        Variant explicitBase(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, true, lg + 1);
        std::vector<uint64_t> x(original.inWords()), y(original.outWords()),
            yr(original.outWords());
        randomFill(x, N, rng);
        original.process(x.data(), y.data());
        explicitBase.process(x.data(), yr.data());
        if (y != yr) throw std::runtime_error("Depth baseline does not match original algorithm");
        for (int K = 1; K <= lg + 1; ++K) {
            for (int mode = 0; mode < 2; ++mode) {
                const int split = mode == 1 && K >= 2 ? K / 2 : 0;
                Variant fast(N, .125, cfg::C, 2, 1, pi, 4, 1, seed, true, K);
                Variant ref(N, .125, cfg::C, 2, 1, pi, 4, 1, seed, false, K);
                if (split) { fast.setThetaSplitBeforePi(split); ref.setThetaSplitBeforePi(split); }
                fast.process(x.data(), y.data()); ref.process(x.data(), yr.data());
                if (y != yr) throw std::runtime_error("Depth A/B optimized butterfly differs from reference");
            }
            if (K >= 2) {
                Variant A(N, .125, cfg::C, 2, 1, pi, 4, 1, seed, true, K);
                Variant B(N, .125, cfg::C, 2, 1, pi, 4, 1, seed, true, K);
                B.setThetaSplitBeforePi(K / 2);
                A.process(x.data(), y.data()); B.process(x.data(), yr.data());
                if (y != yr) ++distinct;
            }
        }
    }
    if (!distinct) throw std::runtime_error("Depth regression: A/B never produced different outputs");
    std::cout << "Depth regression PASS: original baseline, optimized/reference, "
        << "A/B genuine reordered outputs (" << distinct << ").\n";
}
static void runDepthSweep(unsigned long long& checksum, bool quick) {
    depthCheck();
    const std::vector<int> Ns = quick ? std::vector<int>{1280, 5120} :
        std::vector<int>{ 1280,2560,5120,10240,40960 };
    const std::vector<double> Rs = quick ? std::vector<double>{.125} :
        std::vector<double>{ .125,.425 };
    const Samples samples{ quick ? 75 : 500,0,quick ? 50 : 400,quick ? 50 : 400 };
    const int reps = quick ? 3 : 7;
    const std::string pref = quick ? "butterfly_depth_quick" : "butterfly_depth";
    std::ofstream raw(pref + "_sweep.csv");
    std::ofstream mins(pref + "_min.csv");
    std::ofstream summ(pref + "_summary.csv");
    if (!raw || !mins || !summ)
        throw std::runtime_error("Cannot create butterfly-depth CSV files in the current folder");
    raw << "variant,layout,N,r,M,T,K_per_round,theta_before_pi,theta_after_pi,"
        "theta_total,distance_levels,levels_covered,seq_ops,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,buc_chi2_per_df,"
        "sac_class,bic_class,buc_class,acceptable,t_median_us,t_q1_us,t_q3_us,"
        "time_ratio_to_base_t1,sac_trials,bic_trials,buc_trials,time_reps\n";
    mins << "variant,layout,N,r,distance_levels,first_passing_K_per_round,"
        "first_passing_theta_total,first_passing_seq_ops,first_passing_time_us,"
        "fastest_passing_K_per_round,fastest_passing_time_us,"
        "baseline_t1_time_us,baseline_t1_seq_ops,baseline_t1_pass\n";
    summ << "variant_scope,layout,K_offset_from_ceil_lg_div2,"
        "passed_cases,available_cases,expected_cases,all_conditions_pass,"
        "mean_time_ratio_to_original,median_time_ratio_to_original,"
        "K_at_N40960,theta_total_at_N40960,seq_ops_at_N40960\n";
    std::cout << "\n=== T=2 DEPTH SWEEP: A (Pi before Theta) vs B (Pi splitting Theta) ===\n"
        << "K is one stage count per round; K spans 1..lg+1 on each frame.\n"
        << "For K=1 A and B coincide, since splitting one stage is impossible.\n"
        << "The common seed, original Gamma, and global Theta stage order are retained.\n"
        << "SAC/BIC/BUC pass is only a preliminary SCREEN, not cryptographic proof.\n";
    std::vector<DepthObservation> obs;
    for (int N : Ns) for (double r : Rs) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const int half = (lg + 1) / 2;
        std::vector<DepthCase> modes{ {"BASE_T1",1,lg + 1,0} };
        for (int K = 1; K <= lg + 1; ++K) {
            if (quick && (K < (std::max)(1, half - 1) || K > half + 1)) continue;
            modes.push_back({ "A_T2",2,K,0 });
            modes.push_back({ "B_T2",2,K,K >= 2 ? K / 2 : 0 });
        }
        const uint64_t initSeed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        std::vector<std::unique_ptr<Variant>> vs;
        std::vector<Hasher*> hs;
        // Variant 113 and 123 are both tested with exactly the same case ordering.
        for (int pi = 1; pi <= 2; ++pi) for (const auto& m : modes) {
            vs.emplace_back(new Variant(N, r, cfg::C, m.T, 1, pi, 4, 1, initSeed, true, m.K));
            if (m.split) vs.back()->setThetaSplitBeforePi(m.split);
            hs.push_back(vs.back().get());
        }
        const auto timings = measureTiming(hs, dataSeed, checksum, reps);
        std::cout << "\nN=" << N << " r=" << r << " distance_levels=" << lg
            << " candidates_per_variant=" << modes.size() << "\n";
        for (int p = 0; p < 2; ++p) {
            const double baseUs = timings[static_cast<size_t>(p) * modes.size()].tMed * 1e6;
            for (size_t i = 0; i < modes.size(); ++i) {
                const size_t id = static_cast<size_t>(p) * modes.size() + i;
                const auto& c = modes[i];
                const Quality q = measureQuality(*vs[id], dataSeed, nullptr, samples);
                const bool ok = acceptable(q);
                const int ops = depthOps(c);
                const double us = timings[id].tMed * 1e6;
                obs.push_back({ p == 0 ? 113 : 123,N,lg,c.K,c.T,c.split,ops,r,us,
                               q.sac,q.bicMean,q.buc,baseUs,ok,c.layout });
                raw << (p == 0 ? 113 : 123) << ',' << c.layout << ',' << N << ',' << r
                    << ',' << vs[id]->outBits() << ',' << c.T << ',' << c.K << ','
                    << c.split << ',' << c.K - c.split << ',' << c.T * c.K << ','
                    << lg << ',' << (std::min)(lg, c.T * c.K) << ',' << ops << ','
                    << std::setprecision(10) << q.sac << ',' << q.sacStd << ','
                    << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                    << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc)
                    << ',' << (ok ? 1 : 0) << ',' << us << ',' << timings[id].tQ1 * 1e6
                    << ',' << timings[id].tQ3 * 1e6 << ',' << us / baseUs << ','
                    << samples.sac << ',' << samples.bic << ',' << samples.buc << ',' << reps << '\n';
                if (std::string(c.layout) == "BASE_T1" ||
                    (c.K >= half - 1 && c.K <= half + 1)) {
                    std::cout << "  " << (p == 0 ? 113 : 123) << ' ' << c.layout
                        << " K=" << c.K << " totalTheta=" << c.T * c.K
                        << " ops=" << ops << " time=" << std::fixed
                        << std::setprecision(2) << us << "us SAC=" << q.sac
                        << " BIC=" << std::setprecision(5) << q.bicMean
                        << " " << (ok ? "PASS" : "FAIL") << '\n';
                }
            }
        }
        raw.flush();
    }
    for (int variant : {113, 123}) for (const char* layout : { "A_T2","B_T2" })
        for (int N : Ns) for (double r : Rs) {
            const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
            const DepthObservation* base = nullptr;
            const DepthObservation* minimum = nullptr;
            const DepthObservation* fastest = nullptr;
            for (const auto& o : obs) {
                if (depthSame(o, variant, N, r, "BASE_T1", lg + 1)) base = &o;
                if (depthSame(o, variant, N, r, layout, o.K) && o.pass) {
                    if (!minimum || o.K < minimum->K) minimum = &o;
                    if (!fastest || o.timeUs < fastest->timeUs) fastest = &o;
                }
            }
            if (!base) throw std::runtime_error("Depth summary missing baseline");
            mins << variant << ',' << layout << ',' << N << ',' << r << ',' << lg << ','
                << (minimum ? minimum->K : -1) << ',' << (minimum ? minimum->K * 2 : -1)
                << ',' << (minimum ? minimum->seqOps : -1) << ','
                << (minimum ? minimum->timeUs : -1) << ','
                << (fastest ? fastest->K : -1) << ',' << (fastest ? fastest->timeUs : -1)
                << ',' << base->timeUs << ',' << base->seqOps << ',' << (base->pass ? 1 : 0) << '\n';
        }
    // A global rule K(N) = clamp(ceil(lg/2) + offset, 1, lg+1).
    // Report separate 113/123 and joint 20-condition counts at each offset.
    // Crucially, do NOT assume acceptability is monotonic in K.
    const int expectedEach = static_cast<int>(Ns.size() * Rs.size());
    for (int variantScope : {113, 123, 0}) for (const char* layout : { "A_T2","B_T2" }) {
        bool found = false;
        for (int offset = -4; offset <= 6; ++offset) {
            int passed = 0, available = 0;
            std::vector<double> ratios;
            for (int N : Ns) for (double r : Rs) for (int v : {113, 123}) {
                if (variantScope != 0 && v != variantScope) continue;
                const int K = depthKForOffset(N, offset);
                for (const auto& o : obs) {
                    if (depthSame(o, v, N, r, layout, K)) {
                        ++available; passed += o.pass ? 1 : 0;
                        ratios.push_back(o.timeUs / o.baselineUs);
                        break;
                    }
                }
            }
            const int expected = expectedEach * (variantScope == 0 ? 2 : 1);
            double mean = 0, med = -1;
            if (!ratios.empty()) {
                for (double v : ratios) mean += v;
                mean /= ratios.size(); med = quantile(ratios, .5);
            }
            const int Kref = depthKForOffset(40960, offset);
            const bool all = available == expected && passed == expected;
            summ << (variantScope == 0 ? "ALL" : std::to_string(variantScope)) << ','
                << layout << ',' << offset << ',' << passed << ',' << available
                << ',' << expected << ',' << (all ? 1 : 0) << ','
                << std::setprecision(9) << mean << ',' << med << ','
                << Kref << ',' << Kref * 2 << ',' << (2 * (2 + Kref) + 1) << '\n';
            if (all && !found) {
                std::cout << "  FIRST all-pass offset for "
                    << (variantScope == 0 ? "ALL" : std::to_string(variantScope))
                    << ' ' << layout << ": offset=" << offset
                    << ", K(40960)=" << Kref
                    << ", mean time/base=" << mean << "\n";
                found = true;
            }
        }
        if (!found) std::cout << "  No all-pass offset in scanned range for "
            << (variantScope == 0 ? "ALL" : std::to_string(variantScope))
            << ' ' << layout << ".\n";
    }
    std::cout << "SAVED: " << pref << "_sweep.csv, " << pref
        << "_min.csv, " << pref << "_summary.csv\n";
    if (quick) std::cout << "QUICK RUN: reduced trials and incomplete K range; DO NOT publish its pass rates.\n";
}
static void runDepthLarge(unsigned long long& checksum, int offset) {
    depthCheck();
    const int Ns[] = { 10485760,167772160 };
    const double Rs[] = { .125,.425 };
    std::ofstream out("butterfly_depth_large_timing.csv");
    if (!out) throw std::runtime_error("Cannot create butterfly_depth_large_timing.csv");
    out << "variant,layout,N,r,K_offset,T,K_per_round,theta_before_pi,"
        "theta_after_pi,theta_total,distance_levels,seq_ops,t_median_ms,"
        "t_q1_ms,t_q3_ms,time_reps,statistics_checked\n";
    std::cout << "\n=== LARGE FRAMES: SPEED ONLY, NO SAC/BIC/BUC ===\n";
    for (int N : Ns) for (double r : Rs) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const int K = depthKForOffset(N, offset);
        const DepthCase cs[] = { {"BASE_T1",1,lg + 1,0},{"A_T2",2,K,0},
                               {"B_T2",2,K,K >= 2 ? K / 2 : 0} };
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        for (int pi = 1; pi <= 2; ++pi) {
            std::vector<std::unique_ptr<Variant>> variants;
            std::vector<Hasher*> hs;
            for (const auto& c : cs) {
                variants.emplace_back(new Variant(N, r, cfg::C, c.T, 1, pi, 4, 1, seed, true, c.K));
                if (c.split) variants.back()->setThetaSplitBeforePi(c.split);
                hs.push_back(variants.back().get());
            }
            const auto ts = measureTimingLong(hs, dataSeed, checksum, 7);
            for (size_t i = 0; i < 3; ++i) {
                const auto& c = cs[i];
                out << (pi == 1 ? 113 : 123) << ',' << c.layout << ',' << N << ',' << r << ','
                    << (i == 0 ? 0 : offset) << ',' << c.T << ',' << c.K << ',' << c.split
                    << ',' << c.K - c.split << ',' << c.T * c.K << ',' << lg
                    << ',' << depthOps(c) << ',' << std::setprecision(9)
                    << ts[i].tMed * 1e3 << ',' << ts[i].tQ1 * 1e3 << ',' << ts[i].tQ3 * 1e3
                    << ",7,0\n";
                std::cout << "N=" << N << " r=" << r << " variant=" << (pi == 1 ? 113 : 123)
                    << ' ' << c.layout << " K=" << c.K << " operations=" << depthOps(c)
                    << " time=" << std::fixed << std::setprecision(3)
                    << ts[i].tMed * 1e3 << "ms\n";
            }
        }
        out.flush();
    }
    std::cout << "SAVED butterfly_depth_large_timing.csv. No large-frame statistical tests.\n";
}


// ============================================================================
// T=3 FORMULA STUDY (supervisor, 2026-11-16)
// Baseline: T0=1, K0=ceilLog2(N/40)+1, Lambda->Pi->Theta^K0, Gamma once.
// F1:   T3=3, K3=trunc((K0-T3)/T3)       = trunc((K0-3)/3)
// F2:   T3=3, K3=trunc((K0-2*T3)/T3)     = trunc((K0-6)/3)
// F2_5: T3=3, K3=trunc((K0-2.5*T3)/T3)   = trunc((2*K0-15)/6)
// T=3 round: Lambda -> Theta^floor(K3/2) -> Pi -> Theta^ceil(K3/2)
// Note: C++ signed division truncates toward zero. NO clipping K3 to >=1.
// For K3=0 the round is just Lambda -> Pi, with ZERO Theta stages.
// Global Theta index advances through all three rounds, no reset after Pi.
// All tests use the existing Lambda_1, Pi_1/Pi_2, Theta_3, Gamma_1.
// SAC/BIC/BUC are exploratory screening metrics, not cryptographic evidence.
// ============================================================================
struct FormulaCase {
    const char* name;
    int T;
    int K;
    int split; // number of Theta stages BEFORE Pi, 0 for no first group
};
static std::vector<FormulaCase> formulaCases(int N) {
    const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
    const int K0 = lg + cfg::BFLY_K_EXTRA;
    const int K1 = (K0 - 3) / 3;
    const int K2 = (K0 - 6) / 3;
    const int K25 = (2 * K0 - 15) / 6; // EXACT trunc((K0-7.5)/3) without floating point
    if (K1 < 0 || K2 < 0 || K25 < 0)
        throw std::runtime_error("Negative K3 not supported for this input size");
    return {
        {"BASE_T1",1,K0,0},
        {"F1_MINUS_T",3,K1,K1 / 2},
        {"F2_MINUS_2T",3,K2,K2 / 2},
        {"F2_5_MINUS_2_5T",3,K25,K25 / 2}
    };
}
static int formulaSeqOps(const FormulaCase& c) {
    // Number of globally sequential full-array primitive operations.
    // init/XOR is excluded for comparability with all prior studies.
    return c.T * (2 + c.K) + 1; // Lambda, Pi, Theta stages, final Gamma
}
static void formulaCheck() {
    // Explicit checks of requested rounding and unmodified baseline.
    const auto m1280 = formulaCases(1280), m40960 = formulaCases(40960), mMax = formulaCases(167772160);
    if (m1280[0].K != 6 || m1280[1].K != 1 || m1280[2].K != 0 || m1280[3].K != 0 ||
        m40960[0].K != 11 || m40960[1].K != 2 || m40960[2].K != 1 || m40960[3].K != 1 ||
        mMax[0].K != 23 || mMax[1].K != 6 || mMax[2].K != 5 || mMax[3].K != 5)
        throw std::runtime_error("T3 formula calculation regression failed");
    bool splitChangesOutput = false;
    for (int N : {1280, 5120, 40960}) {
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const auto cases = formulaCases(N);
        for (int pi : {1, 2}) {
            std::mt19937_64 rng(0xFA12D34387ULL ^ static_cast<uint64_t>(N) ^ static_cast<uint64_t>(pi));
            Variant old(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
            Variant baseline(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, true, cases[0].K);
            std::vector<uint64_t> x(old.inWords()), yo(old.outWords()), yb(old.outWords());
            for (int trial = 0; trial < 2; ++trial) {
                randomFill(x, static_cast<size_t>(N), rng);
                old.process(x.data(), yo.data()); baseline.process(x.data(), yb.data());
                if (yo != yb) throw std::runtime_error("Baseline T1 no longer bitwise identical");
            }
            for (size_t i = 1; i < cases.size(); ++i) {
                const auto& c = cases[i];
                Variant fast(N, .125, cfg::C, c.T, 1, pi, 4, 1, seed, true, c.K);
                Variant ref(N, .125, cfg::C, c.T, 1, pi, 4, 1, seed, false, c.K);
                if (c.split > 0) {
                    fast.setThetaSplitBeforePi(c.split);
                    ref.setThetaSplitBeforePi(c.split);
                }
                std::vector<uint64_t> y1(fast.outWords()), y2(fast.outWords());
                for (int trial = 0; trial < 2; ++trial) {
                    randomFill(x, static_cast<size_t>(N), rng);
                    fast.process(x.data(), y1.data()); ref.process(x.data(), y2.data());
                    if (y1 != y2) throw std::runtime_error("Optimized/reference T3 butterfly mismatch");
                }
                if (c.split > 0) {
                    Variant unsplit(N, .125, cfg::C, c.T, 1, pi, 4, 1, seed, true, c.K);
                    unsplit.process(x.data(), y2.data());
                    if (y1 != y2) splitChangesOutput = true;
                }
            }
            // If the two K formulas are equal, all bitwise outputs must match.
            if (cases[2].K == cases[3].K) {
                Variant f2(N, .125, cfg::C, 3, 1, pi, 4, 1, seed, true, cases[2].K);
                Variant f25(N, .125, cfg::C, 3, 1, pi, 4, 1, seed, true, cases[3].K);
                if (cases[2].split) f2.setThetaSplitBeforePi(cases[2].split);
                if (cases[3].split) f25.setThetaSplitBeforePi(cases[3].split);
                randomFill(x, static_cast<size_t>(N), rng);
                f2.process(x.data(), yo.data()); f25.process(x.data(), yb.data());
                if (yo != yb) throw std::runtime_error("Equivalent F2/F2.5 mismatch");
            }
        }
    }
    if (!splitChangesOutput) throw std::runtime_error("Theta/Pi split never affected output");
    std::cout << "Formula regression PASS: exact truncation, K=0, baseline identity, "
        << "optimized/reference agreement, split-vs-unsplit outputs.\n";
}
struct FormulaAcc { int passed = 0; std::vector<double> ratios; };
static void runFormulaStudy(unsigned long long& checksum, bool quick) {
    formulaCheck();
    const std::vector<int> Ns = quick ? std::vector<int>{1280, 5120, 40960} :
        std::vector<int>{ 1280,2560,5120,10240,40960 };
    const double Rs[] = { .125,.425 };
    const Samples smp{ quick ? 75 : 500,0,quick ? 50 : 400,quick ? 50 : 400 };
    const int reps = quick ? 3 : 7;
    const std::string prefix = quick ? "t3_formulas_quick" : "t3_formulas";
    std::ofstream data(prefix + "_comparison.csv"), summary(prefix + "_summary.csv");
    if (!data || !summary) throw std::runtime_error("Cannot create T3 formulas CSV files");
    data << "variant,formula,N,r,M,T,K0_baseline,K3_per_round,theta_before_pi,theta_after_pi,"
        "theta_total,available_distance_levels,levels_covered,lambda_calls,pi_calls,gamma_calls,seq_ops,"
        "same_K_as_F2,sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,t_median_us,t_q1_us,t_q3_us,"
        "ratio_to_baseline,sac_trials,bic_trials,buc_trials,time_reps\n";
    summary << "variant_scope,formula,passed,total,mean_ratio_to_baseline,median_ratio_to_baseline,"
        "K0_at_N40960,K3_at_N40960,theta_total_at_N40960,seq_ops_at_N40960,"
        "K0_at_N167772160,K3_at_N167772160,theta_total_at_N167772160,"
        "seq_ops_at_N167772160\n";
    FormulaAcc acc[3][4];
    std::cout << "\n=== COMPARE THREE T=3 FORMULAS WITH ORIGINAL T=1 ===\n"
        << "F1=trunc((K0-3)/3), F2=trunc((K0-6)/3), F2.5=trunc((2*K0-15)/6).\n"
        << "Round: Lambda -> floor(K3/2) butterfly stages -> Pi -> ceil(K3/2) stages.\n"
        << "K3=0 means no butterfly stages (never silently clipped).\n"
        << "Gamma once after all rounds. Metrics are screening tests only.\n";
    for (int N : Ns) for (double r : Rs) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const auto cs = formulaCases(N);
        const uint64_t initSeed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        std::vector<std::unique_ptr<Variant>> vs;
        std::vector<Hasher*> hs;
        for (int pi : {1, 2}) for (const auto& c : cs) {
            vs.emplace_back(new Variant(N, r, cfg::C, c.T, 1, pi, 4, 1, initSeed, true, c.K));
            if (c.split > 0)vs.back()->setThetaSplitBeforePi(c.split);
            hs.push_back(vs.back().get());
        }
        const auto times = measureTiming(hs, dataSeed, checksum, reps);
        std::cout << "\nN=" << N << " r=" << r << " K0=" << cs[0].K << " levels=" << lg << "\n";
        for (int p = 0; p < 2; ++p) {
            const double baseUs = times[static_cast<size_t>(p) * cs.size()].tMed * 1e6;
            for (size_t j = 0; j < cs.size(); ++j) {
                const auto& c = cs[j];
                const size_t idx = static_cast<size_t>(p) * cs.size() + j;
                const Quality q = measureQuality(*vs[idx], dataSeed, nullptr, smp);
                const bool pass = acceptable(q);
                const double us = times[idx].tMed * 1e6;
                const double ratio = us / baseUs;
                const int ops = formulaSeqOps(c), theta = c.T * c.K;
                acc[p][j].passed += pass ? 1 : 0;
                acc[p][j].ratios.push_back(ratio);
                acc[2][j].passed += pass ? 1 : 0;
                acc[2][j].ratios.push_back(ratio);
                data << (p == 0 ? 113 : 123) << ',' << c.name << ',' << N << ',' << r << ',' << vs[idx]->outBits() << ','
                    << c.T << ',' << cs[0].K << ',' << c.K << ',' << c.split << ',' << (c.K - c.split) << ','
                    << theta << ',' << lg << ',' << (std::min)(lg, theta) << ',' << c.T << ',' << c.T << ",1,"
                    << ops << ',' << (j == 3 && c.K == cs[2].K ? 1 : 0) << ','
                    << std::setprecision(10) << q.sac << ',' << q.sacStd << ',' << q.bicMean << ',' << q.bicMax << ','
                    << q.buc << ',' << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                    << (pass ? 1 : 0) << ',' << us << ',' << times[idx].tQ1 * 1e6 << ',' << times[idx].tQ3 * 1e6 << ','
                    << ratio << ',' << smp.sac << ',' << smp.bic << ',' << smp.buc << ',' << reps << '\n';
                std::cout << "  " << (p == 0 ? 113 : 123) << " " << std::setw(16) << c.name
                    << " K3=" << c.K << " before/after=" << c.split << '/' << (c.K - c.split)
                    << " theta=" << std::setw(2) << theta << " ops=" << std::setw(2) << ops
                    << " SAC=" << std::fixed << std::setprecision(2) << q.sac
                    << " BIC=" << std::setprecision(5) << q.bicMean
                    << " BUC=" << std::setprecision(3) << q.buc
                    << " time=" << std::setprecision(2) << us << "us " << (pass ? "PASS" : "FAIL") << '\n';
            }
        }
        data.flush();
    }
    for (int scope = 0; scope < 3; ++scope) for (size_t j = 0; j < 4; ++j) {
        const auto& a = acc[scope][j];
        const auto small = formulaCases(40960), large = formulaCases(167772160);
        double mean = 0;
        for (double x : a.ratios)mean += x;
        mean /= a.ratios.size();
        summary << (scope == 2 ? "ALL" : scope == 0 ? "113" : "123") << ',' << small[j].name << ','
            << a.passed << ',' << a.ratios.size() << ',' << std::setprecision(9) << mean << ','
            << quantile(a.ratios, .5) << ',' << small[0].K << ',' << small[j].K << ','
            << small[j].K * small[j].T << ',' << formulaSeqOps(small[j]) << ',' << large[0].K << ','
            << large[j].K << ',' << large[j].K * large[j].T << ',' << formulaSeqOps(large[j]) << '\n';
    }
    std::cout << "\nSAVED: " << prefix << "_comparison.csv and " << prefix << "_summary.csv\n";
    if (quick)std::cout << "QUICK CHECK is intentionally incomplete; DO NOT report its pass counts as full results.\n";
}

// -----------------------------------------------------------------------------
// FULL LARGE-FRAME SAC / BIC / BUC with EXACTLY the same quality measurement
// function, sample counts, RNG initialization and acceptance rule as the earlier
// five-size T=3 formula study. Only N is changed to the two long frames.
// - 500 independent single-bit changes for SAC (whole output each time)
// - 400 changes for BIC (all 64 cyclic output-bit distances, whole output)
// - 400 random output frames for BUC (all whole output bytes)
// WARNING: long-frame FULL statistics can take a very long time. They are
// deliberately NOT made cheaper by sampling only parts of the input/output.
// The full output vector is used, but input positions are random as in the
// preceding small-frame study. CSV is flushed after every completed case.
// F2 and F2.5 coincide exactly at N=167772160. Its identical, deterministic
// quality measurements are reused to avoid an expensive redundant calculation.
// These are screening statistics, NOT a QKD cryptographic security proof.
// -----------------------------------------------------------------------------
struct FormulaLargeStatsAcc {
    int passed = 0;
    int total = 0;
    double sacSum = 0;
    double bicSum = 0;
    double bucSum = 0;
};
static void runFormulaLargeStatistics(unsigned long long& checksum) {
    formulaCheck();
    const int Ns[] = { 10485760, 167772160 };
    const double Rs[] = { 0.125, 0.425 };
    // Exactly the same as runFormulaStudy(checksum, false):
    const Samples smp{ 500, 0, 400, 400 };
    std::ofstream data("t3_formulas_large_statistics.csv");
    std::ofstream summary("t3_formulas_large_statistics_summary.csv");
    if (!data || !summary)
        throw std::runtime_error("Cannot create large-frame statistics CSV files");
    data << "variant,formula,N,r,M,T,K0_baseline,K3_per_round,theta_before_pi,"
        "theta_after_pi,theta_total,available_distance_levels,levels_covered,"
        "lambda_calls,pi_calls,gamma_calls,seq_ops,same_K_as_F2,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        "sac_trials,bic_trials,buc_trials,statistics_checked,"
        "reused_identical_stat_result,statistics_wall_seconds\n";
    summary << "variant_scope,formula,passed,total,mean_sac_percent,"
        "mean_bic_abs_rho,mean_buc_chi2_per_df,"
        "K0_at_N167772160,K3_at_N167772160,theta_total_at_N167772160,"
        "seq_ops_at_N167772160\n";

    FormulaLargeStatsAcc acc[3][4];
    std::cout << "\n=== LARGE-FRAME FULL STATISTICS: ORIGINAL VS T=3 FORMULAS ===\n"
        << "Frames: 10485760 and 167772160 bits; rates: 0.125 and 0.425.\n"
        << "113 and 123; baseline, F1, F2 and F2.5.\n"
        << "SAC=500, BIC=400 (64 shifts), BUC=400. "
        << "Identical methods and thresholds as small-frame study.\n"
        << "Full-frame output statistics: NO partial output sampling.\n"
        << "This run may be lengthy. Finished CSV rows are saved immediately.\n"
        << "F2/F2.5 at N=167772160 are mathematically IDENTICAL; "
        << "duplicate result will be reused and marked.\n" << std::flush;

    for (int N : Ns) for (double r : Rs) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const auto cs = formulaCases(N);
        const uint64_t initSeed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        for (int pi : {1, 2}) {
            Quality earlierF2;
            bool haveF2 = false;
            for (size_t j = 0; j < cs.size(); ++j) {
                const auto& c = cs[j];
                const bool reuse = j == 3 && haveF2 &&
                    c.K == cs[2].K && c.split == cs[2].split &&
                    c.T == cs[2].T;
                Quality q;
                double elapsed = 0.0;
                std::cout << "START N=" << N << " r=" << r
                    << " variant=" << (pi == 1 ? 113 : 123)
                    << " formula=" << c.name << " K=" << c.K
                    << " (Theta before/after Pi=" << c.split << '/'
                    << c.K - c.split << ')'
                    << (reuse ? " [reuse identical F2]" : "")
                    << "\n" << std::flush;
                if (reuse) {
                    q = earlierF2; // exact same function, initialization and RNG streams
                }
                else {
                    // Construct ONE large Variant at a time to keep memory bounded.
                    Variant v(N, r, cfg::C, c.T, 1, pi, 4, 1,
                        initSeed, true, c.K);
                    if (c.split > 0) v.setThetaSplitBeforePi(c.split);
                    const auto start = std::chrono::steady_clock::now();
                    q = measureQuality(v, dataSeed, nullptr, smp);
                    const auto finish = std::chrono::steady_clock::now();
                    elapsed = std::chrono::duration<double>(finish - start).count();
                    if (j == 2) { earlierF2 = q; haveF2 = true; }
                }
                const bool pass = acceptable(q);
                const int operations = formulaSeqOps(c);
                const int thetaTotal = c.T * c.K;
                for (int scope : {pi - 1, 2}) {
                    auto& a = acc[scope][j];
                    ++a.total;
                    a.passed += pass ? 1 : 0;
                    a.sacSum += q.sac;
                    a.bicSum += q.bicMean;
                    a.bucSum += q.buc;
                }
                data << (pi == 1 ? 113 : 123) << ',' << c.name << ',' << N << ','
                    << std::setprecision(10) << r << ','
                    << static_cast<int>(r * N + 0.5) << ','
                    << c.T << ',' << cs[0].K << ',' << c.K << ',' << c.split
                    << ',' << (c.K - c.split) << ',' << thetaTotal << ',' << lg
                    << ',' << (std::min)(lg, thetaTotal) << ',' << c.T << ',' << c.T
                    << ",1," << operations << ',' << (reuse ? 1 : 0) << ','
                    << q.sac << ',' << q.sacStd << ',' << q.bicMean << ','
                    << q.bicMax << ',' << q.buc << ',' << clsSAC(q.sac) << ','
                    << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                    << (pass ? 1 : 0) << ',' << smp.sac << ',' << smp.bic << ','
                    << smp.buc << ",1," << (reuse ? 1 : 0) << ',' << elapsed << '\n';
                data.flush();
                if (!data) throw std::runtime_error("Writing large-frame statistics CSV failed");
                checksum ^= static_cast<unsigned long long>(q.sac * 100000.0)
                    + static_cast<unsigned long long>(N)
                    + static_cast<unsigned long long>(j);
                std::cout << "DONE  N=" << N << " r=" << r
                    << " variant=" << (pi == 1 ? 113 : 123)
                    << " formula=" << c.name
                    << " SAC=" << std::fixed << std::setprecision(3) << q.sac
                    << " BIC=" << std::setprecision(6) << q.bicMean
                    << " BUC=" << std::setprecision(4) << q.buc
                    << " " << (pass ? "PASS" : "FAIL")
                    << " quality_time=" << std::setprecision(1)
                    << elapsed << "s\n" << std::flush;
            }
        }
    }
    for (int scope = 0; scope < 3; ++scope) for (size_t j = 0; j < 4; ++j) {
        const auto& a = acc[scope][j];
        const auto big = formulaCases(167772160);
        const auto& c = big[j];
        summary << (scope == 2 ? "ALL" : scope == 0 ? "113" : "123")
            << ',' << c.name << ',' << a.passed << ',' << a.total << ','
            << std::setprecision(10) << a.sacSum / a.total << ','
            << a.bicSum / a.total << ',' << a.bucSum / a.total << ','
            << big[0].K << ',' << c.K << ',' << c.K * c.T << ','
            << formulaSeqOps(c) << '\n';
    }
    summary.flush();
    if (!summary) throw std::runtime_error("Writing large statistics summary CSV failed");
    std::cout << "\nSAVED t3_formulas_large_statistics.csv and "
        << "t3_formulas_large_statistics_summary.csv\n"
        << "Reminder: these are screening metrics, not QKD security proofs.\n";
}

static void runFormulaLarge(unsigned long long& checksum) {
    formulaCheck();
    const int Ns[] = { 10485760,167772160 };
    const double Rs[] = { .125,.425 };
    std::ofstream csv("t3_formulas_large_timing.csv");
    if (!csv)throw std::runtime_error("Cannot create large timing CSV");
    csv << "variant,formula,N,r,T,K0_baseline,K3_per_round,theta_before_pi,theta_after_pi,"
        "theta_total,distance_levels,levels_covered,seq_ops,same_K_as_F2,"
        "t_median_ms,t_q1_ms,t_q3_ms,ratio_to_baseline,time_reps,statistics_checked\n";
    std::cout << "\n=== LARGE T3 FORMULAS: SPEED ONLY; NO STATISTICAL TESTS ===\n";
    for (int N : Ns)for (double r : Rs) {
        const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const auto cs = formulaCases(N);
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        for (int pi : {1, 2}) {
            double baseMs = 0;
            Timing f2Timing;
            for (size_t j = 0; j < cs.size(); ++j) {
                const auto& c = cs[j];
                Timing tm;
                if (j == 3 && c.K == cs[2].K) {
                    // Identical K, split and algorithm: reuse F2 measurement;
                    // no extra 168M-bit processing of the same transformation.
                    tm = f2Timing;
                }
                else {
                    // Construct ONE large variant at a time to limit memory usage.
                    Variant v(N, r, cfg::C, c.T, 1, pi, 4, 1, seed, true, c.K);
                    if (c.split > 0)v.setThetaSplitBeforePi(c.split);
                    std::vector<Hasher*> hs{ &v };
                    tm = measureTimingLong(hs, dataSeed, checksum, 5)[0];
                }
                if (j == 2)f2Timing = tm;
                const double ms = tm.tMed * 1e3;
                if (j == 0)baseMs = ms;
                csv << (pi == 1 ? 113 : 123) << ',' << c.name << ',' << N << ',' << r << ',' << c.T << ',' << cs[0].K << ','
                    << c.K << ',' << c.split << ',' << c.K - c.split << ',' << c.T * c.K << ',' << lg << ','
                    << (std::min)(lg, c.T * c.K) << ',' << formulaSeqOps(c) << ','
                    << (j == 3 && c.K == cs[2].K ? 1 : 0) << ','
                    << std::setprecision(9) << ms << ',' << tm.tQ1 * 1e3 << ',' << tm.tQ3 * 1e3 << ','
                    << ms / baseMs << ",5,0\n";
                std::cout << "N=" << N << " r=" << r << " variant=" << (pi == 1 ? 113 : 123)
                    << " " << c.name << " K3=" << c.K << " ops=" << formulaSeqOps(c)
                    << " time=" << std::fixed << std::setprecision(3) << ms << " ms\n";
                csv.flush();
            }
        }
    }
    std::cout << "SAVED t3_formulas_large_timing.csv (speed only, do not infer statistical quality).\n";
}


// ============================================================================
// BIG-FRAME OPTIMIZATION 2026-11-17
// Baseline: Lambda -> Pi -> Theta^(lg+1), T=1, Gamma once.
// Candidate: (Lambda -> Theta^floor(K/2) -> Pi -> Theta^ceil(K/2))^T,
// T in {2,3,4}. Every Theta stage has a GLOBAL stage index.
// Search only K>=1 such that seq_ops_new <= seq_ops_original-2:
//    D0 = K0+3, Dnew = T*(K+2)+1,
//    Kmax = floor(K0/T)-2.
// Use EXACT previous sampling (500/400/400, 64 BIC shifts), deterministic
// seeds, and previous pass rules. Compare 113 and 123 at r=0.125/0.425.
// Default / --opt-boundary: largest feasible K at each T (quick coverage).
// --opt-full: every K=1..Kmax (costly exhaustive search).
// --opt-quick: small-frame smoke check, reduced trials, never publish numbers.
// All statistical and speed measurements are performed on the running PC.
// CSV rows are flushed immediately; repeated calls skip complete previous rows.
// ============================================================================

struct OptCase {
    int T, K, pre;
    bool baseline;
};
static int optK0(int N) {
    return ceilLog2(static_cast<size_t>(N / cfg::C)) + cfg::BFLY_K_EXTRA;
}
static int optOps(const OptCase& c) {
    return c.T * (2 + c.K) + 1;
}
static int optMaxK(int N, int T) {
    // D(T,K) <= (K0+3)-2  => K <= floor(K0/T)-2.
    return optK0(N) / T - 2;
}
static std::vector<OptCase> optCases(int N, bool full) {
    const int k0 = optK0(N);
    std::vector<OptCase> out{ {1,k0,0,true} };
    for (int T = 2; T <= 4; ++T) {
        const int maxK = optMaxK(N, T);
        if (maxK < 1) continue;
        const int firstK = full ? 1 : maxK;
        for (int K = firstK; K <= maxK; ++K) {
            OptCase c{ T,K,K / 2,false };
            if (optOps(c) > k0 + 1)
                throw std::runtime_error("Optimization budget exceeded");
            out.push_back(c);
        }
    }
    return out;
}
static std::string optKey(int variant, int N, int rTag, int T, int K) {
    return std::to_string(variant) + "|" + std::to_string(N) + "|" +
        std::to_string(rTag) + "|" + std::to_string(T) + "|" + std::to_string(K);
}
static std::string optBaseKey(int variant, int N, int rTag) {
    return optKey(variant, N, rTag, 1, optK0(N));
}
static std::vector<std::string> optFields(const std::string& line) {
    std::vector<std::string> out;
    std::istringstream stream(line);
    std::string v;
    while (std::getline(stream, v, ',')) out.push_back(v);
    return out;
}
static std::string optHeader() {
    return "variant,N,r,mode,T,K0,K_per_round,theta_before_pi,theta_after_pi,"
        "theta_total,distance_levels,seq_ops,baseline_seq_ops,ops_saved,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        "t_median_ms,t_q1_ms,t_q3_ms,baseline_ms,time_ratio_to_baseline,"
        "strict_speed_ok,within_3pct,feasible_strict,feasible_3pct,"
        "sac_trials,bic_trials,buc_trials,time_reps";
}
static bool optFileExists(const std::string& path) {
    std::ifstream in(path);
    return in.good();
}
static std::set<std::string> optReadDone(const std::string& path,
    std::map<std::string, double>& baselineMs) {
    std::set<std::string> done;
    std::ifstream in(path);
    if (!in) return done;
    std::string s;
    if (!std::getline(in, s) || s != optHeader())
        throw std::runtime_error("Optimization CSV header mismatch; move/rename old file: " + path);
    while (std::getline(in, s)) {
        if (s.empty())continue;
        const auto f = optFields(s);
        if (f.size() != 36) throw std::runtime_error("Incomplete optimization CSV row; check: " + path);
        const int variant = std::stoi(f[0]);
        const int N = std::stoi(f[1]);
        const int rTag = static_cast<int>(std::llround(std::stod(f[2]) * 1000));
        const int T = std::stoi(f[4]), K = std::stoi(f[6]);
        const std::string key = optKey(variant, N, rTag, T, K);
        if (!done.insert(key).second)
            throw std::runtime_error("Duplicate optimization CSV key " + key);
        if (T == 1) baselineMs[key] = std::stod(f[23]);
    }
    return done;
}
static void optWritePlan(const std::string& path, bool full, bool quick) {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Cannot create optimization plan file");
    out << "N,K0,baseline_ops,distance_levels,T,K_per_round,theta_before_pi,"
        "theta_after_pi,theta_total,new_ops,ops_saved,fully_covers_levels,study_mode\n";
    const std::vector<int> sizes = quick ? std::vector<int>{40960} :
        std::vector<int>{ 10485760,167772160 };
    for (int N : sizes) {
        const int k0 = optK0(N), lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        const auto cs = optCases(N, full);
        for (const auto& c : cs) {
            out << N << ',' << k0 << ',' << k0 + 3 << ',' << lg << ',' << c.T << ',' << c.K << ',' << c.pre << ','
                << (c.K - c.pre) << ',' << c.T * c.K << ',' << optOps(c) << ','
                << (k0 + 3 - optOps(c)) << ',' << (c.T * c.K >= lg ? 1 : 0) << ','
                << (quick ? "SMOKE" : full ? "FULL" : "BOUNDARY") << '\n';
        }
    }
}
static void optVerify() {
    // Exact operation budgets on the two long-frame sizes.
    const auto cMax = optCases(167772160, false);
    const auto cMid = optCases(10485760, false);
    if (cMax.size() != 4 || cMax[0].K != 23 || cMax[1].K != 9 ||
        cMax[2].K != 5 || cMax[3].K != 3 ||
        cMid.size() != 4 || cMid[0].K != 19 || cMid[1].K != 7 ||
        cMid[2].K != 4 || cMid[3].K != 2)
        throw std::runtime_error("Optimization K depth budget regression failed");
    for (int N : {1280, 40960}) for (int pi : {1, 2}) {
        const auto seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const int k0 = optK0(N);
        Variant original(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
        Variant overrideBase(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, true, k0);
        std::mt19937_64 rng(0xA5B456ULL ^ static_cast<uint64_t>(N * pi));
        std::vector<uint64_t> x(original.inWords()), y(original.outWords()),
            y2(original.outWords());
        randomFill(x, static_cast<size_t>(N), rng);
        original.process(x.data(), y.data());
        overrideBase.process(x.data(), y2.data());
        if (y != y2) throw std::runtime_error("Optimization baseline differs from original");
        for (int T = 2; T <= 4; ++T) for (int K = 1; K <= 4; ++K) {
            Variant fast(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, K);
            Variant reference(N, .125, cfg::C, T, 1, pi, 4, 1, seed, false, K);
            if (K / 2 > 0) {
                fast.setThetaSplitBeforePi(K / 2);
                reference.setThetaSplitBeforePi(K / 2);
            }
            fast.process(x.data(), y.data()); reference.process(x.data(), y2.data());
            if (y != y2) throw std::runtime_error("Optimization split butterfly fast/reference mismatch");
        }
    }
    std::cout << "Optimization self-check PASS: K budgets, baseline identity, butterfly split\n";
}
static void optWriteSummary(const std::string& src, const std::string& dst) {
    std::ifstream in(src);
    if (!in) throw std::runtime_error("Cannot read optimization CSV for summary");
    std::string line;
    if (!std::getline(in, line) || line != optHeader())
        throw std::runtime_error("Optimization header mismatch during summary");
    struct Acc {
        int n = 0, passed = 0, speed = 0, feasible = 0, near = 0;
        double sumRatio = 0, sumTime = 0;
        int K0 = 0, baselineOps = 0, ops = 0, stages = 0;
    };
    std::map<std::string, Acc> acc;
    while (std::getline(in, line)) {
        if (line.empty())continue;
        auto f = optFields(line);
        if (f.size() != 36)throw std::runtime_error("Optimization summary CSV invalid row");
        const std::string key = f[1] + "|" + f[4] + "|" + f[6];
        auto& a = acc[key];
        ++a.n;
        a.passed += std::stoi(f[22]);
        a.speed += std::stoi(f[28]);
        a.feasible += std::stoi(f[30]);
        a.near += std::stoi(f[31]);
        a.sumRatio += std::stod(f[27]);
        a.sumTime += std::stod(f[23]);
        a.K0 = std::stoi(f[5]);
        a.baselineOps = std::stoi(f[12]);
        a.ops = std::stoi(f[11]);
        a.stages = std::stoi(f[9]);
    }
    std::ofstream out(dst);
    if (!out)throw std::runtime_error("Cannot write optimization summary CSV");
    out << "N,T,K_per_round,K0_baseline,theta_total,seq_ops,baseline_seq_ops,ops_saved,"
        "cases_run,stat_pass_count,strict_speed_ok_count,feasible_strict_count,"
        "feasible_within_3pct_count,all_four_stat_pass,all_four_feasible_strict,"
        "mean_speed_ratio,mean_time_ms\n";
    for (const auto& p : acc) {
        const auto& a = p.second;
        auto parts = std::vector<std::string>{};
        std::istringstream ss(p.first);
        std::string token;
        while (std::getline(ss, token, '|'))parts.push_back(token);
        if (parts.size() != 3)throw std::runtime_error("Internal summary group error");
        out << parts[0] << ',' << parts[1] << ',' << parts[2] << ','
            << a.K0 << ',' << a.stages << ',' << a.ops << ',' << a.baselineOps << ','
            << a.baselineOps - a.ops << ',' << a.n << ',' << a.passed << ',' << a.speed
            << ',' << a.feasible << ',' << a.near << ','
            << ((a.n == 4 && a.passed == 4) ? 1 : 0) << ','
            << ((a.n == 4 && a.feasible == 4) ? 1 : 0) << ','
            << std::setprecision(10) << a.sumRatio / a.n << ',' << a.sumTime / a.n << '\n';
    }
}
static void runBigOptimization(unsigned long long& checksum, bool full, bool quick) {
    optVerify();
    const std::string prefix = quick ? "butterfly_optimization_quick" :
        full ? "butterfly_optimization_full" : "butterfly_optimization";
    const std::string rawName = prefix + ".csv", summaryName = prefix + "_summary.csv";
    const std::string planName = prefix + "_plan.csv";
    const std::vector<int> sizes = quick ? std::vector<int>{40960} :
        std::vector<int>{ 10485760,167772160 };
    const Samples samples{ quick ? 30 : 500,0,quick ? 20 : 400,quick ? 20 : 400 };
    const int timeReps = quick ? 3 : 7;
    const double rates[] = { .125,.425 };
    optWritePlan(planName, full, quick);
    std::map<std::string, double> baselineMs;
    std::set<std::string> completed = optReadDone(rawName, baselineMs);
    const bool existing = optFileExists(rawName);
    std::ofstream raw(rawName, std::ios::app);
    if (!raw)throw std::runtime_error("Cannot append optimization CSV " + rawName);
    if (!existing)raw << optHeader() << '\n';
    raw.flush();
    std::cout << "\n=== BIG-FRAME BUTTERFLY OPTIMIZATION ===\n"
        << "Mode: " << (quick ? "QUICK SMOKE (NOT PUBLISHABLE)" : full ? "FULL K SWEEP" : "MAX-ALLOWED K BOUNDARY") << '\n'
        << "T=2,3,4; K>=1; Dnew<=Dbase-2; half-Theta / Pi / half-Theta.\n"
        << "SAC=" << samples.sac << " BIC=" << samples.bic << " BUC=" << samples.buc
        << "; same tests as earlier. Timing reps=" << timeReps << ".\n"
        << "Exact original baseline and variant seeds retained.\n"
        << "Rows flushed; re-run same mode to skip completed rows.\n"
        << "Saved plan: " << planName << "\n" << std::flush;
    for (int N : sizes) for (double r : rates) for (int pi : {1, 2}) {
        const int variant = pi == 1 ? 113 : 123;
        const int rTag = static_cast<int>(std::llround(r * 1000));
        const uint64_t initSeed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        const int k0 = optK0(N), baselineOps = k0 + 3;
        const auto cases = optCases(N, full);
        const std::string baseKey = optBaseKey(variant, N, rTag);
        for (const auto& c : cases) {
            const std::string key = optKey(variant, N, rTag, c.T, c.K);
            if (completed.count(key)) {
                std::cout << "SKIP completed: N=" << N << " r=" << std::fixed << std::setprecision(3) << r << " variant=" << variant
                    << " T=" << c.T << " K=" << c.K << '\n' << std::flush;
                continue;
            }
            std::cout << "START N=" << N << " r=" << std::fixed << std::setprecision(3) << r << " variant=" << variant
                << " T=" << c.T << " K=" << c.K << " Theta=" << c.T * c.K
                << " D=" << optOps(c) << " saved=" << baselineOps - optOps(c)
                << '\n' << std::flush;
            Variant v(N, r, cfg::C, c.T, 1, pi, 4, 1, initSeed, true, c.K);
            if (c.pre > 0) v.setThetaSplitBeforePi(c.pre);
            std::vector<Hasher*> hs{ &v };
            Timing tm = measureTimingLong(hs, dataSeed, checksum, timeReps)[0];
            const double ms = tm.tMed * 1000.0;
            if (c.baseline) baselineMs[baseKey] = ms;
            const auto it = baselineMs.find(baseKey);
            if (it == baselineMs.end())
                throw std::runtime_error("Baseline timing missing: " + baseKey);
            const double baseMs = it->second;
            const double ratio = ms / baseMs;
            const int saved = baselineOps - optOps(c);
            const bool strictSpeed = (ms <= baseMs);
            const bool nearSpeed = (ratio <= 1.03);
            const auto start = std::chrono::steady_clock::now();
            Quality q = measureQuality(v, dataSeed, nullptr, samples);
            const auto end = std::chrono::steady_clock::now();
            const bool pass = acceptable(q);
            const bool feasible = (!c.baseline && saved >= 2 && pass && strictSpeed);
            const bool nearFeasible = (!c.baseline && saved >= 2 && pass && nearSpeed);
            raw << variant << ',' << N << ',' << std::setprecision(8) << r << ','
                << (c.baseline ? "BASE_T1" : "SPLIT") << ',' << c.T << ',' << k0 << ',' << c.K
                << ',' << c.pre << ',' << c.K - c.pre << ',' << c.T * c.K << ','
                << ceilLog2(static_cast<size_t>(N / cfg::C)) << ',' << optOps(c)
                << ',' << baselineOps << ',' << saved << ','
                << std::setprecision(12) << q.sac << ',' << q.sacStd << ',' << q.bicMean
                << ',' << q.bicMax << ',' << q.buc << ',' << clsSAC(q.sac)
                << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc)
                << ',' << (pass ? 1 : 0) << ',' << ms << ',' << tm.tQ1 * 1000.0
                << ',' << tm.tQ3 * 1000.0 << ',' << baseMs << ',' << ratio
                << ',' << (strictSpeed ? 1 : 0) << ',' << (nearSpeed ? 1 : 0)
                << ',' << (feasible ? 1 : 0) << ',' << (nearFeasible ? 1 : 0)
                << ',' << samples.sac << ',' << samples.bic << ',' << samples.buc
                << ',' << timeReps << '\n';
            raw.flush();
            if (!raw)throw std::runtime_error("Could not write optimization row");
            completed.insert(key);
            const double qualitySeconds = std::chrono::duration<double>(end - start).count();
            std::cout << "DONE  T=" << c.T << " K=" << c.K
                << " SAC=" << std::fixed << std::setprecision(3) << q.sac
                << " BIC=" << std::setprecision(6) << q.bicMean
                << " BUC=" << std::setprecision(3) << q.buc
                << " pass=" << (pass ? "YES" : "NO")
                << " time=" << std::setprecision(3) << ms << "ms"
                << " ratio=" << std::setprecision(3) << ratio
                << " feasible=" << (feasible ? "YES" : "NO")
                << " stats_seconds=" << std::setprecision(1) << qualitySeconds
                << '\n' << std::flush;
        }
    }
    raw.close();
    optWriteSummary(rawName, summaryName);
    std::cout << "FINISHED. Files: " << rawName << ", " << summaryName
        << ", " << planName << "\n"
        << "Pass is preliminary SAC/BIC/BUC only, NOT proof of security.\n";
}


// ============================================================================
// EXACT 3-for-2 round exchange: Ktotal(T)=K0-3*(T-1).
// This is different from all earlier fixed-K-per-round experiments.
// We spread remainders rather than truncating every round separately.
// ============================================================================
struct ExchangeCase {
    int T = 1, K0 = 0, thetaTotal = 0;
    std::vector<int> roundTheta;
    bool baseline = false;
};
static int exchangeK0(int N) {
    return ceilLog2(static_cast<size_t>(N / cfg::C)) + cfg::BFLY_K_EXTRA;
}
static ExchangeCase exchangeCase(int N, int T) {
    if (T < 1 || T>4) throw std::runtime_error("exchange T must be 1..4");
    ExchangeCase c;
    c.T = T; c.K0 = exchangeK0(N); c.baseline = T == 1;
    c.thetaTotal = c.K0 - 3 * (T - 1);
    if (c.thetaTotal < 1) throw std::runtime_error("not enough stages for T at this frame size");
    const int q = c.thetaTotal / T, rem = c.thetaTotal % T;
    for (int i = 0; i < T; ++i)c.roundTheta.push_back(q + (i < rem ? 1 : 0));
    return c;
}
static int exchangeOps(const ExchangeCase& c) { return 2 * c.T + c.thetaTotal + 1; }
static std::string exchangeJoin(const std::vector<int>& v, int mode) {
    std::ostringstream out;
    for (size_t i = 0; i < v.size(); ++i) {
        if (i)out << '|';
        int x = v[i];
        if (mode == 1)x /= 2;
        if (mode == 2)x -= x / 2;
        out << x;
    }
    return out.str();
}
static std::string exchangeHeader() {
    return "variant,N,r,scheme,T,K0_baseline,theta_total,round_theta_counts,"
        "round_pre_pi,round_post_pi,distance_levels,theta_levels_covered,"
        "lambda_calls,pi_calls,gamma_calls,seq_ops,baseline_seq_ops,ops_saved,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        "t_median_ms,t_q1_ms,t_q3_ms,baseline_ms,time_ratio_to_baseline,"
        "strict_speed_ok,within_3pct,feasible_strict,feasible_3pct,"
        "sac_trials,bic_trials,buc_trials,time_reps";
}
static std::string exchangeKey(int variant, int N, int rTag, int T) {
    return std::to_string(variant) + "|" + std::to_string(N) + "|" +
        std::to_string(rTag) + "|" + std::to_string(T);
}
static void exchangeVerify() {
    const auto a = exchangeCase(167772160, 1);
    const auto b = exchangeCase(167772160, 2);
    const auto c = exchangeCase(167772160, 3);
    const auto d = exchangeCase(167772160, 4);
    if (a.K0 != 23 || a.thetaTotal != 23 || exchangeOps(a) != 26 ||
        exchangeJoin(b.roundTheta, 0) != "10|10" || exchangeOps(b) != 25 ||
        exchangeJoin(c.roundTheta, 0) != "6|6|5" || exchangeOps(c) != 24 ||
        exchangeJoin(d.roundTheta, 0) != "4|4|3|3" || exchangeOps(d) != 23)
        throw std::runtime_error("exchange 168M schedule or operation counts incorrect");
    const auto a2 = exchangeCase(10485760, 1);
    const auto b2 = exchangeCase(10485760, 2);
    const auto c2 = exchangeCase(10485760, 3);
    const auto d2 = exchangeCase(10485760, 4);
    if (a2.K0 != 19 || a2.thetaTotal != 19 || exchangeOps(a2) != 22 ||
        exchangeJoin(b2.roundTheta, 0) != "8|8" || exchangeOps(b2) != 21 ||
        exchangeJoin(c2.roundTheta, 0) != "5|4|4" || exchangeOps(c2) != 20 ||
        exchangeJoin(d2.roundTheta, 0) != "3|3|2|2" || exchangeOps(d2) != 19)
        throw std::runtime_error("exchange 10M schedule or operation counts incorrect");
    for (int N : {40960, 655360}) for (int pi : {1, 2}) {
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        std::mt19937_64 rng(0xDA7A51ULL ^ static_cast<uint64_t>(N * pi));
        Variant original(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
        Variant originalOverride(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, true, exchangeK0(N));
        const auto checkBase = exchangeCase(N, 1);
        Variant ourBaseline(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, true, checkBase.roundTheta[0]);
        std::vector<uint64_t> x(original.inWords()), y(original.outWords()), z(original.outWords());
        randomFill(x, static_cast<size_t>(N), rng);
        original.process(x.data(), y.data());
        originalOverride.process(x.data(), z.data());
        if (y != z)throw std::runtime_error("baseline changed with K override");
        ourBaseline.process(x.data(), z.data());
        if (y != z)throw std::runtime_error("exchange baseline differs from original");
        for (int T = 2; T <= 4; ++T) {
            const auto choice = exchangeCase(N, T);
            Variant fast(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, 1);
            Variant refv(N, .125, cfg::C, T, 1, pi, 4, 1, seed, false, 1);
            fast.setRoundButterflyCounts(choice.roundTheta);
            refv.setRoundButterflyCounts(choice.roundTheta);
            fast.process(x.data(), y.data());
            refv.process(x.data(), z.data());
            if (y != z)throw std::runtime_error("uneven schedule reference mismatch");
            // Equal 2-round schedules must also reproduce the old split implementation.
            if (N == 40960 && T == 2) {
                const int k = choice.roundTheta[0];
                Variant previous(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, k);
                if (k / 2 > 0)previous.setThetaSplitBeforePi(k / 2);
                previous.process(x.data(), z.data());
                if (y != z)throw std::runtime_error("two-round schedule differs from old split method");
            }
        }
    }
    std::cout << "EXCHANGE SELF-TEST PASS: exact stage counts, fast/reference, original baseline\n";
}
static void exchangeWritePlan(const std::string& path, bool quick, bool onlyMax) {
    std::ofstream out(path);
    if (!out)throw std::runtime_error("cannot open exchange plan file");
    out << "N,T,K0_baseline,theta_total,round_theta_counts,round_pre_pi,"
        "round_post_pi,distinct_distance_levels,theta_levels_covered,"
        "lambda_calls,pi_calls,gamma_calls,seq_ops,baseline_seq_ops,ops_saved\n";
    const std::vector<int> sizes = quick ? std::vector<int>{40960} :
        onlyMax ? std::vector<int>{167772160} :
        std::vector<int>{ 10485760,167772160 };
    for (int N : sizes)for (int T = 1; T <= 4; ++T) {
        auto c = exchangeCase(N, T);
        int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
        out << N << ',' << T << ',' << c.K0 << ',' << c.thetaTotal << ','
            << exchangeJoin(c.roundTheta, 0) << ','
            << (c.baseline ? std::string("0") : exchangeJoin(c.roundTheta, 1)) << ','
            << (c.baseline ? exchangeJoin(c.roundTheta, 0) : exchangeJoin(c.roundTheta, 2)) << ',' << lg << ',' << (std::min)(lg, c.thetaTotal)
            << ',' << T << ',' << T << ",1," << exchangeOps(c) << ',' << c.K0 + 3 << ','
            << c.K0 + 3 - exchangeOps(c) << '\n';
    }
}
static void exchangeSummarize(const std::string& rawName, const std::string& summaryName) {
    std::ifstream raw(rawName);
    if (!raw)throw std::runtime_error("cannot read exchange results for summary");
    std::string line;
    if (!std::getline(raw, line) || line != exchangeHeader())
        throw std::runtime_error("exchange CSV header mismatch");
    struct Acc {
        int count = 0, pass = 0, near = 0, fast = 0, feasible = 0, feasibleNear = 0;
        double ratio = 0, time = 0; int ops = 0, saved = 0, theta = 0;
    };
    std::map<std::pair<int, int>, Acc> acc;
    while (std::getline(raw, line)) {
        if (line.empty())continue;
        const auto f = optFields(line);
        if (f.size() != 40)throw std::runtime_error("malformed exchange results row");
        const int N = std::stoi(f[1]), T = std::stoi(f[4]);
        auto& a = acc[{N, T}];
        ++a.count;
        a.pass += std::stoi(f[26]); a.fast += std::stoi(f[32]);
        a.near += std::stoi(f[33]); a.feasible += std::stoi(f[34]);
        a.feasibleNear += std::stoi(f[35]);
        a.ratio += std::stod(f[31]); a.time += std::stod(f[27]);
        a.ops = std::stoi(f[15]); a.saved = std::stoi(f[17]); a.theta = std::stoi(f[6]);
    }
    std::ofstream out(summaryName);
    if (!out)throw std::runtime_error("cannot open exchange summary file");
    out << "N,T,theta_total,seq_ops,ops_saved,cases_completed,stat_pass_count,"
        "faster_or_equal_count,within_3pct_count,stat_and_speed_and_save2_count,"
        "stat_and_within3pct_and_save2_count,all_four_stat_pass,"
        "mean_ratio_to_baseline,mean_time_ms\n";
    for (const auto& pr : acc) {
        const auto& a = pr.second;
        out << pr.first.first << ',' << pr.first.second << ',' << a.theta << ',' << a.ops << ','
            << a.saved << ',' << a.count << ',' << a.pass << ',' << a.fast << ',' << a.near << ','
            << a.feasible << ',' << a.feasibleNear << ',' << (a.count == 4 && a.pass == 4 ? 1 : 0)
            << ',' << std::setprecision(12) << a.ratio / a.count << ',' << a.time / a.count << '\n';
    }
}
static void runRoundExchange(unsigned long long& checksum, bool quick, bool onlyMax = false) {
    exchangeVerify();
    const std::string prefix = quick ? "round_exchange_quick" :
        onlyMax ? "round_exchange_max" : "round_exchange_large";
    const std::string result = prefix + "_results.csv", summary = prefix + "_summary.csv",
        plan = prefix + "_plan.csv";
    exchangeWritePlan(plan, quick, onlyMax);
    const std::vector<int> sizes = quick ? std::vector<int>{40960} :
        onlyMax ? std::vector<int>{167772160} :
        std::vector<int>{ 10485760,167772160 };
    const Samples samples{ quick ? 30 : 500,0,quick ? 20 : 400,quick ? 20 : 400 };
    const int reps = quick ? 3 : 7;
    std::set<std::string> done;
    std::map<std::string, double> baselines;
    {
        std::ifstream in(result);
        if (in) {
            std::string line;
            if (!std::getline(in, line) || line != exchangeHeader())
                throw std::runtime_error("old exchange CSV schema differs; rename this results CSV");
            while (std::getline(in, line)) {
                if (line.empty())continue;
                const auto f = optFields(line);
                if (f.size() != 40)throw std::runtime_error("incomplete exchange CSV row - inspect it");
                const int variant = std::stoi(f[0]);
                const int N = std::stoi(f[1]);
                const int rTag = static_cast<int>(std::llround(std::stod(f[2]) * 1000));
                const int T = std::stoi(f[4]);
                const std::string key = exchangeKey(variant, N, rTag, T);
                if (!done.insert(key).second)throw std::runtime_error("duplicate exchange row");
                if (T == 1)baselines[exchangeKey(variant, N, rTag, 1)] = std::stod(f[27]);
            }
        }
    }
    std::ofstream raw(result, std::ios::app);
    if (!raw)throw std::runtime_error("cannot open exchange results file");
    if (!optFileExists(result) || raw.tellp() == std::streampos(0))raw << exchangeHeader() << '\n';
    raw.flush();
    std::cout << "\n=== EXACT 3 Theta -> Lambda + Pi ROUND EXCHANGE ===\n"
        << "T=1 BASE, T=2,3,4 candidates; theta total=K0-3*(T-1).\n"
        << "Remainders distributed across rounds, then split before/after Pi.\n"
        << "Full SAC/BIC/BUC trials " << samples.sac << "/" << samples.bic << "/" << samples.buc
        << "; repeated runs resume.\n";
    for (int N : sizes)for (double r : {0.125, 0.425})for (int pi : {1, 2}) {
        const int variant = (pi == 1 ? 113 : 123);
        const int rTag = static_cast<int>(std::llround(r * 1000));
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        for (int T = 1; T <= 4; ++T) {
            const auto c = exchangeCase(N, T);
            const std::string key = exchangeKey(variant, N, rTag, T);
            if (done.count(key)) {
                std::cout << "SKIP N=" << N << " r=" << r << " variant=" << variant << " T=" << T << '\n' << std::flush;
                continue;
            }
            std::cout << "START N=" << N << " r=" << r << " variant=" << variant
                << " T=" << T << " stages=" << exchangeJoin(c.roundTheta, 0)
                << " D=" << exchangeOps(c) << '\n' << std::flush;
            // Baseline is EXACT original path: no overridden round scheduling.
            std::unique_ptr<Variant> v;
            if (c.baseline)v.reset(new Variant(N, r, cfg::C, 1, 1, pi, 4, 1, seed));
            else {
                v.reset(new Variant(N, r, cfg::C, T, 1, pi, 4, 1, seed, true, 1));
                v->setRoundButterflyCounts(c.roundTheta, true);
            }
            std::vector<Hasher*> hs{ v.get() };
            const Timing tm = measureTimingLong(hs, dataSeed, checksum, reps)[0];
            const double ms = tm.tMed * 1000.0;
            if (T == 1)baselines[key] = ms;
            const std::string baseKey = exchangeKey(variant, N, rTag, 1);
            const auto bi = baselines.find(baseKey);
            if (bi == baselines.end())throw std::runtime_error("baseline missing when measuring candidate");
            const double baseMs = bi->second, ratio = ms / baseMs;
            const auto start = std::chrono::steady_clock::now();
            const Quality q = measureQuality(*v, dataSeed, nullptr, samples);
            const auto end = std::chrono::steady_clock::now();
            const bool pass = acceptable(q);
            const int saved = c.K0 + 3 - exchangeOps(c);
            const bool fast = ratio <= 1.0, near = ratio <= 1.03;
            const bool feasible = (!c.baseline && saved >= 2 && pass && fast);
            const bool feasibleNear = (!c.baseline && saved >= 2 && pass && near);
            const int lg = ceilLog2(static_cast<size_t>(N / cfg::C));
            raw << variant << ',' << N << ',' << std::setprecision(12) << r << ','
                << (c.baseline ? "BASE_T1" : "EXCHANGE") << ',' << T << ',' << c.K0 << ','
                << c.thetaTotal << ',' << exchangeJoin(c.roundTheta, 0) << ','
                << (c.baseline ? std::string("0") : exchangeJoin(c.roundTheta, 1)) << ','
                << (c.baseline ? exchangeJoin(c.roundTheta, 0) : exchangeJoin(c.roundTheta, 2)) << ','
                << lg << ',' << (std::min)(lg, c.thetaTotal) << ',' << T << ',' << T << ",1,"
                << exchangeOps(c) << ',' << c.K0 + 3 << ',' << saved << ','
                << q.sac << ',' << q.sacStd << ',' << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                << (pass ? 1 : 0) << ',' << ms << ',' << tm.tQ1 * 1000.0 << ',' << tm.tQ3 * 1000.0 << ','
                << baseMs << ',' << ratio << ',' << (fast ? 1 : 0) << ',' << (near ? 1 : 0) << ','
                << (feasible ? 1 : 0) << ',' << (feasibleNear ? 1 : 0) << ','
                << samples.sac << ',' << samples.bic << ',' << samples.buc << ',' << reps << '\n';
            raw.flush();
            if (!raw)throw std::runtime_error("exchange result write failed");
            done.insert(key);
            const double seconds = std::chrono::duration<double>(end - start).count();
            std::cout << "DONE T=" << T << " SAC=" << std::setprecision(3) << q.sac
                << " BIC=" << q.bicMean << " BUC=" << q.buc
                << " PASS=" << (pass ? "YES" : "NO")
                << " time_ms=" << ms << " ratio=" << ratio
                << " saved=" << saved << " stat_sec=" << seconds << '\n' << std::flush;
            exchangeSummarize(result, summary); // fresh partial summary after each line
        }
    }
    raw.close();
    exchangeSummarize(result, summary);
    std::cout << "SAVED " << result << ", " << summary << ", " << plan << "\n";
}

// ============================================================================
// EXPERIMENT: sparse distance schedules for butterfly, at fixed stage budget.
// We compare 3 choices of distance exponents, holding all other operations,
// stage coefficients, inputs, seeds and tests IDENTICAL.
// ============================================================================
enum class DistanceMode { Base, Prefix, SkipSmall, Spread };
static const char* distanceModeName(DistanceMode mode) {
    switch (mode) {
    case DistanceMode::Base: return "BASE_T1";
    case DistanceMode::Prefix: return "PREFIX";
    case DistanceMode::SkipSmall: return "SKIP_SMALL";
    case DistanceMode::Spread: return "SPREAD";
    }
    throw std::runtime_error("invalid distance mode");
}
static std::vector<int> distanceSchedule(int levels, int stages, DistanceMode mode) {
    if (levels < 1 || stages < 1 || stages > levels || mode == DistanceMode::Base)
        throw std::runtime_error("distanceSchedule: require 1 <= stages <= levels, candidate mode");
    std::vector<int> exponents;
    exponents.reserve(static_cast<size_t>(stages));
    for (int i = 0; i < stages; ++i) {
        int e = 0;
        if (mode == DistanceMode::Prefix) e = i;
        else if (mode == DistanceMode::SkipSmall) e = levels - stages + i;
        else if (mode == DistanceMode::Spread) {
            // Integer, evenly spaced selection with both endpoints included.
            // For stages = 1, favor the largest distance.
            e = stages == 1 ? levels - 1 :
                (i * (levels - 1) + (stages - 1) / 2) / (stages - 1);
        }
        else throw std::runtime_error("unsupported schedule");
        exponents.push_back(e);
    }
    if (static_cast<int>(std::set<int>(exponents.begin(), exponents.end()).size()) != stages)
        throw std::runtime_error("distance schedule unexpectedly repeats a distance");
    return exponents;
}
static std::string distanceList(const std::vector<int>& v) {
    std::ostringstream s;
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) s << '|';
        s << v[i];
    }
    return s.str();
}
static std::string distanceKey(int N, int variant, int rTag, int T, DistanceMode mode) {
    return std::to_string(N) + "|" + std::to_string(variant) + "|" +
        std::to_string(rTag) + "|" + std::to_string(T) + "|" + distanceModeName(mode);
}
static const std::vector<DistanceMode>& distanceCandidateModes() {
    static const std::vector<DistanceMode> modes{
        DistanceMode::Prefix, DistanceMode::SkipSmall, DistanceMode::Spread
    };
    return modes;
}
static std::string distanceHeader() {
    return "variant,N,r,mode,T,K0_baseline,distance_levels,theta_total,"
        "round_theta_counts,round_theta_pre_pi,round_theta_post_pi,"
        "distance_exponents,distinct_exponents,largest_distance_included,"
        "lambda_calls,pi_calls,gamma_calls,seq_ops,baseline_seq_ops,ops_saved,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        "t_median_ms,t_q1_ms,t_q3_ms,baseline_ms,time_ratio_to_baseline,"
        "strict_speed_ok,within_3pct,feasible_strict,feasible_3pct,"
        "sac_trials,bic_trials,buc_trials,time_reps";
}
static void distanceVerify() {
    // Check mathematical schedule properties, including high-distance coverage.
    for (int L : {5, 10, 18, 22}) {
        for (int S = 1; S <= L; ++S) {
            for (DistanceMode mode : distanceCandidateModes()) {
                const auto exp = distanceSchedule(L, S, mode);
                if (static_cast<int>(exp.size()) != S || exp.front() < 0 ||
                    exp.back() >= L ||
                    static_cast<int>(std::set<int>(exp.begin(), exp.end()).size()) != S)
                    throw std::runtime_error("invalid distance schedule test");
                if (mode == DistanceMode::Prefix && exp.back() != S - 1)
                    throw std::runtime_error("prefix differs from original distances");
                if (mode == DistanceMode::SkipSmall && (exp.front() != L - S || exp.back() != L - 1))
                    throw std::runtime_error("skip-small schedule mismatch");
                if (mode == DistanceMode::Spread && S > 1 &&
                    (exp.front() != 0 || exp.back() != L - 1))
                    throw std::runtime_error("spread schedule missing endpoints");
            }
        }
    }
    if (distanceList(distanceSchedule(22, 17, DistanceMode::SkipSmall)) !=
        "5|6|7|8|9|10|11|12|13|14|15|16|17|18|19|20|21")
        throw std::runtime_error("168M skip-small example incorrect");
    // Original and candidate paths must match their references, bit for bit.
    for (int N : {40960, 655360}) for (int pi : {1, 2}) {
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        std::mt19937_64 rng(0x313171F00DULL ^ static_cast<uint64_t>(N * pi));
        Variant base(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
        Variant baseReference(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, false);
        std::vector<uint64_t> x(base.inWords()), y(base.outWords()), z(base.outWords());
        randomFill(x, static_cast<size_t>(N), rng);
        base.process(x.data(), y.data());
        baseReference.process(x.data(), z.data());
        if (y != z) throw std::runtime_error("original baseline/reference mismatch");
        for (int T : {2, 3, 4}) {
            const ExchangeCase c = exchangeCase(N, T);
            const int L = ceilLog2(static_cast<size_t>(N / cfg::C));
            if (c.thetaTotal > L)
                throw std::runtime_error("candidate exceeds available distinct distance levels");
            Variant old(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, 1);
            old.setRoundButterflyCounts(c.roundTheta, true);
            old.process(x.data(), z.data());
            for (DistanceMode mode : distanceCandidateModes()) {
                Variant fast(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, 1);
                Variant slow(N, .125, cfg::C, T, 1, pi, 4, 1, seed, false, 1);
                const auto exp = distanceSchedule(L, c.thetaTotal, mode);
                fast.setRoundButterflyCounts(c.roundTheta, true);
                slow.setRoundButterflyCounts(c.roundTheta, true);
                fast.setButterflyDistancePowers(exp);
                slow.setButterflyDistancePowers(exp);
                fast.process(x.data(), y.data());
                slow.process(x.data(), z.data());
                if (y != z) throw std::runtime_error("custom fast/reference disagreement");
                if (mode == DistanceMode::Prefix) {
                    old.process(x.data(), z.data());
                    if (y != z) throw std::runtime_error("PREFIX changed previous experiment's bits");
                }
            }
        }
    }
    std::cout << "DISTANCE SELF-TEST PASS: baseline, all schedules, fast/reference and PREFIX regression\n";
}
static void distanceWritePlan(const std::string& path, const std::vector<int>& sizes) {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("failed to create distance plan");
    out << "N,mode,T,K0_baseline,L_levels,theta_total,round_counts,round_pre_pi,"
        "round_post_pi,distance_exponents,distinct_exponents,largest_distance_included,"
        "seq_ops,baseline_ops,ops_saved\n";
    for (int N : sizes) for (int T = 1; T <= 4; ++T) {
        const ExchangeCase c = exchangeCase(N, T);
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C));
        const auto writeCase = [&](DistanceMode mode) {
            const std::vector<int> exp = mode == DistanceMode::Base ?
                std::vector<int>() : distanceSchedule(L, c.thetaTotal, mode);
            std::vector<int> shown = exp;
            if (mode == DistanceMode::Base) {
                for (int st = 0; st < c.K0; ++st) shown.push_back(st % L);
            }
            const int distinct = static_cast<int>(std::set<int>(shown.begin(), shown.end()).size());
            const int high = std::find(shown.begin(), shown.end(), L - 1) != shown.end() ? 1 : 0;
            out << N << ',' << distanceModeName(mode) << ',' << T << ',' << c.K0
                << ',' << L << ',' << c.thetaTotal << ','
                << distanceList(c.roundTheta) << ','
                << (T == 1 ? "0" : exchangeJoin(c.roundTheta, 1)) << ','
                << (T == 1 ? distanceList(c.roundTheta) : exchangeJoin(c.roundTheta, 2)) << ','
                << distanceList(shown) << ',' << distinct << ',' << high << ','
                << exchangeOps(c) << ',' << c.K0 + 3 << ',' << c.K0 + 3 - exchangeOps(c) << '\n';
            };
        if (T == 1) writeCase(DistanceMode::Base);
        else for (DistanceMode mode : distanceCandidateModes()) writeCase(mode);
    }
}
static void distanceSummarize(const std::string& resultsPath, const std::string& summaryPath,
    int expectedPerMode) {
    std::ifstream in(resultsPath);
    if (!in) throw std::runtime_error("could not read distance results");
    std::string line;
    if (!std::getline(in, line) || line != distanceHeader())
        throw std::runtime_error("distance results header mismatch");
    struct Acc {
        int n = 0, pass = 0, faster = 0, within3 = 0, feasible = 0, feasible3 = 0;
        int theta = 0, ops = 0, saved = 0, distinct = 0, high = 0;
        double ratio = 0, ms = 0, minSac = 100, maxSac = 0;
    };
    std::map<std::pair<int, std::string>, Acc> map;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        const auto f = optFields(line);
        if (f.size() != 42) throw std::runtime_error("distance results has incomplete row");
        const int N = std::stoi(f[1]);
        const std::string label = std::string("T") + f[4] + "_" + f[3];
        Acc& a = map[{N, label}];
        ++a.n;
        a.theta = std::stoi(f[7]); a.distinct = std::stoi(f[12]); a.high = std::stoi(f[13]);
        a.ops = std::stoi(f[17]); a.saved = std::stoi(f[19]);
        a.pass += std::stoi(f[28]); a.faster += std::stoi(f[34]);
        a.within3 += std::stoi(f[35]); a.feasible += std::stoi(f[36]);
        a.feasible3 += std::stoi(f[37]); a.ratio += std::stod(f[33]);
        a.ms += std::stod(f[29]);
        const double sac = std::stod(f[20]);
        a.minSac = (std::min)(a.minSac, sac); a.maxSac = (std::max)(a.maxSac, sac);
    }
    std::ofstream out(summaryPath);
    if (!out) throw std::runtime_error("could not write distance summary");
    out << "N,T_and_mode,cases_completed,expected_cases,stat_pass_count,all_cases_pass,"
        "theta_total,distinct_exponents,largest_distance_included,seq_ops,ops_saved,"
        "strict_faster_count,within_3pct_count,passes_and_faster_and_save2,"
        "passes_and_within3pct_and_save2,mean_time_ratio,mean_time_ms,min_sac,max_sac\n";
    for (const auto& item : map) {
        const Acc& a = item.second;
        out << item.first.first << ',' << item.first.second << ',' << a.n << ',' << expectedPerMode
            << ',' << a.pass << ',' << (a.n == expectedPerMode && a.pass == a.n ? 1 : 0)
            << ',' << a.theta << ',' << a.distinct << ',' << a.high
            << ',' << a.ops << ',' << a.saved << ',' << a.faster << ',' << a.within3
            << ',' << a.feasible << ',' << a.feasible3 << ','
            << std::setprecision(12) << a.ratio / a.n << ',' << a.ms / a.n
            << ',' << a.minSac << ',' << a.maxSac << '\n';
    }
}
static void runDistanceStudy(unsigned long long& checksum, bool quick, bool maxOnly = false) {
    distanceVerify();
    const std::vector<int> sizes = quick ? std::vector<int>{40960} :
        maxOnly ? std::vector<int>{167772160} :
        std::vector<int>{ 10485760,167772160 };
    const std::string prefix = quick ? "theta_distance_quick" :
        maxOnly ? "theta_distance_max" : "theta_distance_large";
    const std::string resultsPath = prefix + "_results.csv";
    const std::string summaryPath = prefix + "_summary.csv";
    const std::string planPath = prefix + "_plan.csv";
    distanceWritePlan(planPath, sizes);
    const Samples samples{ quick ? 20 : 500,0,quick ? 15 : 400,quick ? 15 : 400 };
    const int reps = quick ? 3 : 7;
    std::set<std::string> done;
    std::map<std::string, double> baselineTimes;
    const std::string header = distanceHeader();
    const size_t columns = optFields(header).size();
    if (columns != 42) throw std::runtime_error("internal distance CSV header column count mismatch");
    {
        std::ifstream in(resultsPath);
        if (in) {
            std::string line;
            if (!std::getline(in, line) || line != header)
                throw std::runtime_error("existing distance CSV has different header; rename it before rerun");
            while (std::getline(in, line)) {
                if (line.empty()) continue;
                const auto f = optFields(line);
                if (f.size() != columns) throw std::runtime_error("incomplete distance CSV row; inspect file");
                const int variant = std::stoi(f[0]), N = std::stoi(f[1]);
                const int rTag = static_cast<int>(std::llround(std::stod(f[2]) * 1000));
                const int T = std::stoi(f[4]);
                const auto modeName = f[3];
                DistanceMode mode = DistanceMode::Base;
                if (modeName == "PREFIX") mode = DistanceMode::Prefix;
                else if (modeName == "SKIP_SMALL") mode = DistanceMode::SkipSmall;
                else if (modeName == "SPREAD") mode = DistanceMode::Spread;
                else if (modeName != "BASE_T1") throw std::runtime_error("unknown CSV schedule mode");
                const std::string key = distanceKey(N, variant, rTag, T, mode);
                if (!done.insert(key).second) throw std::runtime_error("duplicate distance CSV row");
                if (T == 1)baselineTimes[distanceKey(N, variant, rTag, 1, DistanceMode::Base)]
                    = std::stod(f[29]);
            }
        }
    }
    std::ofstream raw(resultsPath, std::ios::app);
    if (!raw)throw std::runtime_error("cannot open distance results for appending");
    if (!optFileExists(resultsPath) || raw.tellp() == std::streampos(0)) raw << header << '\n';
    raw.flush();
    std::cout << "\n=== DISTANCE SCHEDULE STUDY ===\n"
        << "BASE_T1 vs PREFIX / SKIP_SMALL / SPREAD for T=2,3,4\n"
        << "Theta_total=K0-3*(T-1); equal Theta count across modes.\n"
        << "Full SAC/BIC/BUC: " << samples.sac << '/' << samples.bic
        << '/' << samples.buc << "; resumable CSV after each case.\n" << std::flush;
    const std::vector<double> rates = quick ? std::vector<double>{0.125} :
        std::vector<double>{ 0.125,0.425 };
    const int expected = quick ? 2 : 4;
    for (int N : sizes) for (double r : rates) for (int pi : {1, 2}) {
        const int variant = pi == 1 ? 113 : 123;
        const int rTag = static_cast<int>(std::llround(r * 1000));
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C));
        for (int T = 1; T <= 4; ++T) {
            const ExchangeCase c = exchangeCase(N, T);
            const std::vector<DistanceMode> modes = T == 1 ?
                std::vector<DistanceMode>{DistanceMode::Base} : distanceCandidateModes();
            for (DistanceMode mode : modes) {
                const std::string key = distanceKey(N, variant, rTag, T, mode);
                if (done.count(key)) {
                    std::cout << "SKIP N=" << N << " r=" << r << " variant=" << variant
                        << " T=" << T << " " << distanceModeName(mode) << '\n' << std::flush;
                    continue;
                }
                const std::vector<int> exponents = mode == DistanceMode::Base ?
                    std::vector<int>() : distanceSchedule(L, c.thetaTotal, mode);
                std::vector<int> shown = exponents;
                if (mode == DistanceMode::Base)
                    for (int st = 0; st < c.K0; ++st)shown.push_back(st % L);
                const int distinct = static_cast<int>(std::set<int>(shown.begin(), shown.end()).size());
                const int high = std::find(shown.begin(), shown.end(), L - 1) != shown.end() ? 1 : 0;
                std::cout << "START N=" << N << " r=" << r << " variant=" << variant
                    << " T=" << T << " mode=" << distanceModeName(mode)
                    << " theta=" << c.thetaTotal << " round=" << distanceList(c.roundTheta)
                    << " exponents=" << distanceList(shown)
                    << " D=" << exchangeOps(c) << '\n' << std::flush;
                std::unique_ptr<Variant> v;
                if (T == 1) v.reset(new Variant(N, r, cfg::C, 1, 1, pi, 4, 1, seed));
                else {
                    v.reset(new Variant(N, r, cfg::C, T, 1, pi, 4, 1, seed, true, 1));
                    v->setRoundButterflyCounts(c.roundTheta, true);
                    v->setButterflyDistancePowers(exponents);
                }
                std::vector<Hasher*> hs{ v.get() };
                const Timing tm = measureTimingLong(hs, dataSeed, checksum, reps)[0];
                const double ms = tm.tMed * 1000.0;
                const std::string baseKey = distanceKey(N, variant, rTag, 1, DistanceMode::Base);
                if (T == 1) baselineTimes[baseKey] = ms;
                if (!baselineTimes.count(baseKey))
                    throw std::runtime_error("missing baseline time before distance candidate");
                const double baseMs = baselineTimes.at(baseKey), ratio = ms / baseMs;
                const auto start = std::chrono::steady_clock::now();
                const Quality q = measureQuality(*v, dataSeed, nullptr, samples);
                const auto stop = std::chrono::steady_clock::now();
                const bool pass = acceptable(q), faster = ratio <= 1.0, near = ratio <= 1.03;
                const int ops = exchangeOps(c), saved = c.K0 + 3 - ops;
                const bool feasible = (T > 1 && saved >= 2 && pass && faster);
                const bool feasible3 = (T > 1 && saved >= 2 && pass && near);
                raw << variant << ',' << N << ',' << std::setprecision(12) << r << ','
                    << distanceModeName(mode) << ',' << T << ',' << c.K0 << ',' << L << ',' << c.thetaTotal << ','
                    << distanceList(c.roundTheta) << ','
                    << (T == 1 ? "0" : exchangeJoin(c.roundTheta, 1)) << ','
                    << (T == 1 ? distanceList(c.roundTheta) : exchangeJoin(c.roundTheta, 2)) << ','
                    << distanceList(shown) << ',' << distinct << ',' << high << ','
                    << T << ',' << T << ",1," << ops << ',' << c.K0 + 3 << ',' << saved << ','
                    << q.sac << ',' << q.sacStd << ',' << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                    << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                    << (pass ? 1 : 0) << ',' << ms << ',' << tm.tQ1 * 1000.0 << ',' << tm.tQ3 * 1000.0 << ','
                    << baseMs << ',' << ratio << ',' << (faster ? 1 : 0) << ',' << (near ? 1 : 0) << ','
                    << (feasible ? 1 : 0) << ',' << (feasible3 ? 1 : 0) << ','
                    << samples.sac << ',' << samples.bic << ',' << samples.buc << ',' << reps << '\n';
                raw.flush();
                if (!raw)throw std::runtime_error("failed to flush distance CSV row");
                done.insert(key);
                const double seconds = std::chrono::duration<double>(stop - start).count();
                std::cout << "DONE  N=" << N << " T=" << T << " " << distanceModeName(mode)
                    << " SAC=" << std::setprecision(4) << q.sac
                    << " BIC=" << q.bicMean << " BUC=" << q.buc
                    << " PASS=" << (pass ? "YES" : "NO")
                    << " time_ms=" << ms << " ratio=" << ratio
                    << " saved=" << saved << " stat_sec=" << seconds << '\n' << std::flush;
                distanceSummarize(resultsPath, summaryPath, expected);
            }
        }
    }
    raw.close();
    distanceSummarize(resultsPath, summaryPath, expected);
    std::cout << "DONE. CSV files: " << resultsPath << ", " << summaryPath << ", " << planPath << '\n';
}


// ============================================================================
// THETA ITERATOR / TEACHER'S PRUNING-AND-ALTERNATION EXPERIMENT, 2026-11-17.
// This extends the previous big-frame experiment WITHOUT changing baseline.
// A: SKIP_SMALL (previous successful control),
// B: SKIP_SMALL_ZIGZAG (same levels, alternating first,last globally),
// C: KEEP1OF3_ASC (literal: skip two, keep third, then ascending),
// D: KEEP1OF3_ZIGZAG (same thinned set, alternate first/last),
// E: KEEP1OF3_EDGES_ZIGZAG (thinned set but preserve min/max),
// F: KEEP2OF3_ZIGZAG (gentler pruning; omit every third level).
// The teacher's literal pruning changes the ACTUAL number of Theta stages.
// We report actual counts, depth, speed and stats; do not conflate with the
// equal-stage-budget A/B comparison. All iterators continue across T rounds.
// Full: 10,485,760 and 167,772,160 bits, 113/123, r=.125/.425;
// SAC/BIC/BUC 500/400/400, time medians over 7 repeats; resume by CSV.
// The baseline's extra 23rd/19th step repeats level 0; candidate pruning
// operates on L DISTINCT levels 0..L-1, which is explicitly disclosed.
// ============================================================================

enum class IteratorMode {
    Baseline, SkipSmall, SkipSmallZigzag, Keep1of3Ascending,
    Keep1of3Zigzag, Keep1of3EdgesZigzag, Keep2of3Zigzag
};
static const char* iteratorName(IteratorMode mode) {
    switch (mode) {
    case IteratorMode::Baseline: return "BASE_T1";
    case IteratorMode::SkipSmall: return "SKIP_SMALL";
    case IteratorMode::SkipSmallZigzag: return "SKIP_SMALL_ZIGZAG";
    case IteratorMode::Keep1of3Ascending: return "KEEP1OF3_ASC";
    case IteratorMode::Keep1of3Zigzag: return "KEEP1OF3_ZIGZAG";
    case IteratorMode::Keep1of3EdgesZigzag: return "KEEP1OF3_EDGES_ZIGZAG";
    case IteratorMode::Keep2of3Zigzag: return "KEEP2OF3_ZIGZAG";
    }
    throw std::runtime_error("unknown iterator mode");
}
static const std::vector<IteratorMode>& iteratorCandidates() {
    static const std::vector<IteratorMode> all = {
        IteratorMode::SkipSmall, IteratorMode::SkipSmallZigzag,
        IteratorMode::Keep1of3Ascending, IteratorMode::Keep1of3Zigzag,
        IteratorMode::Keep1of3EdgesZigzag, IteratorMode::Keep2of3Zigzag
    };
    return all;
}
static std::vector<int> iteratorZigzag(const std::vector<int>& sortedAscending) {
    std::vector<int> v;
    v.reserve(sortedAscending.size());
    size_t a = 0, b = sortedAscending.size();
    while (a < b) {
        v.push_back(sortedAscending[a++]);
        if (a < b) v.push_back(sortedAscending[--b]);
    }
    return v;
}
static std::vector<int> iteratorSchedule(int L, int budget, IteratorMode mode) {
    if (mode == IteratorMode::Baseline || L < 3 || budget<1 || budget>L)
        throw std::runtime_error("invalid iterator schedule input");
    std::vector<int> chosen;
    switch (mode) {
    case IteratorMode::SkipSmall:
    case IteratorMode::SkipSmallZigzag:
        // Keep previous experiment's EXACT stage budget and set of levels.
        for (int e = L - budget; e < L; ++e)chosen.push_back(e);
        break;
    case IteratorMode::Keep1of3Ascending:
    case IteratorMode::Keep1of3Zigzag:
    case IteratorMode::Keep1of3EdgesZigzag:
        // Teacher's literal wording: two removed, third retained, starting
        // at exponent 0 towards higher distances. One in each triple: 2,5,8...
        for (int e = 2; e < L; e += 3)chosen.push_back(e);
        if (mode == IteratorMode::Keep1of3EdgesZigzag) {
            // One controlled alternative: preserve both extremal distances
            // WITHOUT increasing the number of retained stages.
            if (chosen.size() >= 2) {
                chosen.front() = 0;
                chosen.back() = L - 1;
                std::sort(chosen.begin(), chosen.end());
                chosen.erase(std::unique(chosen.begin(), chosen.end()), chosen.end());
                if (chosen.size() < 2) throw std::runtime_error("endpoint mode lost selected stages");
            }
            else if (chosen.size() == 1) {
                // Both endpoints cannot be represented by a single stage.
                chosen[0] = L - 1;
            }
        }
        break;
    case IteratorMode::Keep2of3Zigzag:
        // Less aggressive control: retain two levels in each triple.
        for (int e = 0; e < L; ++e) if (e % 3 != 2) chosen.push_back(e);
        break;
    default: throw std::runtime_error("unsupported iterator schedule");
    }
    if (chosen.empty())throw std::runtime_error("pruned all butterfly levels");
    if (mode == IteratorMode::SkipSmallZigzag ||
        mode == IteratorMode::Keep1of3Zigzag ||
        mode == IteratorMode::Keep1of3EdgesZigzag ||
        mode == IteratorMode::Keep2of3Zigzag) chosen = iteratorZigzag(chosen);
    for (int e : chosen) if (e < 0 || e >= L)throw std::runtime_error("iterator exponent out of bounds");
    if (std::set<int>(chosen.begin(), chosen.end()).size() != chosen.size())
        throw std::runtime_error("iterator has repeated distance exponents");
    return chosen;
}
static std::vector<int> iteratorRoundCounts(int total, int T) {
    if (total < 1 || T < 1)throw std::runtime_error("invalid iterator round counts");
    std::vector<int> counts;
    const int q = total / T, r = total % T;
    for (int i = 0; i < T; ++i)counts.push_back(q + (i < r ? 1 : 0));
    if (std::accumulate(counts.begin(), counts.end(), 0) != total)
        throw std::runtime_error("round counts lost stage remainder");
    return counts;
}
static std::string iteratorHeader() {
    return "variant,N,r,mode,T,K0_baseline,L_distance_levels,theta_budget,theta_actual,"
        "round_theta_counts,round_pre_pi,round_post_pi,distance_exponents,"
        "distinct_levels,max_distance_included,min_distance_included,"
        "lambda_calls,pi_calls,gamma_calls,seq_ops,baseline_ops,ops_saved,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        "t_median_ms,t_q1_ms,t_q3_ms,baseline_ms,time_ratio_to_baseline,"
        "strict_speed_ok,within_3pct,stat_speed_save2,stat_near_save2,"
        "sac_trials,bic_trials,buc_trials,time_reps";
}
static std::string iteratorKey(int N, int variant, int rTag, int T, IteratorMode m) {
    return std::to_string(N) + "|" + std::to_string(variant) + "|" +
        std::to_string(rTag) + "|" + std::to_string(T) + "|" + iteratorName(m);
}
static void iteratorVerify() {
    // Mathematical checks: fair SKIP_SMALL control, zigzag set preservation,
    // distinctness, endpoint variants and real number of remaining stages.
    for (int L : {5, 8, 10, 18, 22}) {
        for (int T = 2; T <= 4; ++T) {
            const int budget = (L + 1) - 3 * (T - 1);
            if (budget < 1) continue;
            const auto baseline = distanceSchedule(L, budget, DistanceMode::SkipSmall);
            const auto plain = iteratorSchedule(L, budget, IteratorMode::SkipSmall);
            if (plain != baseline)throw std::runtime_error("SKIP_SMALL changed original schedule");
            for (IteratorMode mode : iteratorCandidates()) {
                auto seq = iteratorSchedule(L, budget, mode);
                auto sorted = seq;
                std::sort(sorted.begin(), sorted.end());
                if (sorted.size() != std::set<int>(sorted.begin(), sorted.end()).size())
                    throw std::runtime_error("schedule not distinct");
                if (mode == IteratorMode::SkipSmallZigzag && sorted != baseline)
                    throw std::runtime_error("zigzag changed the matching level set");
                if (mode == IteratorMode::Keep1of3EdgesZigzag &&
                    ((sorted.size() >= 2 && (sorted.front() != 0 || sorted.back() != L - 1)) ||
                        (sorted.size() == 1 && sorted.back() != L - 1)))
                    throw std::runtime_error("endpoints missing");
                if (mode == IteratorMode::Keep1of3Ascending &&
                    static_cast<int>(seq.size()) != L / 3)
                    throw std::runtime_error("incorrect one-of-three count");
                const auto cc = iteratorRoundCounts((int)seq.size(), T);
                if (std::accumulate(cc.begin(), cc.end(), 0) != (int)seq.size())
                    throw std::runtime_error("iterator round counts do not sum");
            }
        }
    }
    // Fixed examples from requested large frames.
    if (distanceList(iteratorSchedule(18, 16, IteratorMode::SkipSmallZigzag)) !=
        "2|17|3|16|4|15|5|14|6|13|7|12|8|11|9|10")
        throw std::runtime_error("10M zigzag example mismatch");
    if (distanceList(iteratorSchedule(22, 20, IteratorMode::Keep1of3Ascending)) !=
        "2|5|8|11|14|17|20")
        throw std::runtime_error("max frame teacher literal mismatch");
    // Bit-for-bit self tests: original fast/reference, old SKIP_SMALL,
    // and every new schedule in fast/reference kernels. Global stage iterator
    // must NOT restart at the next round.
    for (int N : {40960, 655360})for (int pi : {1, 2}) {
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        std::mt19937_64 gen(0x194FA1ULL ^ static_cast<uint64_t>(N * pi));
        Variant base(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
        Variant baseRef(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, false);
        std::vector<uint64_t> x(base.inWords()), y(base.outWords()), z(base.outWords());
        randomFill(x, static_cast<size_t>(N), gen);
        base.process(x.data(), y.data());
        baseRef.process(x.data(), z.data());
        if (y != z)throw std::runtime_error("iterator baseline mismatch");
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C));
        for (int T : {2, 3, 4}) {
            const int budget = (L + 1) - 3 * (T - 1);
            if (budget < 1)continue;
            for (IteratorMode mode : iteratorCandidates()) {
                const auto ex = iteratorSchedule(L, budget, mode);
                const auto counts = iteratorRoundCounts(static_cast<int>(ex.size()), T);
                Variant fast(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, 1);
                Variant slow(N, .125, cfg::C, T, 1, pi, 4, 1, seed, false, 1);
                fast.setRoundButterflyCounts(counts, true);
                slow.setRoundButterflyCounts(counts, true);
                fast.setButterflyDistancePowers(ex);
                slow.setButterflyDistancePowers(ex);
                fast.process(x.data(), y.data());
                slow.process(x.data(), z.data());
                if (y != z)throw std::runtime_error("iterator fast/reference mismatch");
                if (mode == IteratorMode::SkipSmall) {
                    Variant old(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, 1);
                    old.setRoundButterflyCounts(iteratorRoundCounts(budget, T), true);
                    old.setButterflyDistancePowers(distanceSchedule(L, budget, DistanceMode::SkipSmall));
                    old.process(x.data(), z.data());
                    if (y != z)throw std::runtime_error("old SKIP_SMALL regression mismatch");
                }
            }
        }
    }
    std::cout << "ITERATOR SELF-TEST PASS: original, matching budgets, exact teacher selection, zigzag, fast/reference\n";
}
static void iteratorWritePlan(const std::string& path, const std::vector<int>& sizes,
    const std::vector<int>& Tvalues) {
    std::ofstream out(path);
    if (!out)throw std::runtime_error("cannot create iterator plan");
    out << "N,T,mode,K0_baseline,L_levels,theta_budget,theta_actual,round_counts,"
        "pre_pi,post_pi,distance_exponents,distinct_levels,has_max_distance,"
        "has_min_distance,seq_ops,baseline_ops,ops_saved,constant_budget\n";
    for (int N : sizes)for (int T : Tvalues) {
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C));
        const int K0 = exchangeK0(N), budget = K0 - 3 * (T - 1);
        const auto modes = T == 1 ? std::vector<IteratorMode>{IteratorMode::Baseline} : iteratorCandidates();
        for (IteratorMode m : modes) {
            const std::vector<int> ex = m == IteratorMode::Baseline ?
                std::vector<int>() : iteratorSchedule(L, budget, m);
            std::vector<int> shown = ex;
            if (T == 1)for (int st = 0; st < K0; ++st)shown.push_back(st % L);
            const int total = (int)shown.size();
            const auto counts = iteratorRoundCounts(total, T);
            const int D = 2 * T + total + 1;
            out << N << ',' << T << ',' << iteratorName(m) << ',' << K0 << ',' << L << ',' << budget << ',' << total << ','
                << distanceList(counts) << ',' << (T == 1 ? "0" : exchangeJoin(counts, 1)) << ','
                << (T == 1 ? distanceList(counts) : exchangeJoin(counts, 2)) << ','
                << distanceList(shown) << ',' << std::set<int>(shown.begin(), shown.end()).size() << ','
                << (std::find(shown.begin(), shown.end(), L - 1) != shown.end() ? 1 : 0) << ','
                << (std::find(shown.begin(), shown.end(), 0) != shown.end() ? 1 : 0) << ','
                << D << ',' << K0 + 3 << ',' << K0 + 3 - D << ',' << (total == budget ? 1 : 0) << '\n';
        }
    }
}
static void iteratorSummarize(const std::string& rawPath, const std::string& summaryPath, int expected) {
    std::ifstream in(rawPath);
    if (!in)throw std::runtime_error("cannot read iterator results");
    std::string line;
    if (!std::getline(in, line) || line != iteratorHeader())
        throw std::runtime_error("iterator CSV header mismatch");
    const auto hdr = optFields(line);
    std::map<std::string, size_t> cols;
    for (size_t i = 0; i < hdr.size(); ++i)cols[hdr[i]] = i;
    struct Acc {
        int count = 0, pass = 0, fast = 0, near = 0, feas = 0, feas3 = 0;
        int theta = 0, D = 0, saved = 0, budget = 0;
        double ratio = 0, ms = 0, minSAC = 100, maxSAC = 0;
    };
    std::map<std::pair<int, std::string>, Acc> acc;
    while (std::getline(in, line)) {
        if (line.empty())continue;
        const auto f = optFields(line);
        if (f.size() != hdr.size())throw std::runtime_error("bad iterator CSV row");
        const auto field = [&](const char* s)->const std::string& {return f.at(cols.at(s)); };
        const int N = std::stoi(field("N"));
        Acc& a = acc[{N, "T" + field("T") + "_" + field("mode")}];
        ++a.count;
        a.theta = std::stoi(field("theta_actual"));
        a.budget = std::stoi(field("theta_budget"));
        a.D = std::stoi(field("seq_ops"));
        a.saved = std::stoi(field("ops_saved"));
        a.pass += std::stoi(field("acceptable"));
        a.fast += std::stoi(field("strict_speed_ok"));
        a.near += std::stoi(field("within_3pct"));
        a.feas += std::stoi(field("stat_speed_save2"));
        a.feas3 += std::stoi(field("stat_near_save2"));
        a.ratio += std::stod(field("time_ratio_to_baseline"));
        a.ms += std::stod(field("t_median_ms"));
        const double s = std::stod(field("sac_percent"));
        a.minSAC = (std::min)(a.minSAC, s); a.maxSAC = (std::max)(a.maxSAC, s);
    }
    std::ofstream out(summaryPath);
    if (!out)throw std::runtime_error("cannot create iterator summary");
    out << "N,T_and_mode,cases_completed,expected_cases,stat_pass_count,all_cases_pass,"
        "theta_budget,theta_actual,seq_ops,ops_saved,faster_count,within_3pct_count,"
        "pass_and_faster_and_save2,pass_and_within3pct_and_save2,"
        "mean_time_ratio,mean_time_ms,min_sac,max_sac\n";
    for (const auto& kv : acc) {
        const auto& a = kv.second;
        out << kv.first.first << ',' << kv.first.second << ',' << a.count << ',' << expected << ','
            << a.pass << ',' << (a.count == expected && a.pass == a.count ? 1 : 0) << ','
            << a.budget << ',' << a.theta << ',' << a.D << ',' << a.saved << ','
            << a.fast << ',' << a.near << ',' << a.feas << ',' << a.feas3 << ','
            << std::setprecision(12) << a.ratio / a.count << ',' << a.ms / a.count << ','
            << a.minSAC << ',' << a.maxSAC << '\n';
    }
}
static void runIteratorStudy(unsigned long long& checksum, int selection) {
    // selection: 0 full; 1 quick; 2 max frame only; 3 both large frames T=2 only.
    iteratorVerify();
    const bool quick = selection == 1, onlyMax = selection == 2, t2only = selection == 3;
    const std::string prefix = quick ? "theta_iterator_quick" :
        onlyMax ? "theta_iterator_max" : t2only ? "theta_iterator_t2" : "theta_iterator_large";
    const std::string rawPath = prefix + "_results.csv";
    const std::string summaryPath = prefix + "_summary.csv";
    const std::string planPath = prefix + "_plan.csv";
    const std::vector<int> sizes = quick ? std::vector<int>{40960} :
        onlyMax ? std::vector<int>{167772160} :
        std::vector<int>{ 10485760,167772160 };
    const std::vector<int> Ts = t2only ? std::vector<int>{1, 2} : std::vector<int>{ 1,2,3,4 };
    iteratorWritePlan(planPath, sizes, Ts);
    const Samples samples{ quick ? 25 : 500,0,quick ? 20 : 400,quick ? 20 : 400 };
    const int reps = quick ? 3 : 7;
    const std::vector<double> rates = quick ? std::vector<double>{0.125} :
        std::vector<double>{ 0.125,0.425 };
    const int expected = quick ? 2 : 4;
    const std::string header = iteratorHeader();
    const auto fields = optFields(header);
    std::map<std::string, size_t> idx;
    for (size_t j = 0; j < fields.size(); ++j)idx[fields[j]] = j;
    std::set<std::string> done;
    std::map<std::string, double> baselineTimes;
    {
        std::ifstream in(rawPath);
        if (in) {
            std::string line;
            if (!std::getline(in, line) || line != header)
                throw std::runtime_error("old iterator CSV header does not match; rename it");
            while (std::getline(in, line)) {
                if (line.empty())continue;
                const auto f = optFields(line);
                if (f.size() != fields.size())throw std::runtime_error("incomplete iterator CSV row");
                const auto get = [&](const char* n)->const std::string& {return f.at(idx.at(n)); };
                const int N = std::stoi(get("N")), variant = std::stoi(get("variant"));
                const int rTag = (int)std::llround(std::stod(get("r")) * 1000);
                const int T = std::stoi(get("T"));
                IteratorMode mode = IteratorMode::Baseline;
                if (get("mode") != "BASE_T1") {
                    bool found = false;
                    for (IteratorMode m : iteratorCandidates()) if (get("mode") == iteratorName(m)) {
                        mode = m; found = true; break;
                    }
                    if (!found)throw std::runtime_error("unknown iterator mode in CSV");
                }
                const std::string key = iteratorKey(N, variant, rTag, T, mode);
                if (!done.insert(key).second)throw std::runtime_error("duplicate iterator CSV row");
                if (T == 1)baselineTimes[key] = std::stod(get("t_median_ms"));
            }
        }
    }
    std::ofstream raw(rawPath, std::ios::app);
    if (!raw)throw std::runtime_error("cannot create/append iterator results");
    if (raw.tellp() == std::streampos(0))raw << header << '\n';
    raw.flush();
    std::cout << "\n=== COMMON ITERATOR, PRUNING AND ZIGZAG DISTANCE STUDY ===\n"
        << "Control SKIP_SMALL plus teacher 2-out-1 selection and zigzag orders.\n"
        << "Modes with different Theta counts ARE NOT matched-cost comparisons.\n"
        << "SAC/BIC/BUC trials " << samples.sac << '/' << samples.bic << '/' << samples.buc
        << ", rows saved immediately; resume by rerun in same folder.\n" << std::flush;
    for (int N : sizes)for (double r : rates)for (int pi : {1, 2}) {
        const int variant = pi == 1 ? 113 : 123;
        const int rTag = (int)std::llround(r * 1000);
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, r);
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C));
        const int K0 = exchangeK0(N);
        for (int T : Ts) {
            const int budget = K0 - 3 * (T - 1);
            const auto modes = T == 1 ? std::vector<IteratorMode>{IteratorMode::Baseline} : iteratorCandidates();
            for (IteratorMode mode : modes) {
                const std::string key = iteratorKey(N, variant, rTag, T, mode);
                if (done.count(key)) {
                    std::cout << "SKIP N=" << N << " r=" << r << " variant=" << variant << " T=" << T
                        << " " << iteratorName(mode) << '\n' << std::flush;
                    continue;
                }
                const auto ex = mode == IteratorMode::Baseline ? std::vector<int>() :
                    iteratorSchedule(L, budget, mode);
                const int actual = mode == IteratorMode::Baseline ? K0 : (int)ex.size();
                const auto counts = iteratorRoundCounts(actual, T);
                std::vector<int> shown = ex;
                if (T == 1)for (int st = 0; st < K0; ++st)shown.push_back(st % L);
                const int D = 2 * T + actual + 1;
                const int saved = K0 + 3 - D;
                const int distinct = (int)std::set<int>(shown.begin(), shown.end()).size();
                const int maxLevel = (std::find(shown.begin(), shown.end(), L - 1) != shown.end());
                const int minLevel = (std::find(shown.begin(), shown.end(), 0) != shown.end());
                std::cout << "START N=" << N << " r=" << r << " variant=" << variant
                    << " T=" << T << " mode=" << iteratorName(mode)
                    << " budget=" << budget << " theta_actual=" << actual
                    << " rounds=" << distanceList(counts)
                    << " exponents=" << distanceList(shown) << " D=" << D << '\n' << std::flush;
                std::unique_ptr<Variant> v;
                if (T == 1)v.reset(new Variant(N, r, cfg::C, 1, 1, pi, 4, 1, seed));
                else {
                    v.reset(new Variant(N, r, cfg::C, T, 1, pi, 4, 1, seed, true, 1));
                    v->setRoundButterflyCounts(counts, true);
                    v->setButterflyDistancePowers(ex);
                }
                std::vector<Hasher*> hs{ v.get() };
                const Timing tm = measureTimingLong(hs, dataSeed, checksum, reps)[0];
                const double ms = tm.tMed * 1000.0;
                const std::string baseKey = iteratorKey(N, variant, rTag, 1, IteratorMode::Baseline);
                if (T == 1)baselineTimes[baseKey] = ms;
                auto base = baselineTimes.find(baseKey);
                if (base == baselineTimes.end())throw std::runtime_error("baseline time missing for case");
                const double ratio = ms / base->second;
                const auto start = std::chrono::steady_clock::now();
                const Quality q = measureQuality(*v, dataSeed, nullptr, samples);
                const auto stop = std::chrono::steady_clock::now();
                const bool pass = acceptable(q), fast = ratio <= 1.0, near = ratio <= 1.03;
                const bool goal = (T > 1 && pass && saved >= 2 && fast);
                const bool goal3 = (T > 1 && pass && saved >= 2 && near);
                std::ostringstream rec;
                rec << variant << ',' << N << ',' << std::setprecision(12) << r << ','
                    << iteratorName(mode) << ',' << T << ',' << K0 << ',' << L << ',' << budget << ',' << actual << ','
                    << distanceList(counts) << ',' << (T == 1 ? "0" : exchangeJoin(counts, 1)) << ','
                    << (T == 1 ? distanceList(counts) : exchangeJoin(counts, 2)) << ','
                    << distanceList(shown) << ',' << distinct << ',' << maxLevel << ',' << minLevel << ','
                    << T << ',' << T << ",1," << D << ',' << K0 + 3 << ',' << saved << ','
                    << q.sac << ',' << q.sacStd << ',' << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                    << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                    << (pass ? 1 : 0) << ',' << ms << ',' << tm.tQ1 * 1000.0 << ',' << tm.tQ3 * 1000.0 << ','
                    << base->second << ',' << ratio << ',' << (fast ? 1 : 0) << ',' << (near ? 1 : 0) << ','
                    << (goal ? 1 : 0) << ',' << (goal3 ? 1 : 0) << ','
                    << samples.sac << ',' << samples.bic << ',' << samples.buc << ',' << reps;
                if (optFields(rec.str()).size() != fields.size())
                    throw std::runtime_error("internal iterator CSV column mismatch");
                raw << rec.str() << '\n'; raw.flush();
                if (!raw)throw std::runtime_error("iterator CSV flush failed");
                done.insert(key);
                const double sec = std::chrono::duration<double>(stop - start).count();
                std::cout << "DONE  N=" << N << " T=" << T << " " << iteratorName(mode)
                    << " SAC=" << std::setprecision(4) << q.sac
                    << " BIC=" << q.bicMean << " BUC=" << q.buc
                    << " PASS=" << (pass ? "YES" : "NO") << " time_ms=" << ms
                    << " ratio=" << ratio << " saved=" << saved
                    << " stat_sec=" << sec << '\n' << std::flush;
                iteratorSummarize(rawPath, summaryPath, expected);
            }
        }
    }
    raw.close(); iteratorSummarize(rawPath, summaryPath, expected);
    std::cout << "SAVED " << rawPath << ", " << summaryPath << ", " << planPath << '\n';
}
// ============================================================================


// ============================================================================
// PAPER-2026: Teacher's round-dependent distance selection for large frames.
// BASE: original Lambda -> Pi -> Theta^(L+1), Gamma once, T=1.
// Each NEW round: Lambda -> Pi -> Theta^(K_t), Gamma once at end.
// K_total = K0 - 3*(T-1), remainder allocated to earliest rounds.
// Distance "scales" in teacher.docx are 1-based; here we store exponents 0..L-1.
// Its K'' was UNDEFINED: explicitly interpret K'' = L (number of levels).
// DOC_LITERAL follows the printed round formulas exactly (duplicates possible).
// DOC_UNIQUE keeps those target levels but resolves duplicate selections using
// the nearest unused level in [2,L-1], prioritizing low/high direction.
// OLD_SPLIT_CONTROL is previous Lambda->Theta^a->Pi->Theta^b and uses the
// highest K_total levels in ascending order; measured separately as a control.
// All K_t and distance lists are logged in plan & results CSV.
// ============================================================================

enum class PaperMode { Baseline, DocLiteral, DocUnique, OldSplitControl };
static const char* paperName(PaperMode m) {
    switch (m) {
    case PaperMode::Baseline: return "BASE_T1";
    case PaperMode::DocLiteral: return "DOC_LITERAL";
    case PaperMode::DocUnique: return "DOC_UNIQUE";
    case PaperMode::OldSplitControl: return "OLD_SPLIT_CONTROL";
    }
    throw std::runtime_error("invalid paper mode");
}
static std::vector<int> paperSchedule(int L, int T, const std::vector<int>& counts, PaperMode mode) {
    if (L < 4 || T < 2 || T>4 || (int)counts.size() != T)
        throw std::runtime_error("bad paper schedule dimensions");
    const int total = std::accumulate(counts.begin(), counts.end(), 0);
    if (total < 1)throw std::runtime_error("paper Theta budget must be positive");
    std::vector<int> ex;
    ex.reserve((size_t)total);
    if (mode == PaperMode::OldSplitControl) {
        if (total > L)throw std::runtime_error("control requires stages <= L");
        for (int e = L - total; e < L; ++e)ex.push_back(e);
        return ex;
    }
    if (mode != PaperMode::DocLiteral && mode != PaperMode::DocUnique)
        throw std::runtime_error("baseline has no custom distance schedule");
    // 1-based round t and 1-based distance-level index, as written in source.
    // Teacher: 2+t, (K''+1-t), 2+t+(T+1), K''+1-t-(T+1), ...
    // K'' := L; converting 1-based level to 0-based exponent.
    std::set<int> used;
    for (int t = 1; t <= T; ++t) {
        for (int j = 0; j < counts[(size_t)(t - 1)]; ++j) {
            const int k = j / 2;
            const bool low = (j % 2 == 0);
            const int proposed = low ? 1 + t + k * (T + 1) : L - t - k * (T + 1);
            if (proposed < 0 || proposed >= L)
                throw std::runtime_error("teacher literal level outside valid dimensions");
            int e = proposed;
            if (mode == PaperMode::DocUnique && used.count(e)) {
                // DOC-UNIQUE is an explicitly documented extension, not a
                // claim that the supervisor defined collision handling.
                // On a low-side step search toward larger levels first;
                // on a high-side step toward smaller levels first.
                const int lo = 2, hi = L - 1;
                int best = -1, bestDist = 100000;
                for (int candidate = lo; candidate <= hi; ++candidate) {
                    if (used.count(candidate))continue;
                    const int dist = std::abs(candidate - proposed);
                    const bool directional = (low ? candidate >= proposed : candidate <= proposed);
                    // 2-pass ranking: close first, then favor natural direction.
                    const int score = 2 * dist + (directional ? 0 : 1);
                    if (score < bestDist) { bestDist = score; best = candidate; }
                }
                if (best < 0)throw std::runtime_error("no spare distinct distance level");
                e = best;
            }
            ex.push_back(e);
            used.insert(e);
        }
    }
    if ((int)ex.size() != total)
        throw std::runtime_error("lost paper stages in schedule generation");
    if (mode == PaperMode::DocUnique && (int)used.size() != total)
        throw std::runtime_error("DOC_UNIQUE failed to remove repeats");
    return ex;
}
static std::string paperHeader() {
    return "variant,N,r,mode,T,K0_baseline,L_levels,K_total,theta_actual,"
        "round_theta_counts,round_distance_exponents,distance_exponents,"
        "distinct_levels,duplicate_levels,max_distance_included,"
        "lambda_calls,pi_calls,gamma_calls,seq_ops,baseline_ops,ops_saved,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        "t_median_ms,t_q1_ms,t_q3_ms,throughput_mbps,baseline_ms,time_ratio,"
        "faster,within_3pct,stat_and_faster_and_save2,stat_and_near_and_save2,"
        "sac_trials,bic_trials,buc_trials,time_reps";
}
static std::string paperKey(int N, int variant, int rTag, int T, PaperMode mode) {
    return std::to_string(N) + "|" + std::to_string(variant) + "|" +
        std::to_string(rTag) + "|" + std::to_string(T) + "|" + paperName(mode);
}
static std::string paperByRound(const std::vector<int>& levels, const std::vector<int>& counts) {
    std::ostringstream os;
    size_t at = 0;
    for (size_t t = 0; t < counts.size(); ++t) {
        if (t)os << ';';
        for (int j = 0; j < counts[t]; ++j) {
            if (j)os << '|';
            os << levels.at(at++);
        }
    }
    if (at != levels.size())throw std::runtime_error("paper per-round count mismatch");
    return os.str();
}
static void paperVerify() {
    for (int L : {14, 18, 22})for (int T : {2, 3, 4}) {
        const int K0 = L + 1, Ktotal = K0 - 3 * (T - 1);
        const auto counts = iteratorRoundCounts(Ktotal, T);
        for (PaperMode mode : {PaperMode::DocLiteral, PaperMode::DocUnique, PaperMode::OldSplitControl}) {
            auto ex = paperSchedule(L, T, counts, mode);
            if ((int)ex.size() != Ktotal)throw std::runtime_error("paper lost stage");
            if ((int)counts.size() != T)throw std::runtime_error("paper round count wrong");
            for (int e : ex)if (e < 0 || e >= L)throw std::runtime_error("paper exponent out of bounds");
            if (mode == PaperMode::DocUnique || mode == PaperMode::OldSplitControl)
                if ((int)std::set<int>(ex.begin(), ex.end()).size() != Ktotal)
                    throw std::runtime_error("paper duplicate stages in unique mode");
            if (2 * T + Ktotal + 1 != K0 + 3 - (T - 1))
                throw std::runtime_error("paper sequential depth wrong");
        }
    }
    // Regression of baseline and identical fast/reference kernels for the new
    // round order (Lambda -> Pi -> Theta). Include both variants and all modes.
    for (int N : {40960, 655360})for (int pi : {1, 2}) {
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        std::mt19937_64 rng(0xA907FACEULL ^ (uint64_t)(N * pi));
        Variant original(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
        Variant originalRef(N, .125, cfg::C, 1, 1, pi, 4, 1, seed, false);
        std::vector<uint64_t> input(original.inWords()), out(original.outWords()), ref(original.outWords());
        randomFill(input, (size_t)N, rng);
        original.process(input.data(), out.data());
        originalRef.process(input.data(), ref.data());
        if (out != ref)throw std::runtime_error("paper original mismatch");
        const int L = ceilLog2((size_t)(N / cfg::C));
        for (int T : {2, 3, 4}) {
            const int Ktotal = (L + 1) - 3 * (T - 1);
            if (Ktotal < 1)continue;
            const auto cc = iteratorRoundCounts(Ktotal, T);
            for (PaperMode mode : {PaperMode::DocLiteral, PaperMode::DocUnique, PaperMode::OldSplitControl}) {
                const auto ex = paperSchedule(L, T, cc, mode);
                const bool split = (mode == PaperMode::OldSplitControl);
                Variant f(N, .125, cfg::C, T, 1, pi, 4, 1, seed, true, 1);
                Variant r(N, .125, cfg::C, T, 1, pi, 4, 1, seed, false, 1);
                f.setRoundButterflyCounts(cc, split); r.setRoundButterflyCounts(cc, split);
                f.setButterflyDistancePowers(ex); r.setButterflyDistancePowers(ex);
                f.process(input.data(), out.data());
                r.process(input.data(), ref.data());
                if (out != ref)throw std::runtime_error("paper fast/reference mismatch");
            }
        }
    }
    std::cout << "PAPER-2026 SELF-TEST PASS: original and round-distance schedules (fast/reference)\n";
}
static void paperWritePlan(const std::string& dest, const std::vector<int>& sizes, bool control) {
    std::ofstream f(dest);
    if (!f)throw std::runtime_error("cannot write paper plan");
    f << "N,T,mode,K0,L,K_total,round_counts,round_exponents,exponents,"
        "distinct_levels,duplicate_levels,min_exponent,max_exponent,"
        "ops,baseline_ops,ops_saved,round_architecture,Kdoubleprime_assumed\n";
    for (int N : sizes)for (int T : {1, 2, 3, 4}) {
        const int L = ceilLog2((size_t)(N / cfg::C)), K0 = L + 1;
        const int k = K0 - 3 * (T - 1);
        if (k < 1)continue;
        const auto counts = iteratorRoundCounts(k, T);
        std::vector<PaperMode> modes = T == 1 ? std::vector<PaperMode>{PaperMode::Baseline} :
            std::vector<PaperMode>{ PaperMode::DocLiteral,PaperMode::DocUnique };
        if (control && T == 2)modes.push_back(PaperMode::OldSplitControl);
        for (PaperMode m : modes) {
            auto ex = m == PaperMode::Baseline ? std::vector<int>() : paperSchedule(L, T, counts, m);
            if (T == 1)for (int j = 0; j < K0; ++j)ex.push_back(j % L);
            std::set<int> unique(ex.begin(), ex.end());
            const auto mm = std::minmax_element(ex.begin(), ex.end());
            const int D = 2 * T + (int)ex.size() + 1;
            f << N << ',' << T << ',' << paperName(m) << ',' << K0 << ',' << L << ',' << k << ','
                << distanceList(counts) << ",\"" << paperByRound(ex, counts) << "\","
                << distanceList(ex) << ',' << unique.size() << ',' << (ex.size() - unique.size()) << ','
                << *mm.first << ',' << *mm.second << ',' << D << ',' << K0 + 3 << ',' << K0 + 3 - D << ','
                << (m == PaperMode::OldSplitControl ? "L_THETA_PI_THETA" : "L_PI_THETA") << ',' << L << '\n';
        }
    }
}
static void paperSummarize(const std::string& path, const std::string& dest, int expected) {
    std::ifstream in(path);
    if (!in)throw std::runtime_error("missing paper CSV to summarize");
    std::string line;
    if (!std::getline(in, line) || line != paperHeader())
        throw std::runtime_error("paper CSV header unexpected");
    auto hdr = optFields(line);
    std::map<std::string, size_t> idx;
    for (size_t i = 0; i < hdr.size(); ++i)idx[hdr[i]] = i;
    struct A {
        int cases = 0, pass = 0, near = 0, fast = 0, possible = 0, depth = 0, theta = 0;
        double ratio = 0, ms = 0, minSac = 100, maxSac = 0;
    };
    std::map<std::pair<int, std::string>, A> groups;
    while (std::getline(in, line)) {
        if (line.empty())continue;
        const auto f = optFields(line);
        if (f.size() != hdr.size())throw std::runtime_error("malformed paper CSV row");
        const auto get = [&](const char* name)->const std::string& {return f.at(idx.at(name)); };
        const int N = std::stoi(get("N"));
        A& a = groups[{N, "T" + get("T") + "_" + get("mode")}];
        ++a.cases;
        a.pass += std::stoi(get("acceptable"));
        a.near += std::stoi(get("within_3pct"));
        a.fast += std::stoi(get("faster"));
        a.possible += std::stoi(get("stat_and_near_and_save2"));
        a.theta = std::stoi(get("theta_actual"));
        a.depth = std::stoi(get("seq_ops"));
        a.ms += std::stod(get("t_median_ms"));
        a.ratio += std::stod(get("time_ratio"));
        a.minSac = std::min(a.minSac, std::stod(get("sac_percent")));
        a.maxSac = std::max(a.maxSac, std::stod(get("sac_percent")));
    }
    std::ofstream out(dest);
    out << "N,configuration,completed,expected,stat_pass,all_pass,"
        "theta,seq_ops,faster_cases,within3pct_cases,feasible_cases,"
        "mean_time_ms,mean_ratio,min_sac,max_sac\n";
    for (const auto& v : groups) {
        const A& a = v.second;
        out << v.first.first << ',' << v.first.second << ',' << a.cases << ',' << expected << ','
            << a.pass << ',' << (a.cases == expected && a.pass == a.cases ? 1 : 0) << ','
            << a.theta << ',' << a.depth << ',' << a.fast << ',' << a.near << ',' << a.possible << ','
            << std::setprecision(12) << a.ms / a.cases << ',' << a.ratio / a.cases << ','
            << a.minSac << ',' << a.maxSac << '\n';
    }
}
static void paperRun(unsigned long long& checksum, int mode) {
    // 0 full: 3 article sizes, 113/123, two rates, 500/400/400.
    // 1 quick: 40,960 bits, variant 113, r .125, reduced trials.
    // 2 max: full trials at 167,772,160 bits only.
    // 3 full with one added T2 previous-known-good architectural control.
    paperVerify();
    const bool quick = (mode == 1), onlyMax = (mode == 2), control = (mode == 3);
    const std::string prefix = quick ? "paper2026_quick" : onlyMax ? "paper2026_max" :
        control ? "paper2026_with_control" : "paper2026";
    const std::string result = prefix + "_results.csv", summary = prefix + "_summary.csv", plan = prefix + "_plan.csv";
    const std::vector<int> sizes = quick ? std::vector<int>{40960} :
        onlyMax ? std::vector<int>{167772160} :
        std::vector<int>{ 655360,10485760,167772160 };
    const std::vector<double> rates = quick ? std::vector<double>{.125} :
        std::vector<double>{ .125,.425 };
    const Samples trials = { quick ? 25 : 500,0,quick ? 20 : 400,quick ? 20 : 400 };
    const int reps = quick ? 3 : 7;
    const int expected = quick ? 1 : 4;
    paperWritePlan(plan, sizes, control);
    const std::string header = paperHeader();
    const auto fields = optFields(header);
    std::map<std::string, size_t> col;
    for (size_t i = 0; i < fields.size(); ++i)col[fields[i]] = i;
    std::set<std::string> done;
    std::map<std::string, double> baselines;
    {
        std::ifstream in(result);
        if (in) {
            std::string line;
            if (!std::getline(in, line) || line != header)
                throw std::runtime_error("existing paper CSV header mismatch; move old file away");
            while (std::getline(in, line)) {
                if (line.empty())continue;
                const auto f = optFields(line);
                if (f.size() != fields.size())throw std::runtime_error("incomplete paper CSV row");
                const auto get = [&](const char* n)->const std::string& {return f.at(col.at(n)); };
                PaperMode m = PaperMode::Baseline;
                if (get("mode") == "DOC_LITERAL")m = PaperMode::DocLiteral;
                else if (get("mode") == "DOC_UNIQUE")m = PaperMode::DocUnique;
                else if (get("mode") == "OLD_SPLIT_CONTROL")m = PaperMode::OldSplitControl;
                else if (get("mode") != "BASE_T1")throw std::runtime_error("unknown mode in paper CSV");
                const int N = std::stoi(get("N")), v = std::stoi(get("variant"));
                const int rate = (int)std::llround(std::stod(get("r")) * 1000);
                const int T = std::stoi(get("T"));
                const std::string k = paperKey(N, v, rate, T, m);
                if (!done.insert(k).second)throw std::runtime_error("duplicate paper CSV row");
                if (T == 1)baselines[k] = std::stod(get("t_median_ms"));
            }
        }
    }
    std::ofstream out(result, std::ios::app);
    if (!out)throw std::runtime_error("cannot create paper result file");
    if (out.tellp() == std::streampos(0))out << header << '\n';
    out.flush();
    std::cout << "\n=== PAPER 2026: THREE SIZES, TEACHER DISTANCE SCHEDULE ===\n"
        << "Rounds: Lambda -> Pi -> Theta^k (baseline is original).\n"
        << "Kdoubleprime := L; 1-based levels converted to exponent indices.\n"
        << "DOC_LITERAL may repeat levels; DOC_UNIQUE resolves duplicates explicitly.\n"
        << "Trials SAC/BIC/BUC: " << trials.sac << '/' << trials.bic << '/' << trials.buc
        << "; median timing reps " << reps << "; CSV resumed on rerun.\n" << std::flush;
    for (int N : sizes)for (double r : rates)for (int pi : {1, 2}) {
        if (quick && pi == 2)continue;
        const int variant = pi == 1 ? 113 : 123;
        const int rTag = (int)std::llround(r * 1000);
        const uint64_t seed = cfg::SEED_VAR ^ (uint64_t)N;
        const uint64_t dataSeed = cfgSeed(N, r);
        const int L = ceilLog2((size_t)(N / cfg::C)), K0 = L + 1;
        for (int T : {1, 2, 3, 4}) {
            const int total = K0 - 3 * (T - 1);
            if (total < 1)continue;
            const auto counts = iteratorRoundCounts(total, T);
            std::vector<PaperMode> modes = T == 1 ? std::vector<PaperMode>{PaperMode::Baseline} :
                std::vector<PaperMode>{ PaperMode::DocLiteral,PaperMode::DocUnique };
            if (control && T == 2)modes.push_back(PaperMode::OldSplitControl);
            for (PaperMode m : modes) {
                const auto key = paperKey(N, variant, rTag, T, m);
                if (done.count(key)) {
                    std::cout << "SKIP N=" << N << " variant=" << variant << " r=" << r
                        << " T=" << T << ' ' << paperName(m) << '\n' << std::flush;
                    continue;
                }
                std::vector<int> ex = m == PaperMode::Baseline ? std::vector<int>() : paperSchedule(L, T, counts, m);
                if (m == PaperMode::Baseline)for (int s = 0; s < K0; ++s)ex.push_back(s % L);
                std::set<int> distinct(ex.begin(), ex.end());
                const int d = 2 * T + total + 1;
                const int saved = K0 + 3 - d;
                std::cout << "START N=" << N << " r=" << r << " var=" << variant << " T=" << T
                    << " mode=" << paperName(m) << " Theta=" << total
                    << " rounds=" << distanceList(counts) << " exponents=" << distanceList(ex)
                    << " distinct=" << distinct.size() << " ops=" << d << '\n' << std::flush;
                std::unique_ptr<Variant> v;
                if (m == PaperMode::Baseline) v.reset(new Variant(N, r, cfg::C, 1, 1, pi, 4, 1, seed));
                else {
                    const bool split = (m == PaperMode::OldSplitControl);
                    v.reset(new Variant(N, r, cfg::C, T, 1, pi, 4, 1, seed, true, 1));
                    v->setRoundButterflyCounts(counts, split);
                    v->setButterflyDistancePowers(ex);
                }
                std::vector<Hasher*> list{ v.get() };
                const auto tm = measureTimingLong(list, dataSeed, checksum, reps)[0];
                const double ms = tm.tMed * 1000;
                const std::string baseKey = paperKey(N, variant, rTag, 1, PaperMode::Baseline);
                if (T == 1)baselines[baseKey] = ms;
                auto b = baselines.find(baseKey);
                if (b == baselines.end())throw std::runtime_error("baseline timing missing");
                const double ratio = ms / b->second;
                const auto begin = std::chrono::steady_clock::now();
                const Quality q = measureQuality(*v, dataSeed, nullptr, trials);
                const auto end = std::chrono::steady_clock::now();
                const bool pass = acceptable(q), faster = ratio <= 1.0, near = ratio <= 1.03;
                const bool good = (T > 1 && pass && saved >= 2 && faster);
                const bool goodNear = (T > 1 && pass && saved >= 2 && near);
                std::ostringstream row;
                row << variant << ',' << N << ',' << std::setprecision(12) << r << ',' << paperName(m) << ','
                    << T << ',' << K0 << ',' << L << ',' << total << ',' << ex.size() << ','
                    << distanceList(counts) << ",\"" << paperByRound(ex, counts) << "\","
                    << distanceList(ex) << ',' << distinct.size() << ',' << (ex.size() - distinct.size()) << ','
                    << (distinct.count(L - 1) ? 1 : 0) << ',' << T << ',' << T << ",1," << d << ',' << K0 + 3 << ',' << saved << ','
                    << q.sac << ',' << q.sacStd << ',' << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                    << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                    << (pass ? 1 : 0) << ',' << ms << ',' << tm.tQ1 * 1000 << ',' << tm.tQ3 * 1000 << ','
                    << (double)N / (1000.0 * ms) << ',' << b->second << ',' << ratio << ','
                    << (faster ? 1 : 0) << ',' << (near ? 1 : 0) << ',' << (good ? 1 : 0) << ',' << (goodNear ? 1 : 0) << ','
                    << trials.sac << ',' << trials.bic << ',' << trials.buc << ',' << reps;
                if (optFields(row.str()).size() != fields.size())
                    throw std::runtime_error("wrong paper CSV column count");
                out << row.str() << '\n'; out.flush();
                if (!out)throw std::runtime_error("CSV write failed");
                done.insert(key);
                paperSummarize(result, summary, expected);
                const double sec = std::chrono::duration<double>(end - begin).count();
                std::cout << "DONE  T=" << T << ' ' << paperName(m)
                    << " SAC=" << std::setprecision(4) << q.sac
                    << " BIC=" << q.bicMean << " BUC=" << q.buc
                    << " PASS=" << (pass ? "YES" : "NO") << " time_ms=" << ms
                    << " ratio=" << ratio << " saved=" << saved << " stat_sec=" << sec
                    << '\n' << std::flush;
            }
        }
    }
    out.close(); paperSummarize(result, summary, expected);
    std::cout << "SAVED " << result << ", " << summary << ", " << plan << "\n";
}

static double paperMedian(std::vector<double> a) {
    if (a.empty())throw std::runtime_error("empty baseline profile samples");
    std::sort(a.begin(), a.end());
    return a[a.size() / 2];
}
static void paperBaselinePrimitiveProfile(bool quick = false) {
    const std::string path = quick ? "paper2026_profile_quick.csv" : "paper2026_baseline_primitives.csv";
    const std::string stagePath = quick ? "paper2026_profile_quick_stages.csv" : "paper2026_baseline_stage_times.csv";
    std::ofstream f(path), stages(stagePath);
    if (!f || !stages)throw std::runtime_error("cannot write primitive timing files");
    f << "N,variant,r,K0,rounds,init_ms,lambda_ms,pi_ms,theta_ms,"
        "theta_avg_stage_ms,gamma_ms,total_ms,theta_time_share_percent,"
        "theta_op_share_percent,elapsed_profiled_not_standard_benchmark\n";
    stages << "N,variant,r,stage_index,exponent,distance,median_stage_ms\n";
    const std::vector<int> Ns = quick ? std::vector<int>{40960} :
        std::vector<int>{ 655360,10485760,167772160 };
    const std::vector<double> rates = quick ? std::vector<double>{.125} :
        std::vector<double>{ .125,.425 };
    for (int N : Ns)for (double rate : rates)for (int pi : {1, 2}) {
        const int variant = pi == 1 ? 113 : 123;
        const uint64_t seed = cfg::SEED_VAR ^ (uint64_t)N;
        Variant v(N, rate, cfg::C, 1, 1, pi, 4, 1, seed);
        std::mt19937_64 rng(cfgSeed(N, rate));
        std::vector<uint64_t> input(v.inWords()), output(v.outWords()), reference(v.outWords());
        randomFill(input, (size_t)N, rng);
        v.process(input.data(), reference.data()); // warmup and reference
        std::vector<Variant::PrimitiveProfile> runs;
        for (int rep = 0; rep < 5; ++rep) {
            const auto profile = v.processBaselineProfile(input.data(), output.data());
            if (output != reference)throw std::runtime_error("instrumented baseline differs bitwise");
            runs.push_back(profile);
        }
        auto med = [&](double Variant::PrimitiveProfile::* member) {
            std::vector<double> x;
            for (const auto& r : runs)x.push_back(r.*member);
            return paperMedian(x);
            };
        const double im = med(&Variant::PrimitiveProfile::init);
        const double lm = med(&Variant::PrimitiveProfile::lambda);
        const double pm = med(&Variant::PrimitiveProfile::pi);
        const double th = med(&Variant::PrimitiveProfile::theta);
        const double gm = med(&Variant::PrimitiveProfile::gamma);
        const double total = med(&Variant::PrimitiveProfile::total);
        const int K0 = exchangeK0(N), L = K0 - 1;
        f << N << ',' << variant << ',' << std::setprecision(12) << rate << ',' << K0 << ",1,"
            << im << ',' << lm << ',' << pm << ',' << th << ',' << th / K0 << ',' << gm << ',' << total << ','
            << 100.0 * th / total << ',' << 100.0 * K0 / (K0 + 3) << ",1\n";
        f.flush();
        for (int s = 0; s < K0; ++s) {
            std::vector<double> x;
            for (const auto& rr : runs)x.push_back(rr.theta_stage_ms[(size_t)s]);
            stages << N << ',' << variant << ',' << rate << ',' << s << ',' << s % L << ','
                << (1ULL << (s % L)) << ',' << paperMedian(x) << '\n';
        }
        stages.flush();
        std::cout << "PROFILE N=" << N << " variant=" << variant << " rate=" << rate
            << " theta_ms=" << th << " total_ms=" << total << " theta_time_share="
            << 100.0 * th / total << "%\n" << std::flush;
    }
    std::cout << "SAVED " << path << " and " << stagePath << "\n";
}


// ============================================================================
// PAPER-2026 TARGET: one frame at a time, T=2, exactly K0-3 Theta stages.
// Distances: DOC_UNIQUE (from teacher-paper run), SKIP_SMALL, SKIP_SMALL_ZIGZAG.
// For each SAME distance schedule, independently compare round layouts:
//   LPTHETA: Lambda -> Pi -> Theta^k
//   LTHPITH: Lambda -> Theta^floor(k/2) -> Pi -> Theta^ceil(k/2)
// Baseline T=1 never modified. Gamma once at the end.
// No parallel implementation; D counts dependencies, not actual speedup.
// ============================================================================
enum class TargetMode { Base, DocUnique, SkipSmall, SkipSmallZigzag };
enum class TargetLayout { Baseline, PiBefore, Split };
static const char* targetModeName(TargetMode m) {
    switch (m) {
    case TargetMode::Base:return "BASE_T1";
    case TargetMode::DocUnique:return "DOC_UNIQUE";
    case TargetMode::SkipSmall:return "SKIP_SMALL";
    case TargetMode::SkipSmallZigzag:return "SKIP_SMALL_ZIGZAG";
    }
    throw std::runtime_error("bad target mode");
}
static const char* targetLayoutName(TargetLayout l) {
    switch (l) {
    case TargetLayout::Baseline:return "BASE_L_PI_THETA";
    case TargetLayout::PiBefore:return "L_PI_THETA";
    case TargetLayout::Split:return "L_THETA_PI_THETA";
    }
    throw std::runtime_error("bad target layout");
}
struct TargetSpec { TargetMode mode; TargetLayout layout; };
static std::vector<TargetSpec> targetSpecs() {
    return { {TargetMode::Base,TargetLayout::Baseline},
        {TargetMode::DocUnique,TargetLayout::PiBefore},
        {TargetMode::DocUnique,TargetLayout::Split},
        {TargetMode::SkipSmall,TargetLayout::PiBefore},
        {TargetMode::SkipSmall,TargetLayout::Split},
        {TargetMode::SkipSmallZigzag,TargetLayout::PiBefore},
        {TargetMode::SkipSmallZigzag,TargetLayout::Split} };
}
static std::vector<int> targetExponents(int L, const std::vector<int>& counts, TargetMode mode) {
    const int total = std::accumulate(counts.begin(), counts.end(), 0);
    if (mode == TargetMode::Base) {
        std::vector<int> ex; for (int s = 0; s < L + 1; ++s)ex.push_back(s % L);
        return ex;
    }
    if (mode == TargetMode::DocUnique)return paperSchedule(L, 2, counts, PaperMode::DocUnique);
    if (mode == TargetMode::SkipSmall)return iteratorSchedule(L, total, IteratorMode::SkipSmall);
    if (mode == TargetMode::SkipSmallZigzag)
        return iteratorSchedule(L, total, IteratorMode::SkipSmallZigzag);
    throw std::runtime_error("bad schedule mode");
}
static std::string targetName(const TargetSpec& s) {
    return std::string(targetModeName(s.mode)) + "_" + targetLayoutName(s.layout);
}
static std::string targetKey(int N, int variant, int rTag, const TargetSpec& s) {
    return std::to_string(N) + "|" + std::to_string(variant) + "|" +
        std::to_string(rTag) + "|" + targetName(s);
}
static std::vector<int> targetCounts(int L, const TargetSpec& s) {
    const int total = L + 1 - (s.mode == TargetMode::Base ? 0 : 3);
    return iteratorRoundCounts(total, s.mode == TargetMode::Base ? 1 : 2);
}
static std::unique_ptr<Variant> targetMake(int N, double rate, int pi, uint64_t seed,
    const TargetSpec& s, bool optimized = true) {
    const int L = ceilLog2(static_cast<size_t>(N / cfg::C));
    if (s.mode == TargetMode::Base)
        return std::unique_ptr<Variant>(new Variant(N, rate, cfg::C, 1, 1, pi, 4, 1, seed, optimized));
    auto v = std::unique_ptr<Variant>(new Variant(N, rate, cfg::C, 2, 1, pi, 4, 1, seed, optimized, 1));
    auto counts = targetCounts(L, s);
    v->setRoundButterflyCounts(counts, s.layout == TargetLayout::Split);
    v->setButterflyDistancePowers(targetExponents(L, counts, s.mode));
    return v;
}
static std::string targetHeader() {
    return "N,variant,r,mode,layout,T,K0,L,theta_total,round_counts,"
        "theta_pre_pi,theta_post_pi,distance_exponents,round_exponents,"
        "distinct_levels,smallest_exponent,largest_exponent,"
        "lambda_calls,pi_calls,gamma_calls,seq_ops,baseline_seq_ops,ops_saved,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,"
        "t_median_ms,t_q1_ms,t_q3_ms,baseline_ms,time_ratio,"
        "faster,within_3pct,stat_faster,stat_within3,"
        "sac_trials,bic_trials,buc_trials,time_reps";
}
static void targetVerify() {
    const auto specs = targetSpecs();
    for (int L : {10, 14, 18, 22}) {
        const int K0 = L + 1, S = K0 - 3;
        for (const auto& spec : specs) {
            const auto counts = targetCounts(L, spec);
            const auto ex = targetExponents(L, counts, spec.mode);
            const int expected = spec.mode == TargetMode::Base ? K0 : S;
            if (static_cast<int>(ex.size()) != expected)
                throw std::runtime_error("target stages do not match budget");
            if (spec.mode != TargetMode::Base) {
                if (counts.size() != 2 || counts[0] + counts[1] != S)
                    throw std::runtime_error("target round stage distribution wrong");
                if (static_cast<int>(std::set<int>(ex.begin(), ex.end()).size()) != S)
                    throw std::runtime_error("target distances not unique");
                if (ex.empty() || *std::min_element(ex.begin(), ex.end()) != L - S ||
                    *std::max_element(ex.begin(), ex.end()) != L - 1)
                    throw std::runtime_error("target omitted wrong short/long distance");
            }
            const int ops = (spec.mode == TargetMode::Base ? 2 : 4) + expected + 1;
            if (ops != K0 + 3 - (spec.mode == TargetMode::Base ? 0 : 1))
                throw std::runtime_error("target depth calculation wrong");
        }
    }
    // Fast and reference butterfly must agree with identical inputs,
    // including both primitive layouts. Original baseline remains unchanged.
    for (int N : {1280, 40960})for (int pi : {1, 2}) {
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        std::mt19937_64 rng(0x9D81D7B154F33DULL ^ static_cast<uint64_t>(N * pi));
        for (const auto& spec : specs) {
            auto fast = targetMake(N, .125, pi, seed, spec, true);
            auto slow = targetMake(N, .125, pi, seed, spec, false);
            std::vector<uint64_t> x(fast->inWords()), yf(fast->outWords()), ys(fast->outWords());
            randomFill(x, static_cast<size_t>(N), rng);
            fast->process(x.data(), yf.data()); slow->process(x.data(), ys.data());
            if (yf != ys)throw std::runtime_error("target fast/reference output mismatch");
            if (spec.mode == TargetMode::Base) {
                Variant original(N, .125, cfg::C, 1, 1, pi, 4, 1, seed);
                original.process(x.data(), ys.data());
                if (yf != ys)throw std::runtime_error("target baseline changed");
            }
        }
    }
    std::cout << "T2-ORDER SELF-TEST PASS: original, 3 distance orders, 2 layouts, fast/reference\n";
}
static void targetWritePlan(const std::string& dest, const std::vector<int>& ns) {
    std::ofstream f(dest);
    if (!f)throw std::runtime_error("cannot write target plan");
    f << "N,mode,layout,T,K0,L,theta_total,round_counts,theta_pre_pi,theta_post_pi,"
        "distance_exponents,round_exponents,distinct_levels,seq_ops,baseline_ops,ops_saved\n";
    for (int N : ns) {
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C)), K0 = L + 1;
        for (const auto& spec : targetSpecs()) {
            const auto counts = targetCounts(L, spec), ex = targetExponents(L, counts, spec.mode);
            std::vector<int> pre, post;
            for (int c : counts) {
                const int x = spec.layout == TargetLayout::Split ? c / 2 : 0;
                pre.push_back(x); post.push_back(c - x);
            }
            const int T = static_cast<int>(counts.size());
            const int D = 2 * T + static_cast<int>(ex.size()) + 1;
            f << N << ',' << targetModeName(spec.mode) << ',' << targetLayoutName(spec.layout) << ','
                << T << ',' << K0 << ',' << L << ',' << ex.size() << ',' << distanceList(counts) << ','
                << distanceList(pre) << ',' << distanceList(post) << ',' << distanceList(ex) << ','
                << '"' << paperByRound(ex, counts) << "\","
                << std::set<int>(ex.begin(), ex.end()).size() << ',' << D << ',' << K0 + 3 << ',' << (K0 + 3 - D) << '\n';
        }
    }
}
static std::string targetSummaryHeader() {
    return "N,mode,layout,completed,expected,stat_pass,faster_cases,within3pct_cases,"
        "stat_and_faster,stat_and_near,theta,seq_ops,mean_ratio,mean_time_ms,min_sac,max_sac";
}
static void targetSummarize(const std::string& src, const std::string& dest, int expected) {
    std::ifstream in(src); if (!in)throw std::runtime_error("cannot read target results");
    std::string line;
    if (!std::getline(in, line) || line != targetHeader())throw std::runtime_error("wrong target CSV header");
    auto header = optFields(line); std::map<std::string, size_t> ci;
    for (size_t i = 0; i < header.size(); ++i)ci[header[i]] = i;
    struct Agg {
        int n = 0, pass = 0, fast = 0, near = 0, both = 0, bothNear = 0, theta = 0, d = 0;
        double ms = 0, ratio = 0, minSac = 1000, maxSac = -1;
    };
    std::map<std::string, Agg> groups;
    while (std::getline(in, line)) {
        if (line.empty())continue;
        auto a = optFields(line); if (a.size() != header.size())throw std::runtime_error("bad target CSV row");
        const auto g = [&](const char* k)->const std::string& {return a.at(ci.at(k)); };
        const std::string key = g("N") + "," + g("mode") + "," + g("layout");
        Agg& v = groups[key]; ++v.n; v.pass += std::stoi(g("acceptable"));
        v.fast += std::stoi(g("faster")); v.near += std::stoi(g("within_3pct"));
        v.both += std::stoi(g("stat_faster")); v.bothNear += std::stoi(g("stat_within3"));
        v.theta = std::stoi(g("theta_total")); v.d = std::stoi(g("seq_ops"));
        v.ms += std::stod(g("t_median_ms")); v.ratio += std::stod(g("time_ratio"));
        double sac = std::stod(g("sac_percent")); v.minSac = std::min(v.minSac, sac);
        v.maxSac = std::max(v.maxSac, sac);
    }
    std::ofstream out(dest); if (!out)throw std::runtime_error("cannot write target summary");
    out << targetSummaryHeader() << '\n';
    for (const auto& kv : groups) {
        const auto& v = kv.second;
        out << kv.first << ',' << v.n << ',' << expected << ',' << v.pass << ',' << v.fast << ',' << v.near << ','
            << v.both << ',' << v.bothNear << ',' << v.theta << ',' << v.d << ','
            << v.ratio / v.n << ',' << v.ms / v.n << ',' << v.minSac << ',' << v.maxSac << '\n';
    }
}
static void targetRun(unsigned long long& checksum, int variant) {
    // 0=MAX/default, 1=QUICK, 2=medium, 3=all three conference frame sizes,
    // 4=plan for maximum frame without timing/statistics.
    targetVerify();
    const bool quick = (variant == 1), planOnly = (variant == 4);
    const std::vector<int> ns = (quick ? std::vector<int>{40960} :
        variant == 2 ? std::vector<int>{10485760} :
        variant == 3 ? std::vector<int>{655360, 10485760, 167772160} :
        std::vector<int>{ 167772160 });
    const std::string prefix = quick ? "paper2026_t2_order_quick" :
        variant == 2 ? "paper2026_t2_order_medium" :
        variant == 3 ? "paper2026_t2_order_all" : "paper2026_t2_order_max";
    const std::string result = prefix + "_results.csv", summary = prefix + "_summary.csv", plan = prefix + "_plan.csv";
    targetWritePlan(plan, ns);
    if (planOnly) { std::cout << "SAVED " << plan << " (no tests)\n"; return; }
    const auto specs = targetSpecs();
    const Samples samples = { quick ? 25 : 500,0,quick ? 20 : 400,quick ? 20 : 400 };
    const int reps = quick ? 3 : 7;
    const std::vector<double> rates = quick ? std::vector<double>{.125} : std::vector<double>{ .125,.425 };
    const std::string header = targetHeader();
    const auto fields = optFields(header);
    std::map<std::string, size_t> cols;
    for (size_t i = 0; i < fields.size(); ++i)cols[fields[i]] = i;
    std::set<std::string> done;
    std::map<std::string, double> baselineTimes;
    {
        std::ifstream f(result);
        if (f) {
            std::string line;
            if (!std::getline(f, line) || line != header)
                throw std::runtime_error("Target CSV version differs: rename/move old " + result);
            while (std::getline(f, line)) {
                if (line.empty())continue;
                const auto a = optFields(line);
                if (a.size() != fields.size())throw std::runtime_error("incomplete target row (backup CSV first)");
                const auto get = [&](const char* k)->const std::string& {return a.at(cols.at(k)); };
                TargetSpec spec{ TargetMode::Base,TargetLayout::Baseline };
                const std::string md = get("mode"), layout = get("layout");
                if (md == "DOC_UNIQUE")spec.mode = TargetMode::DocUnique;
                else if (md == "SKIP_SMALL")spec.mode = TargetMode::SkipSmall;
                else if (md == "SKIP_SMALL_ZIGZAG")spec.mode = TargetMode::SkipSmallZigzag;
                else if (md != "BASE_T1")throw std::runtime_error("unknown resume schedule name");
                if (layout == "L_PI_THETA")spec.layout = TargetLayout::PiBefore;
                else if (layout == "L_THETA_PI_THETA")spec.layout = TargetLayout::Split;
                else if (layout != "BASE_L_PI_THETA")throw std::runtime_error("unknown resume layout");
                const int N = std::stoi(get("N")), v = std::stoi(get("variant"));
                const int rTag = static_cast<int>(std::llround(std::stod(get("r")) * 1000));
                const auto key = targetKey(N, v, rTag, spec);
                if (!done.insert(key).second)throw std::runtime_error("duplicate resumed target row");
                if (spec.mode == TargetMode::Base)baselineTimes[key] = std::stod(get("t_median_ms"));
            }
        }
    }
    std::ofstream out(result, std::ios::app);
    if (!out)throw std::runtime_error("cannot append target CSV");
    if (out.tellp() == std::streampos(0))out << header << '\n';
    out.flush();
    std::cout << "\n=== MAX-FRAME T=2 DISTANCE/PRIMITIVE ORDER EXPERIMENT ===\n"
        << "Schedules: DOC_UNIQUE, SKIP_SMALL, SKIP_SMALL_ZIGZAG\n"
        << "Layouts: Lambda-Pi-Theta or Lambda-Theta(floor(k/2))-Pi-Theta(ceil(k/2))\n"
        << "Full trials " << samples.sac << '/' << samples.bic << '/' << samples.buc
        << ", time reps " << reps << ". Original baseline separate.\n" << std::flush;
    for (int N : ns)for (double rate : rates)for (int pi : {1, 2}) {
        if (quick && pi == 2)continue;
        const int variantId = (pi == 1 ? 113 : 123), rTag = static_cast<int>(std::llround(rate * 1000));
        const uint64_t seed = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
        const uint64_t dataSeed = cfgSeed(N, rate);
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C)), K0 = L + 1;
        const TargetSpec base{ TargetMode::Base,TargetLayout::Baseline };
        const std::string baselineKey = targetKey(N, variantId, rTag, base);
        for (const auto& spec : specs) {
            const auto key = targetKey(N, variantId, rTag, spec);
            if (done.count(key)) {
                std::cout << "SKIP N=" << N << " var=" << variantId << " r=" << rate << ' '
                    << targetName(spec) << "\n" << std::flush; continue;
            }
            const int T = spec.mode == TargetMode::Base ? 1 : 2;
            const auto counts = targetCounts(L, spec), ex = targetExponents(L, counts, spec.mode);
            std::vector<int> pre, post;
            for (int k : counts) {
                const int a = spec.layout == TargetLayout::Split ? k / 2 : 0;
                pre.push_back(a); post.push_back(k - a);
            }
            const int D = 2 * T + static_cast<int>(ex.size()) + 1;
            std::unique_ptr<Variant> v = targetMake(N, rate, pi, seed, spec, true);
            std::cout << "START N=" << N << " r=" << rate << " variant=" << variantId
                << " T=" << T << " " << targetName(spec)
                << " rounds=" << distanceList(counts)
                << " pre=" << distanceList(pre) << " post=" << distanceList(post)
                << " exponents=" << distanceList(ex) << " D=" << D << "\n" << std::flush;
            std::vector<Hasher*> hashers{ v.get() };
            const Timing tm = measureTimingLong(hashers, dataSeed, checksum, reps).at(0);
            const double ms = 1000 * tm.tMed;
            if (spec.mode == TargetMode::Base)baselineTimes[baselineKey] = ms;
            const auto baseIter = baselineTimes.find(baselineKey);
            if (baseIter == baselineTimes.end())throw std::runtime_error("need baseline row for this case");
            const double baseMs = baseIter->second, ratio = ms / baseMs;
            const auto begin = std::chrono::steady_clock::now();
            const Quality q = measureQuality(*v, dataSeed, nullptr, samples);
            const auto end = std::chrono::steady_clock::now();
            const bool pass = acceptable(q), faster = ratio <= 1, near = ratio <= 1.03;
            const std::set<int> distinct(ex.begin(), ex.end());
            std::ostringstream row;
            row << N << ',' << variantId << ',' << std::setprecision(12) << rate << ','
                << targetModeName(spec.mode) << ',' << targetLayoutName(spec.layout) << ','
                << T << ',' << K0 << ',' << L << ',' << ex.size() << ',' << distanceList(counts) << ','
                << distanceList(pre) << ',' << distanceList(post) << ',' << distanceList(ex) << ','
                << '"' << paperByRound(ex, counts) << "\","
                << distinct.size() << ',' << *std::min_element(ex.begin(), ex.end()) << ','
                << *std::max_element(ex.begin(), ex.end()) << ','
                << T << ',' << T << ",1," << D << ',' << K0 + 3 << ',' << (K0 + 3 - D) << ','
                << q.sac << ',' << q.sacStd << ',' << q.bicMean << ',' << q.bicMax << ',' << q.buc << ','
                << clsSAC(q.sac) << ',' << clsBIC(q.bicMean) << ',' << clsBUC(q.buc) << ','
                << (pass ? 1 : 0) << ',' << ms << ',' << tm.tQ1 * 1000 << ',' << tm.tQ3 * 1000 << ','
                << baseMs << ',' << ratio << ',' << (faster ? 1 : 0) << ',' << (near ? 1 : 0) << ','
                << (pass && faster ? 1 : 0) << ',' << (pass && near ? 1 : 0) << ','
                << samples.sac << ',' << samples.bic << ',' << samples.buc << ',' << reps;
            if (optFields(row.str()).size() != fields.size())
                throw std::runtime_error("target CSV fields mismatch");
            out << row.str() << '\n'; out.flush();
            if (!out)throw std::runtime_error("target CSV flush failed");
            done.insert(key);
            targetSummarize(result, summary, quick ? 1 : 4);
            const double statSeconds = std::chrono::duration<double>(end - begin).count();
            std::cout << "DONE N=" << N << " variant=" << variantId << " r=" << rate
                << ' ' << targetName(spec) << " SAC=" << std::setprecision(5) << q.sac
                << " BIC=" << q.bicMean << " BUC=" << q.buc
                << " PASS=" << (pass ? "YES" : "NO") << " time_ms=" << ms
                << " ratio=" << ratio << " saved=" << (K0 + 3 - D)
                << " stat_seconds=" << statSeconds << "\n" << std::flush;
        }
    }
    out.close(); targetSummarize(result, summary, quick ? 1 : 4);
    std::cout << "SAVED " << result << ", " << summary << ", " << plan << "\n";
}
// ============================================================================


// ============================================================================
// PAPER 2026: independent confirmation of the selected T=2 configuration.
// This does not search for new best configurations: it tests the SAME chosen
// SKIP_SMALL + L_THETA_PI_THETA against the unchanged original T=1.
//   --confirm-sizes  (default) N=655360 and N=10485760, original seeds;
//   --confirm-seeds            N=167772160, 3 NEW independent seed IDs;
//   --confirm-all              both experiments;
//   --confirm-quick            smoke at N=40960, few trials;
//   --confirm-plan             CSV of all three frame schedules, no tests.
// Full metrics and thresholds exactly match the previous target experiment.
// No claims of cryptographic security or multicore acceleration.
// ============================================================================
struct ConfirmCase {
    int N, seedId;
};
static uint64_t confirmMix64(uint64_t x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}
static uint64_t confirmInitSeed(int N, int seedId) {
    const uint64_t baseline = cfg::SEED_VAR ^ static_cast<uint64_t>(N);
    if (seedId == 0)return baseline;
    return confirmMix64(baseline ^ (0xD2B74407B1CE6E93ULL * static_cast<uint64_t>(seedId)));
}
static uint64_t confirmDataSeed(int N, double rate, int seedId) {
    const uint64_t baseline = cfgSeed(N, rate);
    if (seedId == 0)return baseline;
    return confirmMix64(baseline ^ (0xCA5A826395121157ULL * static_cast<uint64_t>(seedId)));
}
static const TargetSpec CONFIRM_BASE{ TargetMode::Base,TargetLayout::Baseline };
static const TargetSpec CONFIRM_CHOSEN{ TargetMode::SkipSmall,TargetLayout::Split };
static std::string confirmHeader() {
    return "N,seed_id,init_seed,data_seed,variant,r,mode,layout,T,L,K0,"
        "theta_total,round_counts,theta_pre_pi,theta_post_pi,"
        "distance_exponents,seq_ops,baseline_seq_ops,ops_saved,"
        "sac_percent,sac_std_percent,bic_mean_abs_rho,bic_max_abs_rho,"
        "buc_chi2_per_df,sac_class,bic_class,buc_class,acceptable,strict_pass,"
        "t_median_ms,t_q1_ms,t_q3_ms,baseline_ms,time_ratio,faster,within_3pct,"
        "stat_and_faster,sac_trials,bic_trials,buc_trials,time_reps";
}
static std::string confirmKey(int N, int seedId, int variant, int rTag, const TargetSpec& s) {
    return std::to_string(N) + "|" + std::to_string(seedId) + "|" + std::to_string(variant) + "|"
        + std::to_string(rTag) + "|" + targetName(s);
}
static void confirmPlan(const std::string& path, const std::vector<int>& ns) {
    std::ofstream out(path); if (!out)throw std::runtime_error("cannot write confirmation plan: " + path);
    out << "N,mode,T,L,K0,theta_total,round_counts,pre_pi,post_pi,"
        "exponents,round_exponents,seq_ops,baseline_seq_ops,ops_saved\n";
    for (int N : ns) {
        const int L = ceilLog2(static_cast<size_t>(N / cfg::C)), K0 = L + 1;
        for (const auto& s : { CONFIRM_BASE,CONFIRM_CHOSEN }) {
            const auto counts = targetCounts(L, s), ex = targetExponents(L, counts, s.mode);
            std::vector<int> before, after;
            for (int cnt : counts) {
                const int a = s.layout == TargetLayout::Split ? cnt / 2 : 0;
                before.push_back(a); after.push_back(cnt - a);
            }
            const int D = 2 * static_cast<int>(counts.size()) + static_cast<int>(ex.size()) + 1;
            out << N << ',' << targetName(s) << ',' << counts.size() << ',' << L << ',' << K0 << ','
                << ex.size() << ',' << distanceList(counts) << ',' << distanceList(before) << ','
                << distanceList(after) << ',' << distanceList(ex) << ','
                << '"' << paperByRound(ex, counts) << "\","
                << D << ',' << K0 + 3 << ',' << (K0 + 3 - D) << '\n';
        }
    }
    out.flush(); if (!out)throw std::runtime_error("cannot flush confirmation plan");
}
static void confirmSummary(const std::string& input, const std::string& output,
    const std::map<int, int>& expected) {
    std::ifstream in(input); if (!in)throw std::runtime_error("cannot read confirmation CSV");
    std::string line;
    if (!std::getline(in, line) || line != confirmHeader())
        throw std::runtime_error("confirmation CSV header mismatch");
    const auto header = optFields(line);
    std::map<std::string, size_t> cols;
    for (size_t i = 0; i < header.size(); ++i)cols[header[i]] = i;
    struct Agg {
        int count = 0, passed = 0, strict = 0, faster = 0, both = 0, ops = 0, theta = 0;
        double timeSum = 0, ratioSum = 0, sacMin = 1e9, sacMax = -1;
    };
    std::map<std::pair<int, std::string>, Agg> agg;
    while (std::getline(in, line)) {
        if (line.empty())continue;
        const auto f = optFields(line);
        if (f.size() != header.size())throw std::runtime_error("invalid confirmation row");
        const auto val = [&](const char* key)->const std::string& {return f.at(cols.at(key)); };
        const int N = std::stoi(val("N"));
        const std::string mode = val("mode") + "_" + val("layout");
        Agg& x = agg[std::make_pair(N, mode)];
        ++x.count; x.passed += std::stoi(val("acceptable")); x.strict += std::stoi(val("strict_pass"));
        x.faster += std::stoi(val("faster")); x.both += std::stoi(val("stat_and_faster"));
        x.timeSum += std::stod(val("t_median_ms")); x.ratioSum += std::stod(val("time_ratio"));
        x.ops = std::stoi(val("seq_ops")); x.theta = std::stoi(val("theta_total"));
        x.sacMin = std::min(x.sacMin, std::stod(val("sac_percent")));
        x.sacMax = std::max(x.sacMax, std::stod(val("sac_percent")));
    }
    std::ofstream out(output); if (!out)throw std::runtime_error("cannot open confirmation summary");
    out << "N,method,completed,expected,acceptable,strict_pass,faster,"
        "acceptable_and_faster,theta_total,seq_ops,mean_time_ms,mean_time_ratio,"
        "min_sac_percent,max_sac_percent\n";
    for (const auto& pair : agg) {
        const auto& k = pair.first; const Agg& x = pair.second;
        out << k.first << ',' << k.second << ',' << x.count << ',' << expected.at(k.first) << ','
            << x.passed << ',' << x.strict << ',' << x.faster << ',' << x.both << ','
            << x.theta << ',' << x.ops << ',' << std::setprecision(12) << x.timeSum / x.count << ','
            << x.ratioSum / x.count << ',' << x.sacMin << ',' << x.sacMax << '\n';
    }
    out.flush(); if (!out)throw std::runtime_error("cannot flush confirmation summary");
}
static void confirmRun(unsigned long long& checksum, int mode) {
    // 0 sizes, 1 seeds, 2 all, 3 quick, 4 plans only.
    targetVerify();
    const bool quick = (mode == 3), onlyPlan = (mode == 4);
    const std::string prefix = quick ? "paper2026_confirm_quick" :
        mode == 1 ? "paper2026_confirm_seeds" : mode == 2 ? "paper2026_confirm_all" :
        onlyPlan ? "paper2026_confirm_plan" : "paper2026_confirm_sizes";
    const std::string results = prefix + "_results.csv", summary = prefix + "_summary.csv",
        plan = prefix + "_plan.csv";
    std::vector<ConfirmCase> cases;
    if (quick)cases.push_back({ 40960,0 });
    else if (onlyPlan) {
        cases.push_back({ 655360,0 }); cases.push_back({ 10485760,0 });
        cases.push_back({ 167772160,1 });
    }
    else {
        if (mode == 0 || mode == 2) { cases.push_back({ 655360,0 }); cases.push_back({ 10485760,0 }); }
        if (mode == 1 || mode == 2)for (int seedId = 1; seedId <= 3; ++seedId)
            cases.push_back({ 167772160,seedId });
    }
    std::vector<int> planNs;
    std::map<int, int> expected;
    for (const auto& c : cases) {
        if (!expected.count(c.N))planNs.push_back(c.N);
        expected[c.N] += quick ? 1 : 4;
    }
    confirmPlan(plan, planNs);
    if (onlyPlan) { std::cout << "SAVED " << plan << " (no timing/statistics)\n"; return; }
    const Samples sample{ quick ? 25 : 500,0,quick ? 20 : 400,quick ? 20 : 400 };
    const int reps = quick ? 3 : 7;
    const auto header = confirmHeader();
    const auto headerCols = optFields(header);
    std::map<std::string, size_t> cols;
    for (size_t i = 0; i < headerCols.size(); ++i)cols[headerCols[i]] = i;
    std::set<std::string> completed;
    std::map<std::string, double> baselineTimes;
    {
        std::ifstream in(results);
        if (in) {
            std::string line;
            if (!std::getline(in, line) || line != header)
                throw std::runtime_error("old CSV schema differs; rename/move " + results);
            while (std::getline(in, line)) {
                if (line.empty())continue;
                auto a = optFields(line);
                if (a.size() != headerCols.size())throw std::runtime_error("truncated previous CSV row");
                auto val = [&](const char* field)->const std::string& {return a.at(cols.at(field)); };
                const std::string s = val("mode") + "_" + val("layout");
                TargetSpec spec = s == targetName(CONFIRM_BASE) ? CONFIRM_BASE : CONFIRM_CHOSEN;
                if (s != targetName(CONFIRM_BASE) && s != targetName(CONFIRM_CHOSEN))
                    throw std::runtime_error("unrecognized method in CSV");
                const std::string key = confirmKey(std::stoi(val("N")), std::stoi(val("seed_id")),
                    std::stoi(val("variant")),
                    static_cast<int>(std::llround(std::stod(val("r")) * 1000)), spec);
                if (!completed.insert(key).second)throw std::runtime_error("duplicate CSV record");
                if (spec.mode == TargetMode::Base)baselineTimes[key] = std::stod(val("t_median_ms"));
            }
        }
    }
    std::ofstream out(results, std::ios::app);
    if (!out)throw std::runtime_error("cannot create confirmation result CSV");
    if (out.tellp() == std::streampos(0))out << header << '\n';
    out.flush();
    std::cout << "\n=== CONFIRM CHOSEN T2 SKIP_SMALL / SPLIT vs ORIGINAL T1 ===\n"
        << "Mode=" << prefix << "; samples SAC/BIC/BUC=" << sample.sac << '/'
        << sample.bic << '/' << sample.buc << " timing reps=" << reps << "\n"
        << "Reminder: statistical screening only, not proof of QKD secrecy.\n" << std::flush;
    for (const auto& c : cases) {
        const int N = c.N, L = ceilLog2(static_cast<size_t>(N / cfg::C)), K0 = L + 1;
        const std::vector<double> rates = quick ? std::vector<double>{.125} :
            std::vector<double>{ .125,.425 };
        for (double r : rates)for (int pi : {1, 2}) {
            if (quick && pi == 2)continue;
            const int variant = (pi == 1 ? 113 : 123);
            const int rTag = static_cast<int>(std::llround(r * 1000));
            const uint64_t initSeed = confirmInitSeed(N, c.seedId);
            const uint64_t dataSeed = confirmDataSeed(N, r, c.seedId);
            const std::string baselineKey = confirmKey(N, c.seedId, variant, rTag, CONFIRM_BASE);
            for (const auto& spec : { CONFIRM_BASE,CONFIRM_CHOSEN }) {
                const std::string key = confirmKey(N, c.seedId, variant, rTag, spec);
                if (completed.count(key)) {
                    std::cout << "SKIP N=" << N << " seed=" << c.seedId << " variant=" << variant
                        << " r=" << r << ' ' << targetName(spec) << '\n' << std::flush;
                    continue;
                }
                const auto counts = targetCounts(L, spec);
                const auto exp = targetExponents(L, counts, spec.mode);
                const int T = static_cast<int>(counts.size());
                const int D = 2 * T + static_cast<int>(exp.size()) + 1;
                std::vector<int> pre, post;
                for (int cnt : counts) {
                    const int a = spec.layout == TargetLayout::Split ? cnt / 2 : 0;
                    pre.push_back(a); post.push_back(cnt - a);
                }
                std::cout << "START N=" << N << " seed=" << c.seedId
                    << " variant=" << variant << " r=" << r << " " << targetName(spec)
                    << " counts=" << distanceList(counts) << " D=" << D << '\n' << std::flush;
                auto hasher = targetMake(N, r, pi, initSeed, spec, true);
                std::vector<Hasher*> hs{ hasher.get() };
                const Timing timing = measureTimingLong(hs, dataSeed, checksum, reps).at(0);
                const double ms = timing.tMed * 1000;
                if (spec.mode == TargetMode::Base)baselineTimes[baselineKey] = ms;
                auto baseline = baselineTimes.find(baselineKey);
                if (baseline == baselineTimes.end())throw std::runtime_error("missing baseline time");
                const double baselineMs = baseline->second, ratio = ms / baselineMs;
                const Quality q = measureQuality(*hasher, dataSeed, nullptr, sample);
                const int a = clsSAC(q.sac), b = clsBIC(q.bicMean), d = clsBUC(q.buc);
                const bool pass = acceptable(q), strict = (a == 0 && b == 0 && d == 0);
                const bool faster = ratio <= 1;
                std::ostringstream line;
                line << std::setprecision(12) << N << ',' << c.seedId << ',' << initSeed << ',' << dataSeed
                    << ',' << variant << ',' << r << ',' << targetModeName(spec.mode) << ','
                    << targetLayoutName(spec.layout) << ',' << T << ',' << L << ',' << K0 << ','
                    << exp.size() << ',' << distanceList(counts) << ',' << distanceList(pre) << ','
                    << distanceList(post) << ',' << distanceList(exp) << ',' << D << ',' << K0 + 3 << ','
                    << (K0 + 3 - D) << ',' << q.sac << ',' << q.sacStd << ',' << q.bicMean << ','
                    << q.bicMax << ',' << q.buc << ',' << a << ',' << b << ',' << d << ','
                    << (pass ? 1 : 0) << ',' << (strict ? 1 : 0) << ',' << ms << ','
                    << timing.tQ1 * 1000 << ',' << timing.tQ3 * 1000 << ',' << baselineMs << ','
                    << ratio << ',' << (faster ? 1 : 0) << ',' << (ratio <= 1.03 ? 1 : 0) << ','
                    << (pass && faster ? 1 : 0) << ',' << sample.sac << ',' << sample.bic << ','
                    << sample.buc << ',' << reps;
                if (optFields(line.str()).size() != headerCols.size())
                    throw std::runtime_error("confirmation CSV column mismatch");
                out << line.str() << '\n'; out.flush();
                if (!out)throw std::runtime_error("confirmation CSV flush failed");
                completed.insert(key);
                confirmSummary(results, summary, expected);
                std::cout << "DONE N=" << N << " seed=" << c.seedId << " variant=" << variant
                    << " r=" << r << ' ' << targetName(spec) << " SAC=" << q.sac
                    << " BIC=" << q.bicMean << " BUC=" << q.buc
                    << " pass=" << (pass ? "YES" : "NO")
                    << " strict=" << (strict ? "YES" : "NO")
                    << " ms=" << ms << " vs baseline=" << baselineMs
                    << " seq_ops=" << D << '\n' << std::flush;
            }
        }
    }
    out.close(); confirmSummary(results, summary, expected);
    std::cout << "SAVED " << results << ", " << summary << ", " << plan << '\n';
}
// ============================================================================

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
        // Next-stage confirmation: default checks 655,360 and 10,485,760 bits.
        if (argc == 1 || (argc > 1 && std::string(argv[1]) == "--confirm-sizes")) {
            confirmRun(checksum, 0); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--confirm-seeds") {
            confirmRun(checksum, 1); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--confirm-all") {
            confirmRun(checksum, 2); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--confirm-quick") {
            confirmRun(checksum, 3); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--confirm-plan") {
            confirmRun(checksum, 4); return 0;
        }
        // Previous max-frame 7-config comparison remains available.
        if (argc > 1 && std::string(argv[1]) == "--t2-order-max") {
            targetRun(checksum, 0); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--t2-order-quick") {
            targetRun(checksum, 1); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--t2-order-medium") {
            targetRun(checksum, 2); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--t2-order-all") {
            targetRun(checksum, 3); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--t2-order-plan") {
            targetRun(checksum, 4); return 0;
        }
        // Prior teacher-paper experiment is still available with --paper.

        if (argc > 1 && std::string(argv[1]) == "--paper-plan") {
            paperVerify();
            paperWritePlan("paper2026_plan.csv", { 655360,10485760,167772160 }, false);
            std::cout << "SAVED paper2026_plan.csv (plans only; no statistics run)\n";
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--paper-profile") {
            paperBaselinePrimitiveProfile(false); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--paper-profile-quick") {
            paperBaselinePrimitiveProfile(true); return 0;
        }
        if (argc == 1 || std::string(argv[1]) == "--paper") {
            paperRun(checksum, 0); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--paper-quick") {
            paperRun(checksum, 1); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--paper-max") {
            paperRun(checksum, 2); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--paper-control") {
            paperRun(checksum, 3); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--iterator") {
            runIteratorStudy(checksum, 0); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--iterator-quick") {
            runIteratorStudy(checksum, 1); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--iterator-max") {
            runIteratorStudy(checksum, 2); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--iterator-t2") {
            runIteratorStudy(checksum, 3); return 0;
        }
        // Previous experiment remains accessible with --distance.
        if (argc > 1 && std::string(argv[1]) == "--distance") {
            runDistanceStudy(checksum, false, false); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--distance-quick") {
            runDistanceStudy(checksum, true, false); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--distance-max") {
            runDistanceStudy(checksum, false, true); return 0;
        }
        // Previous round-exchange experiment retained with --exchange.
        if (argc > 1 && std::string(argv[1]) == "--exchange") {
            runRoundExchange(checksum, false); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--exchange-quick") {
            runRoundExchange(checksum, true); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--exchange-max") {
            runRoundExchange(checksum, false, true); return 0;
        }
        // New optimization experiment. Default: boundary candidates on big frames.
        // --opt-full: legacy exhaustive K=1..max K (time-consuming).
        // --opt-boundary: largest feasible K for each T, for a shorter first check.
        if (argc > 1 && std::string(argv[1]) == "--opt-full") {
            runBigOptimization(checksum, true, false); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--opt-boundary") {
            runBigOptimization(checksum, false, false); return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--opt-quick") {
            runBigOptimization(checksum, false, true); return 0;
        }
        // Legacy previous-study modes retained:
        // Default in THIS FILE: run FULL large-frame quality tests.
        // Old small-frame experiment remains available via --formula.
        if (argc > 1 && std::string(argv[1]) == "--formula") {
            runFormulaStudy(checksum, false);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--formula-quick") {
            runFormulaStudy(checksum, true);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--formula-large-stats") {
            runFormulaLargeStatistics(checksum);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--formula-large") {
            runFormulaLarge(checksum);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--depth") {
            runDepthSweep(checksum, false);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--depth-quick") {
            runDepthSweep(checksum, true);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--depth-large") {
            const int offset = argc > 2 ? std::stoi(argv[2]) : 0;
            runDepthLarge(checksum, offset);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--layout") {
            runLayoutStudy(checksum, false);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--layout-quick") {
            runLayoutStudy(checksum, true);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--layout-large") {
            runLayoutLarge(checksum);
            return 0;
        }
        // Existing T2 covered experiment remains callable explicitly.
        // Existing studies remain available with their explicit flags.
        if (argc > 1 && std::string(argv[1]) == "--t2-covered") {
            runT2Reduced(checksum, false);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--t2-covered-quick") {
            runT2Reduced(checksum, true);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--t2-covered-large") {
            runT2Large(checksum);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--architecture") {
            runArchitectureStudy(checksum, false);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--architecture-quick") {
            runArchitectureStudy(checksum, true);
            return 0;
        }
        if (argc > 1 && std::string(argv[1]) == "--round-study") {
            runRoundStudy(checksum);
            return 0;
        }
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