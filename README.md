# QKD privacy amplification — research core

Reference C++17 project for experimental privacy-amplification transformations.

- `qkd::Cellular`: Λ₁ (5-cell local XOR), Π₁ / Π₂ row rotations, Θ₃ lifting butterfly, Γ₁ parity compression; variants **113** and **123**.
- `qkd::Toeplitz`: direct-matrix Toeplitz hash **extracted from the author's uploaded implementation**. Intended for small frames; a 256 MiB guard prevents accidental memory exhaustion from the dense matrix.
- `qkd::evaluate`: *diagnostic* average output bit-flip %, shift-based output flip correlation and byte-frequency χ²/255, plus median execution time.
- `qkd::export_nist_stream`: byte-packed output stream for an **external** NIST STS run. **NIST STS is not bundled or executed**.
- `legacy/`: the original reference CA study and original Toeplitz source, preserved for audit and more extensive experiments.

## Build (Windows, Visual Studio 2022 / Release x64)

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Linux/macOS: `cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure`.

## Example

```powershell
.\build\Release\qkd_benchmark.exe --algorithm ca --variant 113 --n 40960 --rate 0.125 --sac 500 --bic 400 --buc 400
.\build\Release\qkd_benchmark.exe --algorithm toeplitz --n 1280 --rate 0.125
.\build\Release\qkd_benchmark.exe --algorithm ca --n 1280 --export-nist output.bin --sequences 1000
```

The *diagnostic* SAC/BIC/BUC estimators here are independently implemented for this API and **are not claimed to reproduce numerical values from previous research CSV files**. The mean output-bit flip rate near 50% is **not strict SAC**, and neither it nor NIST STS prove QKD privacy-amplification security. For QKD security, investigate the family of seeded hash functions and its universality/entropy bound. Output seeds are not automatically a validated universally hash family.

The Toeplitz engine stores the matrix explicitly and is *not* appropriate for 10⁷–10⁸ bit frames. The cellular engine currently supports 40-bit-wide rows and a power-of-two row count. The modular CA engine has passed **bit-for-bit regression against the original 113/123 implementations** for N=1280, 2560 and 40960 bits, both r values, two seeds and eight input trials each. Enable `-DQKD_LEGACY_EQUIVALENCE=ON` to run this additional test. Toeplitz is also tested bit-for-bit against the supplied original source. `legacy/` remains the research reference for previous study protocols.

## Selective diagnostics (constructor integration)

The `qkd::evaluate` API now accepts a **zero count** in `MetricsOptions` to skip SAC-like, BIC-like, BUC-like, or timing individually; at least one count must be positive. A skipped result field is zero **only as an internal placeholder**, not a measured value, and must be labelled as `skipped` by callers. The constructor implements these labels.

The stream exporter rejects output lengths that are not a multiple of eight, avoiding silent truncation of trailing bits.
