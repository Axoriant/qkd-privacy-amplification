// toeplitz_with_bic_buc.cpp
#include <iostream>
#include <vector>
#include <random>
#include <cstdint>
#include <iomanip>
#include <string>
#include <chrono>
#include <cmath>
#include <fstream>

#ifdef _MSC_VER
#include <intrin.h>
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "Psapi.lib")
#endif

using namespace std;

inline int popcount_u64(uint64_t x) {
#ifdef _MSC_VER
    return (int)__popcnt64(x);
#else
    return __builtin_popcountll(x);
#endif
}

double getPeakMemoryUsageMB() {
#ifdef _MSC_VER
    PROCESS_MEMORY_COUNTERS_EX pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(),
        (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        return pmc.PeakWorkingSetSize / (1024.0 * 1024.0);
    }
#endif
    return 0.0;
}
double getMemoryUsageMB() {
#ifdef _MSC_VER
    PROCESS_MEMORY_COUNTERS_EX pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(),
        (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / (1024.0 * 1024.0);
    }
#endif
    return 0.0;
}

static inline uint64_t get_bit64(const vector<uint64_t>& v, int bit) {
    return (v[bit / 64] >> (bit % 64)) & 1ULL;
}

static inline void mask_tail64(vector<uint64_t>& v, int nbits) {
    int words = (nbits + 63) / 64;
    int extra = words * 64 - nbits;
    if (extra > 0) {
        uint64_t mask = (~uint64_t(0)) >> extra;
        v.back() &= mask;
    }
}

static inline long long popcount_vec64(const vector<uint64_t>& a) {
    long long res = 0;
    for (size_t i = 0; i < a.size(); ++i) res += popcount_u64(a[i]);
    return res;
}

static inline long long popcount_and64(const vector<uint64_t>& a, const vector<uint64_t>& b) {
    long long res = 0;
    for (size_t i = 0; i < a.size(); ++i) res += popcount_u64(a[i] & b[i]);
    return res;
}

static inline vector<uint64_t> xor_vec64(const vector<uint64_t>& a, const vector<uint64_t>& b) {
    vector<uint64_t> out(a.size(), 0ULL);
    for (size_t i = 0; i < a.size(); ++i) out[i] = a[i] ^ b[i];
    return out;
}

static vector<uint64_t> shr_bits64(const vector<uint64_t>& a, int nbits, int s) {
    int words = (nbits + 63) / 64;
    vector<uint64_t> out(words, 0ULL);
    if (s <= 0) return a;
    if (s >= nbits) return out;

    int wordShift = s / 64;
    int bitShift = s % 64;

    for (int w = 0; w < words; ++w) {
        int src = w + wordShift;
        if (src >= words) break;

        uint64_t lo = a[src];
        uint64_t hi = (src + 1 < words) ? a[src + 1] : 0ULL;

        if (bitShift == 0) out[w] = lo;
        else out[w] = (lo >> bitShift) | (hi << (64 - bitShift));
    }

    mask_tail64(out, nbits);

    for (int i = nbits - s; i < nbits; ++i) {
        out[i / 64] &= ~(1ULL << (i % 64));
    }
    return out;
}

static inline uint8_t get_byte_from_bits64(const vector<uint64_t>& v, int byteIndex) {
    int bit0 = byteIndex * 8;
    uint8_t b = 0;
    for (int k = 0; k < 8; ++k) {
        b |= uint8_t(get_bit64(v, bit0 + k) << k);
    }
    return b;
}


struct ToeplitzHash {
    int m, n;              
    int words;             
    vector<vector<uint64_t>> rows;

    ToeplitzHash(int m_, int n_, mt19937_64& rng) : m(m_), n(n_) {
        words = (n + 63) / 64;
        rows.assign(m, vector<uint64_t>(words, 0));

        int diagLen = m + n - 1;
        vector<uint8_t> t(diagLen);
        for (int i = 0; i < diagLen; ++i)
            t[i] = rng() & 1u;

        // A[i][j] = t[i - j + n - 1]
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                int idx = i - j + n - 1;
                uint8_t bit = t[idx];
                if (bit) {
                    int w = j / 64;
                    int b = j % 64;
                    rows[i][w] |= (uint64_t(1) << b);
                }
            }
        }
    }

    vector<uint8_t> hash(const vector<uint64_t>& inWords) const {
        vector<uint8_t> out(m);
        for (int i = 0; i < m; ++i) {
            uint64_t parity = 0ULL;
            for (int w = 0; w < words; ++w) {
                parity ^= (uint64_t)(popcount_u64(rows[i][w] & inWords[w]) & 1);
            }
            out[i] = (uint8_t)(parity & 1ULL);
        }
        return out;
    }
};

vector<uint64_t> randomBitVector(int n, int words, mt19937_64& rng) {
    vector<uint64_t> v(words);
    for (int w = 0; w < words; ++w)
        v[w] = rng();
    int extraBits = words * 64 - n;
    if (extraBits > 0) {
        uint64_t mask = (~uint64_t(0)) >> extraBits;
        v.back() &= mask;
    }
    return v;
}

int hammingDistance(const vector<uint8_t>& a, const vector<uint8_t>& b) {
    int n = (int)a.size();
    int d = 0;
    for (int i = 0; i < n; ++i)
        if (a[i] != b[i]) ++d;
    return d;
}

struct Histogram {
    int bins;
    double minVal, maxVal;
    vector<long long> counts;
    long long total = 0;

    Histogram(int bins_, double minVal_, double maxVal_)
        : bins(bins_), minVal(minVal_), maxVal(maxVal_), counts(bins_, 0) {
    }

    void add(double x) {
        if (x < minVal || x > maxVal) return;
        double pos = (x - minVal) / (maxVal - minVal);
        int idx = (int)(pos * bins);
        if (idx == bins) idx = bins - 1;
        counts[idx]++;
        total++;
    }

    void print(const string& title) const {
        cout << "\n" << title << "\n";
        cout << "bin_center\tprobability\tcount\n";
        for (int i = 0; i < bins; ++i) {
            double left = minVal + (maxVal - minVal) * i / bins;
            double right = minVal + (maxVal - minVal) * (i + 1) / bins;
            double center = 0.5 * (left + right);
            double p = (total > 0) ? (double)counts[i] / total : 0.0;

            cout << fixed << setprecision(4)
                << center << "\t" << p << "\t" << counts[i] << "\n";
        }
        cout << "Total samples: " << total << "\n";
    }
};

void export_histogram_csv(const Histogram& hist, const std::string& filename) {
    std::ofstream fout(filename);
    if (!fout) {
        std::cerr << "Cannot open file " << filename << " for writing\n";
        return;
    }

    fout << "bin_center,probability,count\n";

    double range = hist.maxVal - hist.minVal;
    for (int i = 0; i < hist.bins; ++i) {
        double left = hist.minVal + range * i / hist.bins;
        double right = hist.minVal + range * (i + 1) / hist.bins;
        double center = 0.5 * (left + right);
        double p = (hist.total > 0)
            ? double(hist.counts[i]) / double(hist.total)
            : 0.0;

        fout << center << "," << p << "," << hist.counts[i] << "\n";
    }
}

struct ToeplitzPA {
    int N_IN, N_OUT;
    int inWords, outWords;
    ToeplitzHash H;

    ToeplitzPA(int n_in, int n_out, mt19937_64& rng)
        : N_IN(n_in),
        N_OUT(n_out),
        inWords((n_in + 63) / 64),
        outWords((n_out + 63) / 64),
        H(n_out, n_in, rng) {
    }

    vector<uint64_t> process(const vector<uint64_t>& xWords) const {
        vector<uint8_t> yBits = H.hash(xWords);
        vector<uint64_t> yPacked(outWords, 0ULL);

        for (int i = 0; i < N_OUT; ++i) {
            if (yBits[i]) yPacked[i / 64] |= (1ULL << (i % 64));
        }
        mask_tail64(yPacked, N_OUT);
        return yPacked;
    }
};

template <class PAFactory>
static void run_BIC_shiftcorr(
    const string& title,
    int reps,
    int samplesPerRep,
    uint64_t baseSeed,
    int N_IN,
    int N_OUT,
    const vector<int>& shifts,
    bool sequentialFlipPos = true
) {
    cout << "\n==============================\n";
    cout << title << "\n";
    cout << "BIC reps=" << reps
        << ", samplesPerRep=" << samplesPerRep
        << ", totalSamples=" << (long long)reps * samplesPerRep << "\n";
    cout << "N_OUT=" << N_OUT << " bits\n";

    long long totalSamples = 0;
    long double totalOnes = 0.0L;
    vector<long double> jointOnes(shifts.size(), 0.0L);

    int pos = 0;
    int inWords = (N_IN + 63) / 64;

    for (int r = 0; r < reps; ++r) {
        mt19937_64 rng(baseSeed + 0x9e3779b97f4a7c15ULL * (r + 1) + 0xB1C0B1C0ULL);

        PAFactory PA(N_IN, N_OUT, rng);

        vector<uint64_t> x0 = randomBitVector(N_IN, inWords, rng);
        vector<uint64_t> y0 = PA.process(x0);
        mask_tail64(y0, N_OUT);

        for (int t = 0; t < samplesPerRep; ++t) {
            vector<uint64_t> x1 = x0;

            int bitIndex = sequentialFlipPos ? (pos++ % N_IN) : (int)(rng() % (uint64_t)N_IN);
            x1[bitIndex / 64] ^= (1ULL << (bitIndex % 64));

            vector<uint64_t> y1 = PA.process(x1);
            mask_tail64(y1, N_OUT);

            vector<uint64_t> delta = xor_vec64(y0, y1);
            mask_tail64(delta, N_OUT);

            totalOnes += (long double)popcount_vec64(delta);

            for (size_t si = 0; si < shifts.size(); ++si) {
                int s = shifts[si];
                if (s <= 0 || s >= N_OUT) continue;
                vector<uint64_t> shifted = shr_bits64(delta, N_OUT, s);
                jointOnes[si] += (long double)popcount_and64(delta, shifted);
            }

            totalSamples++;
        }
    }

    long double p = totalOnes / ((long double)totalSamples * (long double)N_OUT);
    cout << "Estimated p = P(delta_bit=1) = " << (double)p
        << " (идеал ~0.5)\n";

    cout << "shift\tcorr_rho\n";
    for (size_t si = 0; si < shifts.size(); ++si) {
        int s = shifts[si];
        if (s <= 0 || s >= N_OUT) continue;

        long double denomPairs = (long double)totalSamples * (long double)(N_OUT - s);
        long double e11 = jointOnes[si] / denomPairs;

        long double var = p * (1.0L - p);
        long double rho = 0.0L;
        if (var > 1e-18L) rho = (e11 - p * p) / var;

        cout << s << "\t" << (double)rho << "\n";
    }
    cout << "Interpretation: for good BIC, corr_rho should be close to 0 for all shifts.\n";
}

template <class PAFactory>
static void run_BUC_chi2(
    const string& title,
    int samples,
    uint64_t baseSeed,
    int N_IN,
    int N_OUT
) {
    cout << "\n==============================\n";
    cout << title << "\n";
    cout << "BUC samples=" << samples << "\n";
    cout << "N_OUT=" << N_OUT << " bits (" << (N_OUT / 8) << " bytes)\n";

    if (N_OUT % 8 != 0) {
        cout << "ERROR: N_OUT must be multiple of 8 for BUC.\n";
        return;
    }

    vector<long long> cnt(256, 0);
    long long totalBytes = 0;

    int inWords = (N_IN + 63) / 64;
    mt19937_64 rng(baseSeed + 0xC0FFEE1234567890ULL);

    PAFactory PA(N_IN, N_OUT, rng);

    for (int s = 0; s < samples; ++s) {
        vector<uint64_t> x = randomBitVector(N_IN, inWords, rng);
        vector<uint64_t> y = PA.process(x);
        mask_tail64(y, N_OUT);

        int nBytes = N_OUT / 8;
        for (int i = 0; i < nBytes; ++i) {
            uint8_t b = get_byte_from_bits64(y, i);
            cnt[b]++;
        }
        totalBytes += nBytes;
    }

    long double expected = (long double)totalBytes / 256.0L;
    long double chi2 = 0.0L;
    long long mn = cnt[0], mx = cnt[0];

    for (int v = 0; v < 256; ++v) {
        long double diff = (long double)cnt[v] - expected;
        chi2 += diff * diff / expected;
        mn = min(mn, cnt[v]);
        mx = max(mx, cnt[v]);
    }

    cout << "Total bytes: " << totalBytes << "\n";
    cout << "Expected per value: " << (double)expected << "\n";
    cout << "Min count: " << mn << ", Max count: " << mx << "\n";
    cout << "Chi-square: " << (double)chi2 << "  (df=255)\n";
    cout << "Chi2/df: " << (double)(chi2 / 255.0L) << "\n";
    cout << "Interpretation: chi2/df near ~1 indicates close to uniform.\n";
}
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    const int N_IN = 64000;
    const int N_OUT = 6400;

    // тесты
    const int jumps1 = 1000, reps1 = 50;
    const int jumps2 = 10000, reps2 = 5;

    random_device rd;
    uint64_t baseSeed = rd();

    auto run_test = [&](int jumps, int reps,
        const std::string& name,
        const std::string& basename) {

            std::cout << "\n==============================\n";
            std::cout << name << "\n";
            std::cout << "jumps = " << jumps << ", reps = " << reps << "\n";

            double memBefore = getMemoryUsageMB();
            double memPeakBefore = getPeakMemoryUsageMB();

            auto t0 = std::chrono::high_resolution_clock::now();


            const int n = jumps * reps;
            std::vector<int> distances;
            distances.reserve(n);

            int pos = 0;   

            for (int r = 0; r < reps; ++r) {
                std::mt19937_64 rng(baseSeed + 0x9e3779b97f4a7c15ULL * (r + 1));

                ToeplitzHash H(N_OUT, N_IN, rng);
                int words = (N_IN + 63) / 64;

                std::vector<uint64_t> x = randomBitVector(N_IN, words, rng);
                std::vector<uint8_t>  y = H.hash(x);  

                for (int j = 0; j < jumps; ++j) {
                    int bitIndex = pos % N_IN;
                    x[bitIndex / 64] ^= (uint64_t(1) << (bitIndex % 64));
                    pos++;

                    std::vector<uint8_t> y2 = H.hash(x);
                    int d = hammingDistance(y, y2);
                    distances.push_back(d);

                    y.swap(y2);
                }
            }

            double sum = 0.0, sumSq = 0.0;
            for (int v : distances) {
                sum += v;
                sumSq += double(v) * double(v);
            }
            double mean = sum / n;
            double var = sumSq / n - mean * mean;
            if (var < 0.0) var = 0.0;
            double sigma = std::sqrt(var);

            std::cout << "Mean d     : " << mean << "\n";
            std::cout << "Sigma (СКО): " << sigma << "\n";

            Histogram hist16(16, 0.0, (double)N_OUT);

            double binWidth = std::ceil(sigma);
            if (binWidth < 1.0) binWidth = 1.0;
            double minVal = 0.0;
            double maxVal = (double)N_OUT;
            int binsSigma = (int)std::ceil((maxVal - minVal) / binWidth);
            Histogram histSigma(binsSigma, minVal, minVal + binWidth * binsSigma);

            for (int v : distances) {
                double xv = (double)v;
                hist16.add(xv);
                histSigma.add(xv);
            }

            auto t1 = std::chrono::high_resolution_clock::now();
            double memAfter = getMemoryUsageMB();
            double memPeakAfter = getPeakMemoryUsageMB();

            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

            std::cout << "Time: " << ms << " ms\n";
            std::cout << "Memory before: " << memBefore << " MB\n";
            std::cout << "Memory after : " << memAfter << " MB\n";
            std::cout << "Peak memory  : " << memPeakAfter << " MB\n";
            std::cout << "Extra memory (peak-before): "
                << (memPeakAfter - memBefore) << " MB\n";


            hist16.print("Histogram (16 bins, 0..N_OUT)");
            histSigma.print("Histogram (bin width = ceil(sigma))");

            {
                std::ofstream fout(basename + "_distances.csv");
                if (!fout) {
                    std::cerr << "Cannot open file " << basename << "_distances.csv\n";
                }
                else {
                    fout << "d\n";
                    for (int v : distances) fout << v << "\n";
                }
            }

            export_histogram_csv(hist16, basename + "_hist16.csv");
            export_histogram_csv(histSigma, basename + "_histsigma.csv");

            std::cout << "Saved CSV files with distances and histograms (base name: "
                << basename << ")\n";
        };
    
       run_test(jumps1, reps1,
        "Test 1: 1000 jumps, 50 replications",
        "test1");

       run_test(jumps2, reps2,
        "Test 2: 10000 jumps, 5 replications",
        "test2");

    vector<int> shifts = { 1, 2, 4, 8, 16, 32, 64, 128 };

   // run_BIC_shiftcorr<ToeplitzPA>(
     //   "BIC for Toeplitz (shift-correlation on delta = y(x) xor y(x with 1-bit flip))",
       // /*reps=*/10,
       // /*samplesPerRep=*/1000,
       // baseSeed,
       // /*N_IN=*/N_IN,
       // /*N_OUT=*/N_OUT,
       // shifts,
     //   /*sequentialFlipPos=*/true
   // );
    
    //run_BUC_chi2<ToeplitzPA>(
      //  "BUC for Toeplitz (byte uniformity chi-square on y)",
        // /*samples=*/2000,
        // baseSeed,
        // /*N_IN=*/N_IN,
        // /*N_OUT=*/N_OUT
   // );

    return 0;
}
